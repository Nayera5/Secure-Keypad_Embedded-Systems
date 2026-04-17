//
// Created by nayer on 4/15/2026.
//

#include "logic.h"
#include "SevenSeg.h"
#include "Keypad.h"
#include "Led.h"
#include "Utils.h"

static const uint8 PASSWORD[] = {'2', '4', '6', '8'};
#define PASSWORD_LENGTH (sizeof(PASSWORD) / sizeof(PASSWORD[0]))
#define MAX_FAILURES    4
static uint8 enteredPassword[4];       // Buffer to store what the user types
static uint8 passwordIndex = 0;
static uint8 failureCount = 0;
static SystemState currentState = STATE_LOCKED;

// Volatile flags for Interrupts
static volatile uint8 doorbellFlag = 0;


// --- EXTI Callbacks ---
void EmergencyReset_Callback(void) { if (currentState == STATE_ALARM) {
    // Output: Clear alarm indicator, clear sequence progress, reset failure history
    Security_Reset();
} }
void DoorBell_Callback(void)      { doorbellFlag = 1; }

// Mealy State Machine - outputs determined by current state AND inputs
void Security_ProcessKey(uint8 key) {
    // ALARM state: ignore all keypad inputs
    if (currentState == STATE_ALARM) return;

    // UNLOCKED state handling
    if (currentState == STATE_UNLOCKED) {
        if (key == '#') {
            currentState = STATE_LOCKED;
            Led_SetSuccess(0);
            passwordIndex = 0;
        }
        return;
    }

    // LOCKED state - buffer the key and light progress LED immediately
    enteredPassword[passwordIndex] = key;
    passwordIndex++;
    Led_SetProgress(passwordIndex);

    // Only evaluate once all 4 digits are entered
    if (passwordIndex == PASSWORD_LENGTH) {
        delay_ms(150);

        // Compare full entered password against the correct password
        uint8 correct = 1;
        uint8 i;
        for (i = 0; i < 4; i++) {
            if (enteredPassword[i] != PASSWORD[i]) {
                correct = 0;
                break;
            }
        }

        if (correct) {
            // Correct password -> UNLOCKED
            currentState = STATE_UNLOCKED;
            Led_SetSuccess(1);
            Led_SetProgress(0);
        } else {
            // Wrong password -> increment failure, clear progress
            failureCount++;
            SevenSeg_Display(failureCount);
            Led_SetProgress(0);

            if (failureCount == MAX_FAILURES) {
                currentState = STATE_ALARM;
                Led_SetAlarm(1);
            }
        }

        // Reset index either way
        passwordIndex = 0;
    }
}

// Handle interrupt-triggered events
void Security_HandleEvents(void) {

    // Door Bell - Lower priority interrupt
    if (doorbellFlag) {
        doorbellFlag = 0;
        // Mealy: Door Bell triggered - Output: Pulse doorbell indicator
        // Next State: Remain in current state (sequence progress unaffected)
        Led_PulseBell();
    }
}

void Security_Reset(void) {
    currentState = STATE_LOCKED;
    failureCount = 0;
    passwordIndex = 0;
    SevenSeg_Display(0);
    Led_ClearAll();
}