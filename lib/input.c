/*
* input.c
*/


/*
* ADC buffer setup
*/
#define EXP_BUFFER_SIZE 256  // Expression ADC smoothing buffer, works in conjunction with dead zone
static uint16_t EXP_BUFFER[EXP_BUFFER_SIZE];  //hard coded limit


/*
* Manages the debounce and tracking of presses and releases for a button
* Manages the update of expression values so as to prevent MIDI flooding
* Button state checking is inverted!
*/
static void getInputEvents(INPUT *s) {
    //input state has been set prior to getting here
    if (s->debounceWait == false) {  //not waiting to debounce, we can accept new state change
        if (s->currButton != s->prevButton) {  //assume first state change is valid, else we introduce latency while waiting for debounce
            if (s->currButton == true) s->RLS = true;  //new state is high, so button was released, RLS event to be consumed
            else                       s->PRS = true;  //new state is low, so button was pressed, PRS event to be consumed
            s->prevButton = s->currButton;  //inherit new state
            s->changedTime = get_absolute_time();  //track changed timestamp for debounce checking
            s->debounceWait = true;  //wait for debounce period before checking state change again
        }
    }
    else {  //wait until debounce is complete before we check for state change again
        if (absolute_time_diff_us(s->changedTime, get_absolute_time()) > s->debounceTime) s->debounceWait = false;  //check if debounceTime has elapsed till now
    }
    //expression state has been set prior to getting here
    if (s->currExpres != s->prevExpres) {
        s->EXP = true;  //expression updated, to be consumed
        s->prevExpres = s->currExpres;
    }
}


/*
* Touch screen input
* main.h: extern INPUT INPUT_PHY 
*/
static void INPUT_TCH_init() {
    TP_Init();  //init touchpad
}


/*
* Check each subscribed button for touch input
*/
static void INPUT_TCH_check() {
    //if events haven't been consumed yet, clear them
    INPUT_TCH.PRS = false;
    INPUT_TCH.RLS = false;
    INPUT_TCH.EXP = false;
    //get touchscreen values
    TP_Touch();  //get touch status
    INPUT_TCH.screenX = sTP_STATE.screenX;
    INPUT_TCH.screenY = sTP_STATE.screenY;
    INPUT_TCH.currButton = !sTP_STATE.pressed;  //inverted logic to conform to GPIO pullup logic for physical switch

    //expression value
    uint16_t deadZone = (LCD_WIDTH - 127*2) / 2;  //dead zone for fingers on side of screen
    int expresValue = (INPUT_TCH.screenX - deadZone) / 2;
    if (expresValue < 0) INPUT_TCH.currExpres = 0;
    else if (expresValue > 127) INPUT_TCH.currExpres = 127;
    else INPUT_TCH.currExpres = (uint8_t) expresValue;
    getInputEvents(&INPUT_TCH);  //get events from states
}


/*
* Declared in main.h
*/
INPUT INPUT_TCH = (INPUT) {
    .screenX = 0,  //touch screen
    .screenY = 0,  //touch screen
    .gpioButton = 0,  //not used
    .gpioExpres = 0,  //not used
    .changedTime = 0,  //no initial time
    .debounceTime = 10000,  //debounce time in us
    .debounceWait = false,  //start state check immediately
    .PRS = false,  //pressed
    .RLS = false,  //releasedShort
    .EXP = false,  //expression
    .currButton = true,  //start with button not pressed = high
    .currExpres = 0,  //expression value
    .prevButton = true,  //start with button not pressed = high
    .prevExpres = 0,  //expression value
    .init = INPUT_TCH_init,
    .check = INPUT_TCH_check
};


/*
* Physical button/expression input
* main.h: extern INPUT INPUT_PHY 
*/
static void INPUT_PHY_init() {
    //physical expression setup
    adc_init();  // Initialize the ADC hardware
    adc_gpio_init(INPUT_PHY.gpioExpres);  // Enable ADC
    adc_select_input(2);  // Use ADC2 (GPIO29) - less noise than ADC0 which is next to the one SPI pin
    // Enable FIFO, ensure only 1 sample is buffered
    adc_fifo_setup(
        true,  // Write each conversion to the FIFO
        false, // No DMA request
        1,     // One sample in the FIFO before triggering
        false, // No error bit
        false  // No shift (keep all 12 bits)
    );
    adc_run(true);  // Start continuous ADC conversions
    //physical switch
    gpio_init(INPUT_PHY.gpioButton);  //enable I/O and set func to GPIO_FUNC_SIO
    gpio_set_dir(INPUT_PHY.gpioButton, GPIO_IN);  //true for out, false for in
    gpio_pull_up(INPUT_PHY.gpioButton);  //enable pull-up, pressed = LOW/FALSE
}


