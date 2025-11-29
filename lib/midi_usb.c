/*
* midi_usb.c
*/


/*
* Map CIN to number of valid MIDI bytes in packet[1..3]
*/
static inline uint8_t cin_payload_len(uint8_t cin) {
    switch (cin) {
        case 0x8: // Note Off
        case 0x9: // Note On
        case 0xA: // Poly Key Pressure
        case 0xB: // Control Change
        case 0xE: // Pitch Bend
        case 0x3: // 3-byte System Common (Song Position Pointer)
        case 0x7: // SysEx ends with 3 bytes
            return 3;

        case 0xC: // Program Change
        case 0xD: // Channel Pressure
        case 0x6: // SysEx ends with 2 bytes
        case 0x2: // 2-byte System Common (MTC Quarter Frame, Song Select)
            return 2;

        case 0xF: // Single byte (System Real-Time: F8–FF)
        case 0x5: // SysEx ends with 1 byte
            return 1;

        case 0x4: // SysEx starts/continues: always 3 data bytes in this packet
            return 3;

        default:  // 0x0/0x1 or anything else not used here
            return 0;
    }
}


/*
* The USB port uses Tiny USB
*/
void midiInitUsb() {
    board_init();
    tusb_init();
    midi_fifo_init(&MIDI_USB.recvFifo);  // init recv buffer
}


/*
* Send all characters in array to uart1. Note: msg is an array of bytes, not a string!
*/
void midiSendUsb(uint8_t *msg, uint32_t len) {
    tud_midi_stream_write(0, msg, len);  //first 0 is MIDI jack associated with USB endpoint
}


/*
* The MIDI interface always creates input and output port/jack descriptors regardless of these being used or not.
* Therefore incoming traffic should be read (possibly just discarded) to avoid the sender blocking in IO
* See expanded explanation of bytes below. 
*/
void midiRecvUsb() {
    uint8_t packet[4];
    if (tud_task_event_ready() == true) {
        tud_task();  //tinyusb device task
        // Drain TinyUSB's MIDI RX to avoid overflow
        while (tud_midi_available()) {
            if (tud_midi_packet_read(packet)) {
                uint8_t usb_cin = packet[0] & 0x0F;
                uint8_t usb_len = cin_payload_len(usb_cin);
                if (usb_len) {  // only handle recognized CINs (len = 1..3)
                    MIDI_MSG msg = { .LEN = usb_len, .MSG = {0,0,0} };
                    memcpy(msg.MSG, &packet[1], usb_len);
                    midi_fifo_push(&MIDI_USB.recvFifo, &msg);
                }
            }
        }
    }
}


/*
* Declared in main.h
*/
MIDI MIDI_USB = (MIDI) {
    .currStatus = MIDI_INIT,
    .prevStatus = MIDI_INIT,
    .recvFifo = {0},  //initialised in .init
    .init = midiInitUsb,
    .send = midiSendUsb,
    .recv = midiRecvUsb
};


/*
* Tiny USB Device callback: Invoked when device is mounted
*/
void tud_mount_cb(void)
{
    //TUSB_STATUS = TUSB_MOUNTED;
    MIDI_USB.prevStatus = MIDI_USB.currStatus;
    MIDI_USB.currStatus = MIDI_CONN;
}


/*
* Tiny USB Device callback: Invoked when device is unmounted
*/
void tud_umount_cb(void)
{
    //TUSB_STATUS = TUSB_NOT_MOUNTED;
    MIDI_USB.prevStatus = MIDI_USB.currStatus;
    MIDI_USB.currStatus = MIDI_DISC;
}


/*
* Tiny USB Device callback: Invoked when usb bus is suspended
* remote_wakeup_en : if host allow us  to perform remote wakeup
* Within 7ms, device must draw an average of current less than 2.5 mA from bus
*/
void tud_suspend_cb(bool remote_wakeup_en)
{
    (void) remote_wakeup_en;
    //TUSB_STATUS = TUSB_SUSPENDED;
    MIDI_USB.prevStatus = MIDI_USB.currStatus;
    MIDI_USB.currStatus = MIDI_DISC;
}


/*
* Tiny USB Device callback: Invoked when usb bus is resumed
*/
void tud_resume_cb(void)
{
    //TUSB_STATUS = TUSB_MOUNTED;
    MIDI_USB.prevStatus = MIDI_USB.currStatus;
    MIDI_USB.currStatus = MIDI_CONN;
}



/*
USB-MIDI Event Packet Layout

The USB-MIDI spec defines each event as 4 bytes:

Byte 0 = Cable Number + Code Index Number (CIN)

Upper nibble: cable number (usually 0 unless you’re multiplexing).

Lower nibble: CIN, which describes the kind of MIDI message (e.g. 0xB = Control Change, 0x9 = Note On).

Byte 1 = MIDI Status Byte

This is the real MIDI status (e.g. 0xB0 = Control Change ch1, 0xB1 = Control Change ch2).

It encodes both the message type (high nibble) and the channel (low nibble).

Byte 2 = MIDI Data 1

First data byte (for CC, this is the controller number).

Byte 3 = MIDI Data 2

Second data byte (for CC, this is the controller value).

Why it “repeats” Control Change

It looks like the first byte “repeats” the info in the second, but they serve different roles:

Byte 0 (CIN): USB framing info so the host knows how many following bytes are part of the message and how to interpret them.

Byte 1 (status): The actual MIDI protocol status byte — this is what a normal DIN-MIDI or BLE-MIDI device would send.

So in your example:

11 (0x0B) | 177 (0xB1) | 7 (0x07) | 10 (0x0A)


0x0B = Control Change message (CIN), cable 0.

0xB1 = Control Change, channel 2.

0x07 = Controller number 7 (Volume).

0x0A = Value 10.

Key point

If you were reading raw MIDI over BLE instead of USB, you would not see the first byte — you’d just get the normal 3-byte MIDI message (0xB1 0x07 0x0A). The extra byte is only for the USB transport layer.

How it works

Recall:

Byte 0 = Cable# (upper nibble) + CIN (lower nibble).

Byte 1..3 = up to 3 MIDI bytes (status + data).

The CIN tells the USB host/device how many of those bytes are valid and what kind of message it is.

Some examples:

Message type	Raw MIDI bytes	USB-MIDI packet (4 bytes)
Note On ch1, C4=100	0x90 0x3C 0x64	0x09 0x90 0x3C 0x64
Control Change ch2	0xB1 0x07 0x0A	0x0B 0xB1 0x07 0x0A
Clock tick	0xF8 (1 byte)	0x0F 0xF8 0x00 0x00
Start	0xFA (1 byte)	0x0F 0xFA 0x00 0x00
SysEx (beginning)	0xF0 … (variable len)	0x04 0xF0 0x… 0x… (CIN=4 = SysEx start)
SysEx (cont’d)	mid-stream bytes	0x04 … … … or 0x05/0x06/0x07 depending on how many bytes remain
System Common (Song Select)	0xF3 0x01	0x03 0xF3 0x01 0x00

Notice how CIN = 0x0F is used for single-byte system real-time messages like Clock (0xF8), Start (0xFA), Stop (0xFC).
*/