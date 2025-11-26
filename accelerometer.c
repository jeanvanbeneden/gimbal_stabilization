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

#include "accelerometer.h"
#include "interface.h"
#include "main.h"

void AccelerometerInit(void) {
    
    ADC_Start();
    Mux_Start();
}

void ReadAccelerometer(uint32* zValue) {
    
    Mux_Select(1); 
    ADC_StartConvert();
    if (ADC_IsEndConversion(ADC_WAIT_FOR_RESULT)) {
        *zValue = ADC_GetResult16();
    }
}

float CalculateAngle(uint16 rawZ) {
    float angle = 0.0f;
    
    
    if (rawZ >= RAW_0_DEG) {
        angle = 0.0f;
    } 
    else if (rawZ <= RAW_180_DEG) {
        angle = 180.0f;
    } 
    else if (rawZ <= RAW_90_DEG) {
        
        float ratio = (float)(RAW_90_DEG - rawZ) / (RAW_90_DEG - RAW_180_DEG);
        angle = 90.0f + (ratio * 90.0f);
    } 
    else {
        
        float ratio = (float)(RAW_0_DEG - rawZ) / (RAW_0_DEG - RAW_90_DEG);
        angle = ratio * 90.0f;
    }
    
    
    int angle2 = (int)(angle * 1000);

    
    DisplayAngle(angle);
    LCD_Position(1,0);
    LCD_PrintNumber(rawZ);
    

    
    char buffer[30];  
    
    
    int angleIntegerPart = angle2 / 1000;
    int angleDecimalPart = angle2 % 1000;

   
    sprintf(buffer, "Angle: %d.%03d    RawZ: %d", angleIntegerPart, angleDecimalPart, rawZ);
    
  
    UART_PutString(buffer);
    UART_PutString("\n");
    
    return angle;
}



// Fonction pour effectuer l'interpolation linéaire.

// Celui ci est moins performant que le cmpFromRawz utilisé

/*
unsigned int cmpFromRawz(uint16_t rawZ) {
    double m = 0.56153;
    double p = 30710.23386;

    double cmp = m * rawZ + p;

    // On arrondit et on cast en uint16_t
    return (cmp + 0.5);
}

*/

unsigned int cmpFromRawz(uint16_t rawz) {
   
    int rawz_points[10] = {19750, 20000, 20600, 21000, 21170, 21810, 23750, 27650, 28400, 28850};
    unsigned int cmp_points[10] = {39378, 42550, 42914, 42790, 43121, 43559, 44311, 45858, 46656, 46791};
    
   
    const int n_points = 10;
    
  
    int i;
    for (i = 0; i < n_points - 1; i++) {
        if (rawz >= rawz_points[i] && rawz <= rawz_points[i+1]) {
            break;
        }
    }
    

    if (rawz < rawz_points[0]) {
        return cmp_points[0];
    }
    if (rawz > rawz_points[n_points - 1]) {
        return cmp_points[n_points - 1];
    }
    

    float t = (float)(rawz - rawz_points[i]) / (rawz_points[i+1] - rawz_points[i]);
    unsigned int cmp = (unsigned int)((1.0f - t) * cmp_points[i] + t * cmp_points[i+1]);
    
    return cmp;
}


void GimbalModeOperation(void) {
    uint16 rawZ;
    float angle;
    unsigned int cmp_value;

    Mux_Select(1);
    CyDelay(1);
    ADC_StartConvert();
    
    if (ADC_IsEndConversion(ADC_WAIT_FOR_RESULT)) {
        rawZ = ADC_GetResult16();
        angle=CalculateAngle(rawZ);
        
 
        cmp_value = cmpFromRawz(rawZ);
        
        PWM_1_WriteCompare(cmp_value);
        DisplayAngle(angle);
      
    }
}

void DisplayRawValues(void) {
    uint32 zValue = 0;
    
    
    
    while(1) {
       
        Mux_Select(1);
        ADC_StartConvert();
        if(ADC_IsEndConversion(ADC_WAIT_FOR_RESULT)) {
            zValue = ADC_GetResult16();
        }
        
        
        LCD_Position(1, 0);
        LCD_PrintNumber(zValue);      
        CyDelay(250); 
    }
}




