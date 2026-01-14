#ifndef TM1637_H
#define TM1637_H

#include "stm32h5xx_hal.h"
#include <stdint.h>





typedef struct
{
    GPIO_TypeDef *clkPort;
    uint16_t clkPin;
    GPIO_TypeDef *dioPort;
    uint16_t dioPin;
    uint16_t countdown;
} TM1637_Handle;

void TM1637_Init(TM1637_Handle *htm,
                 GPIO_TypeDef *clkPort, uint16_t clkPin,
                 GPIO_TypeDef *dioPort, uint16_t dioPin);

void TM1637_DisplayDecimal(TM1637_Handle *htm, uint16_t number);
void TM1637_Clear(TM1637_Handle *htm);
void TM1637_Countdown(TM1637_Handle *htm, uint16_t seconds);


#endif
