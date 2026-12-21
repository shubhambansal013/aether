#ifndef DHTSENSOR_MOCK_H
#define DHTSENSOR_MOCK_H

#include "Arduino.h"

class DHTSensor {
public:
    DHTSensor(int pin);
    void setup();
    void read();
    float getTemperature() const;
    float getHumidity() const;

    float mock_temp = 25.0;
    float mock_hum = 50.0;
    int readCount = 0;

private:
    float _temperature = -999.0;
    float _humidity = -999.0;
};

#endif
