//
// Created by nayer on 4/14/2026.
//

#ifndef BIT_OPERATION_H
#define BIT_OPERATION_H


#define SET_BIT(X, BIT)            ((X) |= (0x1 << (BIT)))
#define CLEAR_BIT(X, BIT)          ((X) &= ~(0x1 << (BIT)))
#define READ_BIT(X, BIT)           (((X) >> (BIT)) & 0x1)
#define TOGGLE_BIT(X, BIT)         ((X) ^= (0x1 << (BIT)))




#endif