#line 1 "/home/runner/work/aether/aether/DHTSensor.cpp"
#include "DHTSensor.h"

DHTSensor::DHTSensor(int pin) : _dht(pin, DHT22) {}

void DHTSensor::setup() {
    _dht.begin();
}

void DHTSensor::read() {
    // The DHT library caches a conversion for its 2 s minimum interval, so the
    // second getter reuses the first reading instead of pulsing the data pin
    // again. Call this no more often than DHT_READ_INTERVAL.
    float temperature = _dht.readTemperature();
    float humidity = _dht.readHumidity();

    _temperature = isnan(temperature) ? INVALID_VALUE : temperature;
    _humidity = isnan(humidity) ? INVALID_VALUE : humidity;
}

float DHTSensor::getTemperature() const {
    return _temperature;
}

float DHTSensor::getHumidity() const {
    return _humidity;
}
