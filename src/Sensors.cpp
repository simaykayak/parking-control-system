#include "Sensors.h"

void readSensors(SensorState& sensor, int height, bool positionBroken)
{
    if (positionBroken == true)
    {
        sensor.position = -1;
    }
    else
    {
        sensor.position = height;
    }
}