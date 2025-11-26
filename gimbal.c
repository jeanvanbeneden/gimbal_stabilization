/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * CONFIDENTIAL AND PROPRIETARY INFORMATION
 * WHICH IS THE PROPERTY OF your company.
 *
 * ========================================
*/

#include "gimbal.h"
#include "interface.h"
#include "main.h"
#include "song.h"



void GimbalInit(void) {
    
    PWM_1_Start();
    LCD_Start();
    UART_Init();
    UART_Start();
}

void UpdateGimbalMode(bool newMode) {
    gimbalMode = newMode;
    UpdateLEDs(gimbalMode);
}

bool GetGimbalMode(void) {
    return gimbalMode;
}

void ToggleGimbalMode(void) {
    gimbalMode = !gimbalMode;
    UpdateLEDs(gimbalMode);
}

void TestModeOperation(uint32_t* potVal) {
   
    uint16 rawZ;
    float angle;
    PotToServo(potVal);
    
    Mux_Select(1);
    CyDelay(10);
    ADC_StartConvert();
    
    if (ADC_IsEndConversion(ADC_WAIT_FOR_RESULT)) {
        rawZ = ADC_GetResult16();
        angle = CalculateAngle(rawZ);
        
        
        
    }
} 
   
    
   

