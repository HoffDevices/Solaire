/*
* midi_ble.c
*/


static int le_notification_enabled;
static btstack_packet_callback_registration_t hci_event_callback_registration;
static hci_con_handle_t con_handle;

static char read_buffer[256];
static uint16_t read_buffer_len;

static char write_buffer[256];
static uint16_t write_buffer_len = 0;


/*
* https://docs.silabs.com/bluetooth/4.0/general/adv-and-scanning/bluetooth-adv-data-basics
* Advertising data consists of one or more Advertising Data (AD) elements. The maximum length is 31 bytes. Each element is formatted as follows:
* 1st byte: length of the element (excluding the length byte itself)
* 2nd byte: AD type – specifies what data is included in the element
* AD data – one or more bytes - the meaning is defined by AD type
* 
* see bluetooth_data_types.h for constants used below
* 
* MIDI BLE SERVICE
* 03B80E5A-EDE8-4B33-A751-6CE34EC4C700
* back-words version:
* 0x00, 0xc7, 0xc4, 0x4e, 0xe3, 0x6c, 0x51, 0xa7, 0x33, 0x4b, 0xe8, 0xed, 0x5a, 0x0e, 0xb8, 0x03, 

* Flags general discoverable, BR/EDR supported (== not supported flag not set) when ENABLE_GATT_OVER_CLASSIC is enabled
* #define APP_AD_FLAGS 0x06
*/
static uint8_t adv_data[] = {
    // Flags general discoverable
    0x02, BLUETOOTH_DATA_TYPE_FLAGS, 0x06,
    // Name - length is 9 characters for "Solaire " plus the preceding AD type byte
    0x09, BLUETOOTH_DATA_TYPE_SHORTENED_LOCAL_NAME, 'S', 'o', 'l', 'a', 'i', 'r', 'e', ' ', 
    // MIDI BLUE UUID -- note that the byte order is reversed, length is 16 bytes + AD type byte
    0x11, BLUETOOTH_DATA_TYPE_COMPLETE_LIST_OF_128_BIT_SERVICE_CLASS_UUIDS, 0x00, 0xc7, 0xc4, 0x4e, 0xe3, 0x6c, 0x51, 0xa7, 0x33, 0x4b, 0xe8, 0xed, 0x5a, 0x0e, 0xb8, 0x03, 
};


/* 
 * @section Event Handler
 * @text The event handler is used to notify connect and disconnect events
 * See C:\Program Files\Raspberry Pi\Pico SDK v1.5.1\pico-sdk\lib\btstack\example\le_mitm for more HCI event types
 */
 static void hci_event_handler(uint8_t packet_type, uint16_t channel, uint8_t *packet, uint16_t size){
    UNUSED(channel);
    UNUSED(size);

    if (packet_type != HCI_EVENT_PACKET) return;
    
    switch (hci_event_packet_get_type(packet)) {
        case BTSTACK_EVENT_STATE:
            // BTstack activated, get started
            if (btstack_event_state_get_state(packet) == HCI_STATE_WORKING) {
                MIDI_BLE.prevStatus = MIDI_BLE.currStatus;
                MIDI_BLE.currStatus = MIDI_DISC;  //BT waiting to connect
            } else {
                MIDI_BLE.prevStatus = MIDI_BLE.currStatus;
                MIDI_BLE.currStatus = MIDI_DISC;  //BT off
            }
            break;
        case HCI_EVENT_LE_META:
            // wait for connection complete
            if (hci_event_le_meta_get_subevent_code(packet) !=  HCI_SUBEVENT_LE_CONNECTION_COMPLETE) break;
            MIDI_BLE.prevStatus = MIDI_BLE.currStatus;
            MIDI_BLE.currStatus = MIDI_CONN;  //BT connected
            break;
        case HCI_EVENT_DISCONNECTION_COMPLETE:
            le_notification_enabled = 0;
            MIDI_BLE.prevStatus = MIDI_BLE.currStatus;
            MIDI_BLE.currStatus = MIDI_DISC;  //BT disconnected
            break;

        default:
            break;
    }
}


