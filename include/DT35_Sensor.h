#ifndef DT35_SENSOR_H
#define DT35_SENSOR_H

#include "mbed.h"

/**
 * @brief SICK DT35-B15851 Distance Sensor Driver
 *
 * This class provides interface for reading distance from SICK DT35-B15851
 * laser distance sensor using analog voltage output (0-10V).
 *
 * Hardware Requirements:
 * - Voltage divider circuit to convert 0-10V to 0-3.3V
 *   Recommended: R1=6.7kΩ (sensor side), R2=3.3kΩ (GND side)
 *
 * Sensor Specifications:
 * - Measuring range: 50mm to 12,000mm (90% remission)
 * - Resolution: 0.1mm
 * - Output: 0-10V analog (linear)
 */
class DT35_Sensor {
public:
    /**
     * @brief Constructor
     * @param analogPin ADC pin connected to voltage divider output
     * @param voltageRatio Voltage divider ratio (Vout/Vin), default = 0.33 (3.3V/10V)
     * @param minDistance Minimum measuring distance in mm, default = 50mm
     * @param maxDistance Maximum measuring distance in mm, default = 12000mm
     */
    DT35_Sensor(PinName analogPin,
                float voltageRatio = 0.33f,
                float minDistance = 50.0f,
                float maxDistance = 12000.0f);

    /**
     * @brief Read distance from sensor
     * @return Distance in millimeters (mm)
     */
    float readDistance_mm();

    /**
     * @brief Read distance from sensor
     * @return Distance in meters (m)
     */
    float readDistance_m();

    /**
     * @brief Read raw ADC value (0.0 - 1.0)
     * @return Normalized ADC value
     */
    float readRawADC();

    /**
     * @brief Read actual sensor voltage (before divider)
     * @return Voltage in volts (0-10V range)
     */
    float readVoltage();

    /**
     * @brief Check if sensor reading is valid
     * @return true if reading is within valid range
     */
    bool isValid();

private:
    AnalogIn _analogInput;
    float _voltageRatio;    // Voltage divider ratio
    float _minDistance;     // Minimum distance in mm
    float _maxDistance;     // Maximum distance in mm
    float _lastReading;     // Last distance reading in mm

    /**
     * @brief Convert voltage to distance
     * @param voltage Sensor voltage (0-10V)
     * @return Distance in mm
     */
    float voltageToDistance(float voltage);
};

#endif // DT35_SENSOR_H
