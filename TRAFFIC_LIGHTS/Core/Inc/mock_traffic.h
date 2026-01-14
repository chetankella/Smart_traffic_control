#ifndef MOCK_TRAFFIC_H
#define MOCK_TRAFFIC_H

#include <stdint.h>

typedef struct {
    uint8_t roadIndex;     // 0,1,2,3
    uint8_t vehicleCount;  // number of vehicles detected
} TrafficData;

void Generate_Mock_TrafficData(TrafficData data[], uint8_t count);

void Sort_TrafficData_Descending(TrafficData data[], uint8_t count);

#endif