/*
* The ATT Server handles all reads to constant data. For dynamic data like the custom characteristic, the registered
* att_read_callback is called. To handle long characteristics and long reads, the att_read_callback is first called
* with buffer == NULL, to request the total value length. Then it will be called again requesting a chunk of the value.
* See Listing attRead.
*/
static uint16_t att_read_callback(hci_con_handle_t connection_handle, uint16_t att_handle, uint16_t offset, uint8_t * buffer, uint16_t buffer_size){
    UNUSED(connection_handle);

    if (att_handle == ATT_CHARACTERISTIC_7772E5DB_3868_4112_A1A9_F2669D106BF3_01_VALUE_HANDLE){
        return att_read_callback_handle_blob((const uint8_t *)read_buffer, read_buffer_len, offset, buffer, buffer_size);
    }
    return 0;
}


// ========== Midi Recv Helpers  ==========

// tune this if you expect many events per BLE write
#define BLE_MAX_EVENTS 32

typedef struct {
    uint16_t timestamp; // 13-bit, monotonic within a single BLE packet
    MIDI_MSG message;   // LEN=3, MSG[0..2]
} BLE_EVENT;

static inline void sort_events_by_timestamp(BLE_EVENT *events, size_t count) {
    // stable insertion sort (preserves original order on equal timestamps)
    for (size_t k = 1; k < count; ++k) {
        BLE_EVENT key = events[k];
        size_t j = k;
        while (j > 0 && events[j - 1].timestamp > key.timestamp) {
            events[j] = events[j - 1];
            --j;
        }
        events[j] = key;
    }
}

static void midi_ble_process_value_write(const uint8_t *packet, uint16_t packet_len, MIDI_FIFO *dst_fifo)
{
    if (packet_len < 3) return;  // not enough bytes for [TSH][TSL0] + first status → ignore packet

    BLE_EVENT events[BLE_MAX_EVENTS];
    size_t event_count = 0;
    size_t cursor = 0;

    // Header timestamp: [TSH|1][TSL0|1]
    uint8_t ts_header_high_byte = packet[cursor++];
    uint8_t ts_header_low_byte  = packet[cursor++];
    if ((ts_header_high_byte & 0x80) == 0 || (ts_header_low_byte & 0x80) == 0) return;  // malformed BLE-MIDI header (timestamp bytes must have MSB=1)

    uint16_t ts_upper6_bits     = (uint16_t)(ts_header_high_byte & 0x3F);
    uint16_t base_timestamp     = (uint16_t)((ts_upper6_bits << 7) | (ts_header_low_byte & 0x7F));
    uint16_t current_timestamp  = base_timestamp;
    uint16_t previous_timestamp = base_timestamp;

    uint8_t running_status = 0; // last Note/CC status (0x8*, 0x9*, 0xB*), 0 = none

    while (cursor < packet_len) {
        uint8_t byte = packet[cursor];

        if (byte & 0x80) {  // MSB=1: either per-event timestamp (TSL) or a status byte
            if (byte >= 0xF0) {  // System/realtime status we don't care about: skip status + following data bytes
                cursor++;
                while (cursor < packet_len && (packet[cursor] & 0x80) == 0) cursor++;
                running_status = 0; // clear running on unrelated statuses
            } 
            else { // 0x80..0xEF : could be Note/CC status we care about, or a TSL
                uint8_t status_hi = byte & 0xF0;

                // If it looks like Note/CC and has two following DATA bytes, treat as STATUS
                if ((status_hi == 0x80 || status_hi == 0x90 || status_hi == 0xB0) && (cursor + 2 < packet_len) && ((packet[cursor + 1] & 0x80) == 0) && ((packet[cursor + 2] & 0x80) == 0)) {
                    if (event_count < BLE_MAX_EVENTS) {
                        events[event_count].timestamp       = current_timestamp;
                        events[event_count].message.LEN     = 3;
                        events[event_count].message.MSG[0]  = byte;
                        events[event_count].message.MSG[1]  = packet[cursor + 1];
                        events[event_count].message.MSG[2]  = packet[cursor + 2];
                        event_count++;
                    }
                    running_status = byte;   // keep running for Note/CC only
                    cursor += 3;             // consumed status + 2 data
                } 
                else {  // Treat as per-event TSL: update timestamp (allow single 7-bit wrap within packet)
                    uint16_t low7  = (uint16_t)(byte & 0x7F);
                    uint16_t ts    = (uint16_t)((ts_upper6_bits << 7) | low7);
                    if (ts < previous_timestamp) ts = (uint16_t)(ts + 0x80); // +128 on wrap
                    current_timestamp  = ts;
                    previous_timestamp = ts;
                    cursor++;
                }
            }
        } 
        else {  // DATA byte: valid only if we have running Note/CC (needs two data bytes)
            if (running_status && cursor + 1 < packet_len && (packet[cursor + 1] & 0x80) == 0) {
                if (event_count < BLE_MAX_EVENTS) {
                    events[event_count].timestamp        = current_timestamp;
                    events[event_count].message.LEN      = 3;
                    events[event_count].message.MSG[0]   = running_status;
                    events[event_count].message.MSG[1]   = packet[cursor + 0];
                    events[event_count].message.MSG[2]   = packet[cursor + 1];
                    event_count++;
                }
                cursor += 2; // consumed two data bytes for running-status Note/CC
            } 
            else {
                cursor++; // stray or incomplete data → skip one byte to avoid getting stuck
            }
        }
    }

    // Sort by timestamp and push to FIFO
    if (event_count) {
        sort_events_by_timestamp(events, event_count);
        for (size_t k = 0; k < event_count; ++k) {
            (void)midi_fifo_push(dst_fifo, &events[k].message);
        }
    }
}


