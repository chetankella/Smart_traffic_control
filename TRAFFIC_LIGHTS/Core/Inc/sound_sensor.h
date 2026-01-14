#ifndef SOUND_SENSOR_H
#define SOUND_SENSOR_H

#include "stm32h5xx_hal.h"

typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
} SOUND_Sensor;

void SOUND_Init(SOUND_Sensor *sensor, GPIO_TypeDef *port, uint16_t pin);
uint8_t SOUND_IsTriggered(SOUND_Sensor *sensor);

#endif
