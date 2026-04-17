//
// Created by nayer on 4/13/2026.
//
#ifndef SEVEN_SEG_H
#define SEVEN_SEG_H

#include <stdint.h>   // for uint8_t
#include "Gpio.h"

#define SEGMENT_A  GPIO_C, 0
#define SEGMENT_B  GPIO_C, 1
#define SEGMENT_C  GPIO_C, 2
#define SEGMENT_D  GPIO_C, 3
#define SEGMENT_E  GPIO_C, 4
#define SEGMENT_F  GPIO_C, 5
#define SEGMENT_G  GPIO_C, 6

// Initialize all 7 segment pins as output
void SevenSeg_Init(void);

// Display a number from 0 to 9 on the single seven-segment display
void SevenSeg_Display(uint8_t number);

#endif