// ========== Midi Recv Helpers  ==========


/*
* The only valid ATT write in this example is to the Client Characteristic Configuration, which configures notification
* and indication. If the ATT handle matches the client configuration handle, the new configuration value is stored and used
* in the heartbeat handler to decide if a new value should be sent. See Listing attWrite.
*
* One heads-up (in case it matters to your sender): BLE-MIDI can pack multiple events in one write (multiple timestamped chunks). Your guard buffer_size <= 5 intentionally treats each write as containing exactly one event; that’s fine if your peer always sends a single event per write. If you later need to handle multi-event writes, we can parse the stream of [timestamp][event][timestamp][event]... and push each one separately.
*/
static int att_write_callback(hci_con_handle_t connection_handle, uint16_t att_handle, uint16_t transaction_mode, uint16_t offset, uint8_t *buffer, uint16_t buffer_size){
    UNUSED(transaction_mode);
    UNUSED(offset);
    //UNUSED(buffer_size);
    
    con_handle = connection_handle;

    // notifications
    if (att_handle == ATT_CHARACTERISTIC_7772E5DB_3868_4112_A1A9_F2669D106BF3_01_CLIENT_CONFIGURATION_HANDLE) {
        le_notification_enabled = little_endian_read_16(buffer, 0) == GATT_CLIENT_CHARACTERISTICS_CONFIGURATION_NOTIFICATION;
        return 0;
    }

    // incoming MIDI data arrives as Write Without Response
    if (att_handle == ATT_CHARACTERISTIC_7772E5DB_3868_4112_A1A9_F2669D106BF3_01_VALUE_HANDLE) {
        midi_ble_process_value_write(buffer, buffer_size, &MIDI_BLE.recvFifo);
        return 0;
    }

    return 0;
}


