#include "main.h"


#define SERVO_MIN_COMPARE  42000
#define SERVO_MAX_COMPARE  46800



volatile bool gimbalMode = false; 
volatile uint32 lastInterruptTime = 0; 
uint8_t sineWaveDAC[N];
uint8_t indexi = 0;


void InitializeSystem(void) {
    
    CyGlobalIntEnable;
    CySysTickStart();
    
    
    GimbalInit();
    AccelerometerInit();
    InterfaceInit();
    initSineWave();
    VDAC8_Start();
    VDAC8_SetValue(0);  

    Timer_DAC_ISR_Start(); 
    
   
    SW1_IRQ_StartEx(SW1_InterruptHandler);
    UART_IRQ_StartEx(isr_uart_rx_Handler);
    ISR_Timer_DAC_StartEx(myISR);  
    
    UpdateLEDs(gimbalMode);
}

int main(void) {
    
    InitializeSystem();
    
    char key = 'z';
    char last_key = 'z';
    uint32_t potVal = 0;
    
    for(;;) {
        
        ReadKeypad(&key, &last_key);
        HandleKeypadInput(&key);
        
        
        if (!gimbalMode) {
            
            TestModeOperation(&potVal);
        } else {
            
            GimbalModeOperation();
            
        }
    
        updateFrequency();
        
        
        
        
        
       
        
    }
    
    
    

    
}