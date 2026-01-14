#include "mock_traffic.h"
#include "stm32h5xx_hal.h"

void Generate_Mock_TrafficData(TrafficData data[], uint8_t count)
{
    static uint32_t seed = 123456;   // pseudo-random seed

    for (uint8_t i = 0; i < count; i++) {
        seed = (seed * 1103515245 + 12345);   // LCG algorithm
        data[i].roadIndex = i;
        data[i].vehicleCount = (seed >> 16) % 21; // 0–20 vehicles
    }
}

void Sort_TrafficData_Descending(TrafficData data[], uint8_t count)
{
    TrafficData temp;

    for (uint8_t i = 0; i < count - 1; i++) {
        for (uint8_t j = i + 1; j < count; j++) {
            if (data[j].vehicleCount > data[i].vehicleCount) {
                temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }
}
