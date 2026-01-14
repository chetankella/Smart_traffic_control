#include "sound_sensor.h"

void SOUND_Init(SOUND_Sensor *sensor, GPIO_TypeDef *port, uint16_t pin) {
    sensor->port = port;
    sensor->pin = pin;
}

uint8_t SOUND_IsTriggered(SOUND_Sensor *sensor) {
    // Most IR sensors give LOW when object detected
    return (HAL_GPIO_ReadPin(sensor->port, sensor->pin) == GPIO_PIN_RESET);
}
