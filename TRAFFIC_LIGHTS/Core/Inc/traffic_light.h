#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H

#include "stm32h5xx_hal.h"

typedef struct {
    GPIO_TypeDef *redPort;
    uint16_t redPin;

    GPIO_TypeDef *yellowPort;
    uint16_t yellowPin;

    GPIO_TypeDef *greenPort;
    uint16_t greenPin;
} TrafficLight;

void TrafficLight_Init(TrafficLight *light,
                       GPIO_TypeDef*, uint16_t,
                       GPIO_TypeDef*, uint16_t,
                       GPIO_TypeDef*, uint16_t);

void Light_Red(TrafficLight *light);
void Light_Yellow(TrafficLight *light);
void Light_Green(TrafficLight *light);

#endif
