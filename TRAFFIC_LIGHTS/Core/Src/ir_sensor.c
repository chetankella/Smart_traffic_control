#include "ir_sensor.h"

void IR_Init(IR_Sensor *sensor, GPIO_TypeDef *port, uint16_t pin) {
    sensor->port = port;
    sensor->pin = pin;
}

uint8_t IR_IsTriggered(IR_Sensor *sensor) {
    // Most IR sensors give LOW when object detected
    return (HAL_GPIO_ReadPin(sensor->port, sensor->pin) == GPIO_PIN_RESET);
}
