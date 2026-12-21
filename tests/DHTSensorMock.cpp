#include "DHTSensorMock.h"

DHTSensor::DHTSensor(int p) {}
void DHTSensor::setup() {}
void DHTSensor::read() {
    readCount++;
    _temperature = mock_temp;
    _humidity = mock_hum;
}
float DHTSensor::getTemperature() const { return _temperature; }
float DHTSensor::getHumidity() const { return _humidity; }
