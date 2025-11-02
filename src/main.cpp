#include "mbed.h"
#include "DT35_Sensor.h"

// Serial port for debug output
BufferedSerial pc(USBTX, USBRX, 115200);

// Create DT35 sensor object
// Pin A0 (PA_0) is used for analog input
// Voltage ratio = 0.33 (assuming 6.7kΩ and 3.3kΩ divider)
DT35_Sensor distanceSensor(A0, 0.33f, 50.0f, 12000.0f);

// LED for status indication
DigitalOut led(LED1);

int main() {
    printf("\r\n=== SICK DT35-B15851 Distance Sensor Reader ===\r\n");
    printf("Measuring range: 50mm to 12000mm\r\n");
    printf("Resolution: 0.1mm\r\n");
    printf("Analog input pin: A0\r\n");
    printf("===============================================\r\n\r\n");

    // Wait for sensor to stabilize
    ThisThread::sleep_for(1000ms);

    while (true) {
        // Read distance
        float distance_mm = distanceSensor.readDistance_mm();
        float distance_m = distanceSensor.readDistance_m();
        float voltage = distanceSensor.readVoltage();
        float rawADC = distanceSensor.readRawADC();

        // Print readings
        printf("Distance: %7.1f mm (%5.3f m) | Voltage: %5.2f V | ADC: %5.3f",
               distance_mm, distance_m, voltage, rawADC);

        // Check validity
        if (distanceSensor.isValid()) {
            printf(" [OK]\r\n");
            led = !led; // Toggle LED
        } else {
            printf(" [OUT OF RANGE]\r\n");
            led = 0;
        }

        // Wait before next reading
        ThisThread::sleep_for(100ms); // 10Hz update rate
    }
}
