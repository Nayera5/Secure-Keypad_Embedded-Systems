#ifndef LED_H
#define LED_H

#include "Std_Types.h"

// --- Hardware Mapping ---
#define LED_PROGRESS_START_PIN 0  // PA0, PA1, PA2, PA3
#define LED_SUCCESS_PIN        4  // PA4
#define LED_ALARM_PIN          5  // PA5
#define LED_BELL_PIN           6  // PA6

// --- Function Prototypes ---
void Led_Init(void);
void Led_SetProgress(uint8 count);   // 0–4 digits confirmed
void Led_SetSuccess(uint8 on);
void Led_SetAlarm(uint8 on);
void Led_PulseBell(void);
void Led_ClearAll(void);

#endif