/*
* Smooth ADC reads by using a a FIFO buffer which gets updated with each ADC read. This is a single read at a time, non-blocking.
* EXP_BUFFER is global, so that it persists between ADC calls.
* We fill the whole EXP_BUFFER_SIZE, but we may use less than the whole buffer for fast response.
* Get the average of the min/max as the final value
* Implement a dead zone to deal with noise - this is not done in getInputEvents because we don't want this on the touch expression
*/
static void INPUT_PHY_check() {
    //if events haven't been consumed yet, clear them
    INPUT_PHY.PRS = false;
    INPUT_PHY.RLS = false;
    INPUT_PHY.EXP = false;
    //get button state directly
    INPUT_PHY.currButton = gpio_get(INPUT_PHY.gpioButton);  //read hardware button
    //expression input - fast or slow response
    bool F_S_TOG = false;  //slow by default
    for (int i=0; i<5; i++)  //scan all controls and if any is set to physical expression, inherit their F_S_TOG
        if (USR_PST.CT[i].P_T_TOG == true && USR_PST.CT[i].B_E_TOG == false && USR_PST.CT[i].F_S_TOG == true) F_S_TOG = true;
    //default for slow response
    uint8_t adcDeadZone = 3;  
    uint16_t adcBufLen = EXP_BUFFER_SIZE;
    if (F_S_TOG == true) {  //fast
        adcDeadZone = 2;
        adcBufLen = EXP_BUFFER_SIZE/2;
    }
    //get expressions state into smoothing buffer
    if (!adc_fifo_is_empty()) {  // Check if new data is available
        memmove(&EXP_BUFFER[1], &EXP_BUFFER[0], (EXP_BUFFER_SIZE - 1) * sizeof(uint16_t));  // Use memmove for efficiency instead of looping manually
        EXP_BUFFER[0] = adc_fifo_get();  // Put ADC value at start of buffer
        //get min/max of buffer
        uint16_t min = 0xFFFF;  // Set min to max possible value
        uint16_t max = 0;       // Set max to min possible value
        for (uint16_t i = 0; i < adcBufLen; i++) {  //only use the user selected part of the buffer
            if (EXP_BUFFER[i] < min) min = EXP_BUFFER[i];
            if (EXP_BUFFER[i] > max) max = EXP_BUFFER[i];
        }
        //get average of min/max
        uint8_t avg = (min+max) / 2 / 31;  //read expression raw 12-bit ADC value (0-4095) and convert to 0-132. Our ADC input might read a little low because we use ADC_REF
        if (avg > 127) avg = 127;  //clamp high to 127
        //only update currExpres if there's movement outside dead zone
        if ((avg == 0 || avg == 127) || (abs(avg - INPUT_PHY.prevExpres) > adcDeadZone)) {  //always peg extents, othwerwise enfore dead zone
            INPUT_PHY.currExpres = avg;
        }
    }
    getInputEvents(&INPUT_PHY);  //get events from states
}


/*
* Declared in main.h
*/
INPUT INPUT_PHY = (INPUT) {
    .screenX = 0,  //touch screen
    .screenY = 0,  //touch screen
    .gpioButton = 27,   //GPIO27, pin 32
    .gpioExpres = 28,  //GPIO28, pin 34
    .changedTime = 0,  //no initial time
    .debounceTime = 100000,  //debounce time in us
    .debounceWait = false,  //start state check immediately
    .PRS = false,  //pressed
    .RLS = false,  //releasedShort
    .EXP = false,  //expression
    .currButton = true,  //start with button not pressed = high
    .currExpres = 0,  //expression value
    .prevButton = true,  //start with button not pressed = high
    .prevExpres = 0,  //expression value
    .init = INPUT_PHY_init,
    .check = INPUT_PHY_check
};
