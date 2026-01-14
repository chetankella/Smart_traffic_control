#include "traffic_light.h"

void TrafficLight_Init(TrafficLight *light,
                       GPIO_TypeDef *rPort, uint16_t rPin,
                       GPIO_TypeDef *yPort, uint16_t yPin,
                       GPIO_TypeDef *gPort, uint16_t gPin) {

    light->redPort = rPort;
    light->redPin  = rPin;
    light->yellowPort = yPort;
    light->yellowPin  = yPin;
    light->greenPort  = gPort;
    light->greenPin   = gPin;
}

void Light_Red(TrafficLight *light) {
    HAL_GPIO_WritePin(light->redPort, light->redPin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(light->yellowPort, light->yellowPin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(light->greenPort, light->greenPin, GPIO_PIN_RESET);
}

void Light_Yellow(TrafficLight *light) {
    HAL_GPIO_WritePin(light->redPort, light->redPin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(light->yellowPort, light->yellowPin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(light->greenPort, light->greenPin, GPIO_PIN_RESET);
}

void Light_Green(TrafficLight *light) {
    HAL_GPIO_WritePin(light->redPort, light->redPin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(light->yellowPort, light->yellowPin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(light->greenPort, light->greenPin, GPIO_PIN_SET);
}
