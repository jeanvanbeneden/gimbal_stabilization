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

#include "interface.h"
#include "gimbal.h"
#include "main.h"
#include "keypad.h"
#include "song.h"





void InterfaceInit(void) {
   
    LCD_Start();
    LCD_ClearDisplay();
    keypadInit();
    
}

void UpdateLEDs(bool mode) {
    if (mode) {
       
        LED1_Write(1);
        LED2_Write(1);
        LED3_Write(1);
        LED4_Write(1);
    } else {
   
        LED1_Write(0);
        LED2_Write(0);
        LED3_Write(0);
        LED4_Write(0);
    }
}

void ReadKeypad(char* key, char* lastKey) {
    *key = keypadScan();
    
    if (*key != 'z') { 
        if (*key != *lastKey) { 
            *lastKey = *key;
        }
    }
}

void HandleKeypadInput(char* key) {
    switch(*key) {
        case '1': 
            ToggleGimbalMode();
            break;
      
        if (!GetGimbalMode()){
        
            case '2':
                PWM_1_WriteCompare(42000); 
                CyDelay(2000);
            break;
            case '3':
                PWM_1_WriteCompare(46791); 
                CyDelay(2000);
            break;
        
        }
        
    }
}

CY_ISR(SW1_InterruptHandler) {
    uint32 currentTime = CySysTickGetValue();

 
    if ((currentTime - lastInterruptTime) >= DEBOUNCE_TIME_MS) {
      
        ToggleGimbalMode();

     
        lastInterruptTime = currentTime;
    }


    SW1_ClearInterrupt();
}

CY_ISR(isr_uart_rx_Handler) {
    uint8_t status = 0;
    uint8_t rxData;
    
    do {
 
        status = UART_ReadRxStatus();
        if ((status & UART_RX_STS_PAR_ERROR) |
            (status & UART_RX_STS_STOP_ERROR) |
            (status & UART_RX_STS_BREAK) |
            (status & UART_RX_STS_OVERRUN)) {
            LCD_Position(1, 0);
            LCD_PrintString(" UART err ");
        }

        if ((status & UART_RX_STS_FIFO_NOTEMPTY) != 0) {
            rxData = UART_ReadRxData(); 
            
          
            if (!GetGimbalMode()){
                if (rxData == '2') {
                    PWM_1_WriteCompare(42000);                   
                    CyDelay(2000);
                }
                else if (rxData == '3'){
                    PWM_1_WriteCompare(46791);
                    updateFrequency();
                    CyDelay(2000);
                }
            }
            if (rxData == '1') {
           
                ToggleGimbalMode();
            }
            
            
            
            
            
        }
    } while ((status & UART_RX_STS_FIFO_NOTEMPTY) != 0);
}




void PotToServo(uint32_t* potVal) {
    uint32_t val_CMP;
    
    

  
    Mux_Select(0);
    CyDelay(10);
    ADC_StartConvert();
    if(ADC_IsEndConversion(ADC_WAIT_FOR_RESULT)) {
        *potVal = ADC_GetResult32();
        
    }

    // Conversion en millivolts (0 - 5000 mV)
    *potVal = (*potVal * 5000) / 0xFFFF;

    val_CMP = SERVO_MAX_COMPARE - ((*potVal * (SERVO_MAX_COMPARE - SERVO_MIN_COMPARE)) / 5000);
    /*
    LCD_ClearDisplay();
    LCD_Position(0,0);
    LCD_PrintNumber(val_CMP);
    */

    PWM_1_WriteCompare(val_CMP);
   
}

void DisplayAngle(float angle) {
    LCD_Position(0, 0);
    
   
    int entier = (int)angle;
    int decimal1 = (int)((angle - entier) * 10) % 10;
    int decimal2 = (int)((angle - entier) * 100) % 10;
    

    LCD_PrintNumber(entier);
    LCD_PutChar(',');
    LCD_PrintNumber(decimal1);
    LCD_PrintNumber(decimal2);
    CyDelay(5);
    
}
