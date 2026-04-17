#include "Led.h"
#include "Gpio.h"
#include "Utils.h"
#include "Rcc.h"

#define LED_PORT        GPIO_A
#define PROGRESS_COUNT  4

void Led_Init(void) {
    Rcc_Enable(RCC_GPIOA);
    uint8 i;
    // Initialize pins 0 through 6
    for (i = 0; i <= 6; i++) {
        Gpio_Init(LED_PORT, i, GPIO_OUTPUT, GPIO_PUSH_PULL);
    }
    Led_ClearAll();
}

void Led_SetProgress(uint8 count) {
    uint8 i;
    for (i = 0; i < PROGRESS_COUNT; i++) {
        // Uses the hardware pins 0, 1, 2, 3
        Gpio_WritePin(LED_PORT, i, (i < count) ? HIGH : LOW);
    }
}

// These functions now use the defines coming from Led.h
void Led_SetSuccess(uint8 on) {
    Gpio_WritePin(LED_PORT, LED_SUCCESS_PIN, on ? HIGH : LOW);
}

void Led_SetAlarm(uint8 on)   {
    Gpio_WritePin(LED_PORT, LED_ALARM_PIN, on ? HIGH : LOW);
}

void Led_PulseBell(void) {
    Gpio_WritePin(LED_PORT, LED_BELL_PIN, HIGH);
    delay_ms(300); // Note: MCU freezes during this time
    Gpio_WritePin(LED_PORT, LED_BELL_PIN, LOW);
}

void Led_ClearAll(void) {
    uint8 i;
    for (i = 0; i <= 6; i++) {
        Gpio_WritePin(LED_PORT, i, LOW);
    }
}