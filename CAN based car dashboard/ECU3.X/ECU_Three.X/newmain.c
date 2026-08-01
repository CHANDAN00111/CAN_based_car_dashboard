#include <xc.h>
#include <stdint.h>
#include "can.h"
#include "clcd.h"
#include "msg_id.h"
#include "message_handler.h"
//#include "isr.h"
#include "timer0.h"

static void init_leds() {
    TRISB = 0x08; 
    PORTB = 0x00;
}

static void init_config(void) {
    
    init_clcd();
    init_can();
    init_leds();


}

void main(void) {
    
    init_config();
    
    clcd_print("SP GR RPM IND",LINE1(0));

    /* ECU1 main loop */
    while (1) {
        // Read CAN Bus data and handle it
        process_canbus_data();
    }

    return;
}