/*
* The handler updates the value of the single Characteristic provided in this example, and request a ATT_EVENT_CAN_SEND_NOW to send a notification if enabled.
* 
* We add bytes to write_buffer while we wait until we can send a packet - write_buffer_len keeps incrementing.
* Then when we can send the packet, it copies the write_buffer and sends the packet via a notification.
* As soon as write_buffer has been copied, we set write_buffer_len back to 0 and start filling the buffer again.
* 
* At high data rates we can exceed the ACL_BUFFER, in which case we get a BTSTACK_ACL_BUFFERS_FULL return code.
* When this happens, we keep on filling the write_buffer and try to keep sending it.
* If it sends successfully, we reset write_buffer_len to 0, and send small packets again.
* If we exceed the 250(+5) byte buffer limit we simply discard the MIDI messages. In testing I occasionally used maybe 20 bytes of buffer at 200BPM, so 256 is plenty
*/
static void midiSendBle(uint8_t *msg, uint32_t len) {
    if (le_notification_enabled && write_buffer_len < 240) {  //one 3-byte MIDI messages results in a 5 byte buffer usage.
        //always add timestamp (because MIDI BLE is packet based and the client reassembles things again in the right order)
        uint32_t midi_timestamp = to_ms_since_boot(get_absolute_time()) & 0x01FFF;  //only need the lower 13 bits
        write_buffer[write_buffer_len] = ((midi_timestamp >> 7) & 0x3F) | 0x80;  //The first byte describe the upper 6 bits of the timestamp and has the MSB set.
        write_buffer_len++;  //keep index up to date
        write_buffer[write_buffer_len] = (midi_timestamp & 0x7F) | 0x80;  //The second byte describes the lower 7 bits of the timestamp and also has the MSB set.
        write_buffer_len++;  //keep index up to date
        for (uint8_t i = 0; i < len; i++) {  //copy all incoming MIDI messages to buffer
            write_buffer[write_buffer_len] = msg[i];  //MIDI message byte
            write_buffer_len++;  //keep index up to date
        }
        uint8_t att_status = att_server_notify(con_handle, ATT_CHARACTERISTIC_7772E5DB_3868_4112_A1A9_F2669D106BF3_01_VALUE_HANDLE, (uint8_t*) write_buffer, write_buffer_len);
        //if(att_status == ERROR_CODE_UNKNOWN_CONNECTION_IDENTIFIER) showInfo("Unknown conn",500);
        //if(att_status == BTSTACK_ACL_BUFFERS_FULL) showInfo("Buffers full",500);
        if (att_status == ERROR_CODE_SUCCESS) write_buffer_len = 0;  //reset buffer len after memcpy (att_server_notify)
    }
}


/*
* Initializes L2CAP, the Security Manager and configures the ATT Server with the pre-compiled ATT Database generated from $le_counter.gatt$. 
* Configures the advertisements and the heartbeat handler and boots the Bluetooth stack. 
* In this example, the Advertisement contains the Flags attribute and the device name.
* The flag 0x06 indicates: LE General Discoverable Mode and BR/EDR not supported.
* The advertised name gets replaced from USR_PST.
*/
static void midiInitBle() {
    if (cyw43_arch_init()) return; //initialize CYW43 driver architecture (will enable BT if/because CYW43_ENABLE_BLUETOOTH == 1)
    l2cap_init();  //Init L2CAP SM ATT Server
    sm_init();  // setup SM: Display only
    att_server_init(profile_data, att_read_callback, att_write_callback);  // setup ATT server
    // setup advertisements
    uint8_t adv_data_len = sizeof(adv_data);
    uint16_t adv_int_min = 0x0030;
    uint16_t adv_int_max = 0x0030;
    uint8_t adv_type = 0;
    bd_addr_t null_addr;
    memset(null_addr, 0, 6);
    memcpy(&adv_data[5], USR_PST.CT[0].LBL_TXT, 8);  //Replace "Solaire " with the first 8 characters of the first control label
    gap_advertisements_set_params(adv_int_min, adv_int_max, adv_type, 0, null_addr, 0x07, 0x00);
    gap_advertisements_set_data(adv_data_len, (uint8_t*) adv_data);
    gap_advertisements_enable(1);
    // register for HCI events
    hci_event_callback_registration.callback = &hci_event_handler;
    hci_add_event_handler(&hci_event_callback_registration);
    // turn on!
	hci_power_control(HCI_POWER_ON);
    // init recv buffer
    midi_fifo_init(&MIDI_BLE.recvFifo);
}


/*
* This is taken care of by the att_server.
* Kept here for consistency and just in case we want to use it for something sometime
*/
static void midiRecvBle() {
}


/*
* Declared in main.h
*/
MIDI MIDI_BLE = (MIDI) {
    .currStatus = MIDI_INIT,
    .prevStatus = MIDI_INIT,
    .recvFifo = {0},  //initialised in .init
    .init = midiInitBle,
    .send = midiSendBle,
    .recv = midiRecvBle
};
