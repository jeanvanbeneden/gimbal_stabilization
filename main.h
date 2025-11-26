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

#ifndef MAIN_H
#define MAIN_H

#include "project.h"
#include <stdbool.h>
#include <math.h>
#include <stdio.h>
#include "keypad.h"
#include "gimbal.h"
#include "accelerometer.h"
#include "interface.h"
#include "song.h"

/* Variables globales (à déclarer comme extern ici et à définir dans main.c) */
extern volatile bool gimbalMode; // false = mode test, true = mode gimbal
extern volatile uint32 lastInterruptTime; // Pour l'anti-rebond

/* Prototype de la fonction d'initialisation du système */
void InitializeSystem(void);

#endif /* MAIN_H */
