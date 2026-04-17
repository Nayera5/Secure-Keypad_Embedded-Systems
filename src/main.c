#include "Rcc.h"
#include "Gpio.h"
#include "Exti.h"
#include "Keypad.h"
#include "SevenSeg.h"
#include "logic.h"
#include "Led.h"

int main() {

    // 1. Initialize RCC and enable clocks
    Rcc_Init();
    Rcc_Enable(RCC_GPIOA);   // For LEDs and EXTI buttons
    Rcc_Enable(RCC_GPIOC);   // For 7-Seg
    Rcc_Enable(RCC_GPIOD);   // For Keypad
    Rcc_Enable(RCC_SYSCFG);  // Required for EXTI

    // 2. Initialize peripherals
    Led_Init();
    SevenSeg_Init();
    Keypad_Init();

    // 3. Configure Interrupts with priorities

    // Emergency Reset - HIGHEST PRIORITY (0) on PA8
    Exti_Init(EXTI_LINE_8, EXTI_PORT_A, EXTI_EDGE_FALLING, EmergencyReset_Callback);
    Exti_SetPriority(EXTI_LINE_8, EXTI_PRIORITY_0);  // Highest priority
    Exti_Enable(EXTI_LINE_8);

    // Door Bell - LOWEST PRIORITY (3) on PA9
    Exti_Init(EXTI_LINE_9, EXTI_PORT_A, EXTI_EDGE_FALLING, DoorBell_Callback);
    Exti_SetPriority(EXTI_LINE_9, EXTI_PRIORITY_3);  // Lowest priority
    Exti_Enable(EXTI_LINE_9);

    // 4. Start in a clean state (LOCKED with zero failures)
    Security_Reset();

    uint8 key = 0;

    while (1) {

        Security_HandleEvents();

        // Scan Keypad for key presses
        key = Keypad_Scan();

        // Process key if one is pressed (non-zero return from Keypad_Scan)
        if (key != 0) {
            Security_ProcessKey(key);
        }


    }

    return 0;
}