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

#include "project.h"
#include <math.h>

#define PI 3.14
#define N 50
#define CLK_FREQ 24000000UL 

extern uint8_t sineWaveDAC[N];
extern uint8_t indexi;

float signal[N];  

void initSineWave() {
    
    for (int i = 0; i < N; i++) {
        signal[i] = sin(2 * PI * i / N);
    }
}

void setFrequency(float freqHz) {
    
    float Ts = 1.0f / (freqHz * N); 
    uint16_t period = (uint16_t)(CLK_FREQ * Ts);

    Timer_DAC_ISR_Stop();
    Timer_DAC_ISR_WritePeriod(period);
    Timer_DAC_ISR_WriteCounter(0);
    Timer_DAC_ISR_Start();
}

CY_ISR (myISR) {
   
    uint8_t value = 128 + 128 * signal[indexi];  
    VDAC8_SetValue(value);
    indexi++;

    
    if (indexi == N) {
        indexi = 0;
    }

    Timer_DAC_ISR_ReadStatusRegister(); 
}

void updateFrequency() {
    
    uint16_t cmp = PWM_1_ReadCompare();

    float freq ;
    if (cmp < 44311) {
    
    freq = 2000 - (int)( (2000.0 - 50) * (cmp - 39400) / (44311 - 39400) );
    } else {
    
    freq = 50 + (int)( (2000.0 - 50) * (cmp - 44311) / (46791 - 44311) );
    }
    
   
    
    setFrequency(freq);
   
}


/* [] END OF FILE */