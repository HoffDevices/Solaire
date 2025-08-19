/*
* midi_usb.c
*/


/*
* The USB port uses Tiny USB
*/
void midiInitUsb() {
    board_init();
    tusb_init();
}


/*
* Send all characters in array to uart1. Note: msg is an array of bytes, not a string!
*/
void midiSendUsb(uint8_t *msg, uint32_t len) {
    tud_midi_stream_write(0, msg, len);  //first 0 is MIDI jack associated with USB endpoint
}


/*
* Declared in main.h
*/
MIDI MIDI_USB = (MIDI) {
    .currStatus = MIDI_INIT,
    .prevStatus = MIDI_INIT,
    .init = midiInitUsb,
    .send = midiSendUsb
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
* The MIDI interface always creates input and output port/jack descriptors regardless of these being used or not.
* Therefore incoming traffic should be read (possibly just discarded) to avoid the sender blocking in IO
*/
void discardMidi() {
    uint8_t packet[4];
    if (tud_task_event_ready() == true) {
        tud_task();  //tinyusb device task
        while ( tud_midi_available() ) {  //read usb midi to prevent buffer overflow
            if (tud_midi_packet_read(packet) == true) {
                //do nothing
            }
        }
    }
}
