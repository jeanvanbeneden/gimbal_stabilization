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
#ifndef ACCELEROMETER_H
#define ACCELEROMETER_H
#include "project.h"

/* Définitions pour l'accéléromètre */
#define RAW_0_DEG   28800
#define RAW_90_DEG  23750   
#define RAW_180_DEG 19700

/* Définitions pour le filtre */
#define FILTER_SIZE 10  // Taille du buffer pour la moyenne mobile
#define MAX_STEP 50     // Limite de changement maximum pour le mouvement du servo

/* Prototypes des fonctions */
void AccelerometerInit(void);
void ReadAccelerometer(uint32* zValue);


float CalculateAngle(uint16 rawZ);
unsigned int cmpFromRawz(uint16_t rawz);

void GimbalModeOperation(void); // Opérations en mode gimbal
void DisplayRawValues(void); // Affiche les valeurs brutes de l'accéléromètre

#endif /* ACCELEROMETER_H */