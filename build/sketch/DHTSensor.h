#line 1 "/home/runner/work/aether/aether/DHTSensor.h"
#ifndef DHT_SENSOR_H
#define DHT_SENSOR_H

#include "DHT.h"

class DHTSensor {
public:
    DHTSensor(int pin);
    void setup();

    /**
     * @brief Reads temperature and humidity in a single DHT conversion.
     * Call at most once every DHT_READ_INTERVAL milliseconds.
     */
    void read();

    float getTemperature() const; // Returns INVALID_VALUE if the last read failed
    float getHumidity() const;    // Returns INVALID_VALUE if the last read failed

    // Static constant for error checking elsewhere
    static constexpr float INVALID_VALUE = -999.0;

private:
    DHT _dht;
    float _temperature = INVALID_VALUE;
    float _humidity = INVALID_VALUE;
};

#endif
