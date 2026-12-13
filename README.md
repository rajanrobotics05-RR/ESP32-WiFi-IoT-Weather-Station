ESP32 Wi-Fi IoT Weather Station

Rajan Robotics – Vision to Reality

Project Overview

This project demonstrates an IoT-based weather monitoring system using ESP32 and the BME280 environmental sensor.

The system measures temperature, relative humidity and atmospheric pressure. It also calculates an estimated altitude using the measured pressure.

The readings are displayed on a 0.96-inch OLED display and made available through a Wi-Fi web dashboard that can be accessed using a smartphone or computer.

Features

- Real-time temperature monitoring
- Relative humidity measurement
- Atmospheric pressure measurement
- Estimated altitude calculation
- OLED display
- Wi-Fi access point
- Smartphone-friendly web dashboard
- Automatic sensor data refresh
- No internet connection required

Hardware Requirements

Component| Quantity
ESP32 DevKit V1| 1
BME280 sensor module| 1
0.96-inch I2C OLED display| 1
Breadboard| 1
Jumper wires| As required
USB cable| 1

Circuit Connections

Both modules communicate with ESP32 using I2C.

ESP32| BME280| OLED
3.3V| VIN| VCC
GND| GND| GND
GPIO 21| SDA| SDA
GPIO 22| SCL| SCL

I2C Addresses

- BME280: 0x76 or 0x77
- OLED: 0x3C

The actual addresses depend on the modules used.

Software Requirements

- Arduino IDE
- ESP32 board package
- Adafruit BME280 Library
- Adafruit Unified Sensor Library
- Adafruit GFX Library
- Adafruit SSD1306 Library

Install these libraries through Arduino IDE Library Manager.

Wi-Fi Configuration

The ESP32 creates its own Wi-Fi access point.

Parameter| Value
SSID| Rajan_Robotics
Password| RR123456
Dashboard IP| 192.168.4.1

How to Use

1. Connect the BME280 and OLED to ESP32 according to the connection table.
2. Install the required Arduino libraries.
3. Upload the Arduino sketch.
4. Open the Serial Monitor at 115200 baud.
5. Connect a smartphone to the Rajan_Robotics Wi-Fi network.
6. Enter the password RR123456.
7. Open http://192.168.4.1 in a browser.
8. View live temperature, humidity, pressure and estimated altitude readings.

Working Principle

1. The BME280 senses environmental conditions.
2. ESP32 reads the sensor values through I2C.
3. The readings are displayed on the OLED.
4. ESP32 hosts a web server using its Wi-Fi access point.
5. The smartphone requests the latest readings from the ESP32.
6. The dashboard updates the displayed values automatically.

Applications

- Indoor environmental monitoring
- Educational weather station
- IoT and embedded systems demonstrations
- Greenhouse monitoring prototypes
- Environmental data collection
- Smart home monitoring

Learning Outcomes

- ESP32 I2C communication
- BME280 sensor interfacing
- OLED display programming
- Wi-Fi access point configuration
- Web server development
- Real-time sensor data monitoring
- Environmental parameter measurement

Important Notes

- Use a BME280 sensor, not BMP280. BMP280 does not measure humidity.
- Sensor I2C addresses may vary.
- Altitude is estimated using atmospheric pressure and a reference sea-level pressure; it is not a precise GPS altitude.
- Sensor readings depend on placement, calibration and environmental conditions.
- This is an educational monitoring prototype, not a certified weather instrument.

Project Information

Project Number: 17
Project Name: ESP32 Wi-Fi IoT Weather Station
Organisation: Rajan Robotics
Tagline: Vision to Reality
Registration: UDYAM-TN-27-0023934

License

This project is provided for educational and demonstration purposes. You may adapt it for learning and non-commercial projects with appropriate attribution.

---
![ESP32 Wi-Fi IoT Weather Station - Rajan Robotics](images/ESP32_WiFi_IoT_Weather_Station.png)

---

Rajan Robotics – Vision to Reality
