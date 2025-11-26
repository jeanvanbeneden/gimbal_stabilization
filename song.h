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

#ifndef SONG_H
#define SONG_H

#include "project.h"

#define N 100  // Taille du tableau pour la sinusoïde

extern uint8_t sineWaveDAC[N];  // Tableau pour les valeurs du DAC
extern uint8_t indexi;  // Index pour parcourir la sinusoïde
extern float signal[N];  // Tableau contenant les valeurs de la sinusoïde

// Fonction pour initialiser la sinusoïde
void initSineWave(void);

// Fonction pour définir la fréquence du signal sinusoïdal
void setFrequency(float freqHz);

CY_ISR (myISR);

// Fonction pour mettre à jour la fréquence en fonction de la valeur CMP du servo
void updateFrequency(void);

#endif /* SONG_H */

/* [] END OF FILE */
