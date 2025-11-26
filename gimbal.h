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

#ifndef GIMBAL_H
#define GIMBAL_H

#include "project.h"
#include <stdbool.h>

/* Définitions */
#define DEBOUNCE_TIME_MS 10 // Temps d'anti-rebond en millisecondes
#define SERVO_MIN_COMPARE 42000 // Valeur pour 0°
#define SERVO_MAX_COMPARE 46800 // Valeur pour 180°

/* Prototypes des fonctions */
void GimbalInit(void); // Initialise le système gimbal
void UpdateGimbalMode(bool newMode); // Met à jour le mode et les LEDs
bool GetGimbalMode(void); // Récupère le mode actuel
void ToggleGimbalMode(void);
void TestModeOperation(uint32_t* potVal); // Opérations en mode test

#endif /* GIMBAL_H */
