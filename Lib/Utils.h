#ifndef UTILS_H
#define UTILS_H

#include "Std_Types.h"

// Approximate delay (assumes ~16 MHz HSI, adjust multiplier if using PLL)
static inline void delay_ms(uint32 ms) {
    volatile uint32 i;
    for (i = 0; i < ms * 3200UL; i++);
}

#endif