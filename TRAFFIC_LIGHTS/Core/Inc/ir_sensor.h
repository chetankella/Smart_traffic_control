#ifndef IR_SENSOR_H
#define IR_SENSOR_H

#include "stm32h5xx_hal.h"

typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
} IR_Sensor;

void IR_Init(IR_Sensor *sensor, GPIO_TypeDef *port, uint16_t pin);
uint8_t IR_IsTriggered(IR_Sensor *sensor);

#endif
