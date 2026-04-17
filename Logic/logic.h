//
// Created by nayer on 4/15/2026.
//

#ifndef LOGIC_H
#define LOGIC_H

#include "Std_Types.h"

// System States
typedef enum { STATE_LOCKED, STATE_UNLOCKED, STATE_ALARM } SystemState;

// Function to process the key press
void Security_ProcessKey(uint8 key);

void Security_Reset(void);

void Security_HandleEvents(void); // Checks for Doorbell/Reset flags

// Callbacks for the EXTI driver
void EmergencyReset_Callback(void);
void DoorBell_Callback(void);

#endif