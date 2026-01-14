#include "tm1637.h"

/* Small delay */
static void TM1637_Delay(void)
{
    for (volatile int i = 0; i < 5000; i++);
}

static void TM1637_Start(TM1637_Handle *htm)
{
    HAL_GPIO_WritePin(htm->clkPort, htm->clkPin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(htm->dioPort, htm->dioPin, GPIO_PIN_SET);
    TM1637_Delay();
    HAL_GPIO_WritePin(htm->dioPort, htm->dioPin, GPIO_PIN_RESET);
}

static void TM1637_Stop(TM1637_Handle *htm)
{
    HAL_GPIO_WritePin(htm->clkPort, htm->clkPin, GPIO_PIN_RESET);
    TM1637_Delay();
    HAL_GPIO_WritePin(htm->dioPort, htm->dioPin, GPIO_PIN_RESET);
    TM1637_Delay();
    HAL_GPIO_WritePin(htm->clkPort, htm->clkPin, GPIO_PIN_SET);
    TM1637_Delay();
    HAL_GPIO_WritePin(htm->dioPort, htm->dioPin, GPIO_PIN_SET);
}

static void TM1637_WriteByte(TM1637_Handle *htm, uint8_t data)
{
    for (uint8_t i = 0; i < 8; i++) {
        HAL_GPIO_WritePin(htm->clkPort, htm->clkPin, GPIO_PIN_RESET);

        HAL_GPIO_WritePin(htm->dioPort, htm->dioPin,
                          (data & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);

        data >>= 1;
        TM1637_Delay();
        HAL_GPIO_WritePin(htm->clkPort, htm->clkPin, GPIO_PIN_SET);
        TM1637_Delay();
    }

    /* IGNORE ACK (IMPORTANT FIX) */
    HAL_GPIO_WritePin(htm->clkPort, htm->clkPin, GPIO_PIN_RESET);
    TM1637_Delay();
    HAL_GPIO_WritePin(htm->clkPort, htm->clkPin, GPIO_PIN_SET);
    TM1637_Delay();
}


static const uint8_t digitMap[] = {
    0x3F,
	0x06,
	0x5B,
	0x4F,
    0x66,
	0x6D,
	0x7D,
	0x07,
    0x7F,
	0x6F
};

void TM1637_Init(TM1637_Handle *htm,
                 GPIO_TypeDef *clkPort, uint16_t clkPin,
                 GPIO_TypeDef *dioPort, uint16_t dioPin)
{
    htm->clkPort = clkPort;
    htm->clkPin  = clkPin;
    htm->dioPort = dioPort;
    htm->dioPin  = dioPin;
    htm->countdown = 0;

    TM1637_Clear(htm);
}

void TM1637_DisplayDecimal(TM1637_Handle *htm, uint16_t number)
{
    uint8_t d[4];

    d[0] = digitMap[(number / 1000) % 10];
    d[1] = digitMap[(number / 100) % 10];
    d[2] = digitMap[(number / 10) % 10];
    d[3] = digitMap[number % 10];

    TM1637_Start(htm);
    TM1637_WriteByte(htm, 0x40);
    TM1637_Stop(htm);

    TM1637_Start(htm);
    TM1637_WriteByte(htm, 0xC0);
    for (uint8_t i = 0; i < 4; i++)
        TM1637_WriteByte(htm, d[i]);
    TM1637_Stop(htm);

    TM1637_Start(htm);
    TM1637_WriteByte(htm, 0x88 | 0x07);
    TM1637_Stop(htm);
}

void TM1637_Clear(TM1637_Handle *htm)
{
    TM1637_DisplayDecimal(htm, 0);
}

void TM1637_Countdown(TM1637_Handle *htm, uint16_t seconds)
{
    htm->countdown = seconds;

    while (htm->countdown > 0) {
        TM1637_DisplayDecimal(htm, htm->countdown);
        HAL_Delay(1000);
        htm->countdown--;
    }

    TM1637_Clear(htm);
}
