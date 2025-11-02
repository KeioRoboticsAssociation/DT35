#include "DT35_Sensor.h"

DT35_Sensor::DT35_Sensor(PinName analogPin,
                         float voltageRatio,
                         float minDistance,
                         float maxDistance)
    : _analogInput(analogPin),
      _voltageRatio(voltageRatio),
      _minDistance(minDistance),
      _maxDistance(maxDistance),
      _lastReading(0.0f) {
}

float DT35_Sensor::readRawADC() {
    return _analogInput.read(); // Returns 0.0 to 1.0
}

float DT35_Sensor::readVoltage() {
    float adcValue = readRawADC();
    // Convert ADC value to actual sensor voltage
    // ADC reads 0-3.3V, but sensor outputs 0-10V
    // Actual voltage = ADC voltage / voltage ratio
    float adcVoltage = adcValue * 3.3f;
    float sensorVoltage = adcVoltage / _voltageRatio;
    return sensorVoltage;
}

float DT35_Sensor::voltageToDistance(float voltage) {
    // SICK DT35 has linear voltage-to-distance relationship
    // 0V = minimum distance (50mm)
    // 10V = maximum distance (12000mm)
    // Distance = minDistance + (voltage / 10V) * (maxDistance - minDistance)

    float distanceRange = _maxDistance - _minDistance;
    float distance = _minDistance + (voltage / 10.0f) * distanceRange;

    return distance;
}

float DT35_Sensor::readDistance_mm() {
    float voltage = readVoltage();
    _lastReading = voltageToDistance(voltage);
    return _lastReading;
}

float DT35_Sensor::readDistance_m() {
    return readDistance_mm() / 1000.0f;
}

bool DT35_Sensor::isValid() {
    return (_lastReading >= _minDistance && _lastReading <= _maxDistance);
}
