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

#ifndef INTERFACE_H
#define INTERFACE_H

#include "project.h"
#include <stdbool.h>
    

/* Prototypes des fonctions */
void InterfaceInit(void); // Initialise tous les composants d'interface
void UpdateLEDs(bool mode); // Met à jour les LEDs en fonction du mode
void ReadKeypad(char* key, char* lastKey); // Lit le clavier
void HandleKeypadInput(char* key); // Gère les entrées du clavier
CY_ISR_PROTO(SW1_InterruptHandler); // Prototype du gestionnaire d'interruption SW1
CY_ISR(isr_uart_rx_Handler);
/* Fonctions pour la conversion et l'affichage */
void PotToServo(uint32_t* potVal); // Convertit la valeur du potentiomètre en angle de servo
void DisplayAngle(float angle); // Affiche l'angle sur l'écran LCD

#endif /* INTERFACE_H */
