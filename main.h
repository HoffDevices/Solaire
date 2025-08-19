/*
* main.h
*
* Hoff Solaire - (c) R. Haarhoff
* Last updated 2025-05-07
* Uses schematic v1.0
*
* TODO:
* LOTS

So each BUTTON is really a controller.
each button can get mech events and touch events.
how do we do both on same button?
for the mech BUTTON, do we 
do we rate limit the midi messages?

Each BUTTON gets checked and events flagged for execution.
After each event completed, the event flag is reset.
Events can be handled in core0 or core1 (separate events?) e.g. input events or output events??
each button controller can get triggered either by touch screen or mechanical input.
and each button controller can generate either core0 or core 1 events.

core1 monitors hardware controls and updates hardware states.
core0 monitors each subscribed touch control and updates touch state.

Each subscribed button can have phys states and touch states.
how does core1 update the screen?
core1 might handle a hard event before core0 gets a chance to update the screen.
so probably need to track screen updates.

ok, so core0 tracks hardware events, and also immediately handles them by sending deltas. If we send continuously we could flood MIDI.
When core1 handles something, it sets a screenupdate setting for that touch control.
When core0 then scrolls through buttons, it can redraw as needed, and reset the screenupdate flag.

Core1 tracks touch events, and also immediately handles them by sending deltas.
When core0 handles something, it sets a screenupdate setting for that touch control.
When core0 then scrolls through buttons, it can redraw as needed, and reset the screenupdate flag.

Core1 needs to pick up the preset settings for the hard events. Does it read flash each time? No, because we have to read the flash presets when setting up the screen names.
Dunno, it might be less hassle to just read the properties from the flash directly.For names, for actions.
*/


#define VERSION "Solaire 1.0"  //max 11 chars + 0x00

uint8_t PICO_ID[8];  //unique chip id


typedef enum  {  //User interface colors are handled differently by screen (RGB565) and ws2812 (RGB888)
    COLOR_BLACK,
    COLOR_WHITE,
    COLOR_SILVER,
    COLOR_RED,
    COLOR_MAGENTA,
    COLOR_BLUE,
    COLOR_CYAN,
    COLOR_GREEN,
    COLOR_YELLOW,
    COLOR_ORANGE,
    COLOR_GREY  //used by menu system but not for users
} COLOR_MAP;


typedef struct {  //font
    const uint8_t *table;
    uint16_t Width;
    uint16_t Height;
} FONT;


typedef enum  {  //Neopixel style
    NEO_SOLID,
    NEO_SCROLL
} WS2812_STYLE;


typedef struct {
    PIO pio;  //neopixel pio
    uint sm;  //neopixel sm
    uint32_t gpio;  //output gpio
    absolute_time_t updated;  //last updated time
    int64_t interval;  //microseconds between updates
    uint8_t length;  //number of pixels
    uint8_t index;  //current index
    WS2812_STYLE style;  //current style
    COLOR_MAP color;  //color
    void (*init)();  //init method
    void (*check)();  //determine events
} WS2812;

WS2812 NEOPIXELS;


typedef struct {  //input handler - stores event flags to be cleared by consumers
	uint16_t screenX;  //touch screen coordinate
    uint16_t screenY;  //touch screen coordinate
    uint32_t gpioButton;  //hardware switch gpio
    uint32_t gpioExpres;  //hardware expres gpio
    absolute_time_t changedTime;  //time when state changed
    int64_t debounceTime;  //time to wait until debounce is done
    bool debounceWait;  //flag to wait until debounce is done
    bool PRS;  //store pressed event notifications - to be cleared by consumer
    bool RLS;  //store released event notifications - to be cleared by consumer
    bool EXP;  //store expression event notifications - to be cleared by consumer
    bool currButton;  //flag for tracking button state transition
    bool prevButton;  //flag for tracking button state transition
    uint8_t currExpres;  //flag for tracking expression state transition
    uint8_t prevExpres;  //flag for tracking expression state transition
    void (*init)();  //init method
    void (*check)();  //determine events
} INPUT;

INPUT INPUT_TCH;  //one touch event for all buttons
INPUT INPUT_PHY;  //one physical button and expression input


typedef enum  {  //Simplified status to work for both USB and BLE, doesn't take into account the subtleties of each connection type
    MIDI_INIT,
    MIDI_CONN,
    MIDI_DISC
} MIDI_STATUS;


typedef struct {
    MIDI_STATUS currStatus;  //current status
    MIDI_STATUS prevStatus;  //previous status
    void (*init)();  //init method
    void (*send)(uint8_t *msg, uint32_t len);  //send method
} MIDI;

MIDI MIDI_USB;
MIDI MIDI_BLE;


void (*SCREEN)();  //current screen
void EDT_PST_SCR();
void ACT_PST_SCR();


typedef struct {  //NOTE: change the system version info when changing struct
    int8_t LB;  //left button state
    int8_t RB;  //right button state
    int8_t HB;  //hex button state
} EDITOR_STATE;


EDITOR_STATE EDITOR = (EDITOR_STATE) {  //keeps track of editor state buttons
    .LB = -1,
    .RB = -1,
    .HB = -1
};


typedef enum  {  //Event descriptors/index - The order of these needs to match the order of the editor menu buttons
    RLS,
    PRS,
    EXP
} EVENT_MAP;


typedef struct {  //RLS, PRS, EXP events
    bool BLE;  //enable bluetooth le midi
    bool USB;  //enable usb midi
    uint8_t LEN;  //length of midi message
    uint8_t MSG[3];  //3 byte midi message
    COLOR_MAP COL;  //color
} EVENT;


typedef struct {  //Five controllers
    char LBL_TXT[19];  //controller label : (18 + 0x00) or (8 + 0x00)
    bool B_E_TOG;  //toggle between Button (true) & Express (false)
    bool P_T_TOG;  //toggle between Physical (true) & Touch (false)
    bool L_M_TOG;  //toggle between Latching (true) & Momentary (false)
    bool F_S_TOG;  //toggle between Fast (true) & Slow (false)
    EVENT EV[3];  //RLS, PRS, EXP events
} CONTROL;


typedef struct {  //Main preset structure that determines the configurable user interface
    char PST_VER_TXT[12];  //NOTE: change the system version info when changing struct
    CONTROL CT[5];  //5 controllers
} PRESET;

PRESET USR_PST;  //factory preset
