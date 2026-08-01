#include <xc.h>                       
#include <string.h>                   
#include "message_handler.h"         
#include "msg_id.h"                   
#include "can.h"                      
#include "clcd.h"                     
#include "uart.h"                     

volatile unsigned char led_state = LED_OFF, status = e_ind_off;  

// Handle received speed data
void handle_speed_data(uint8_t *data, uint8_t len)
{
    clcd_print(data,LINE2(0));
}

// Handle received gear data
void handle_gear_data(uint8_t *data, uint8_t len) 
{
    clcd_putch(*data, LINE2(4));               
}

// Handle received RPM data
void handle_rpm_data(uint8_t *data, uint8_t len) 
{
    clcd_print(data,LINE2(7));
}

// Handle received engine temperature data (not implemented)
void handle_engine_temp_data(uint8_t *data, uint8_t len) 
{
    // Reserved for future use
}

// Handle received indicator status data
void handle_indicator_data(uint8_t *data, uint8_t len) 
{
    static unsigned char toggle = 0;
        toggle = !toggle;
    if (*data == 0) {
        LEFT_IND_OFF();                        
        RIGHT_IND_OFF();
        clcd_print("OFF", LINE2(13));          
    }
    else if (*data == 1) {
       if (toggle) LEFT_IND_ON();
       else LEFT_IND_OFF();
       RIGHT_IND_OFF();
        clcd_print("<-", LINE2(13));          
    }
    else if (*data == 2) {
        if (toggle) RIGHT_IND_ON();
        else RIGHT_IND_OFF();  
        LEFT_IND_OFF();   
        clcd_print("->", LINE2(13));          
    }
    
}

// Process all incoming CAN messages
void process_canbus_data() 
{
    uint16_t msg_id;                           
    uint8_t data[8];                           
    uint8_t len;                               

    can_receive(&msg_id, data, &len);         

    
    switch (msg_id)
    {
        case SPEED_MSG_ID: 
            handle_speed_data(data, len);      // Call speed handler
            break;

        case GEAR_MSG_ID:   
            handle_gear_data(data, len);       // Call gear handler
            break;

        case RPM_MSG_ID:   
            handle_rpm_data(data, len);        // Call RPM handler
            break;

        case INDICATOR_MSG_ID:    
            handle_indicator_data(data, len);  // Call indicator handler
            break;
    }
}

