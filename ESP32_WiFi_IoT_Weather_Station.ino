
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// -------- Wi-Fi Access Point --------
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// -------- I2C Pins --------
#define SDA_PIN 21
#define SCL_PIN 22

// -------- OLED Settings --------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// -------- BME280 --------
Adafruit_BME280 bme;
bool bmeFound = false;

// Reference sea-level pressure in hPa.
// Adjust this value for better altitude estimates.
const float SEA_LEVEL_PRESSURE_HPA = 1013.25;

// -------- Web Server --------
WebServer server(80);

// -------- Sensor Values --------
float temperature = 0;
float humidity = 0;
float pressure = 0;
float altitude = 0;

unsigned long lastReadTime = 0;
const unsigned long readInterval = 2000;

// -------- Web Dashboard --------
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics Weather Station</title>
<style>
body {
  font-family: Arial, sans-serif;
  background: #101b2b;
  color: white;
  text-align: center;
  padding: 15px;
}
.container {
  max-width: 500px;
  margin: auto;
}
h2 { color: #ff4545; }
.grid {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 12px;
}
.card {
  background: #20344d;
  padding: 20px 8px;
  border-radius: 12px;
}
.value {
  font-size: 26px;
  font-weight: bold;
  color: #42d9ff;
}
.label {
  font-size: 14px;
  color: #dddddd;
}
.footer {
  margin-top: 20px;
  font-size: 13px;
  color: #bbbbbb;
}
</style>
</head>
<body>
<div class="container">
<h2>RAJAN ROBOTICS</h2>
<h3>IoT Weather Station</h3>
<p>Live Environmental Monitoring</p>

<div class="grid">
  <div class="card">
    <div class="label">Temperature</div>
    <div class="value" id="temp">--</div>
    <div>°C</div>
  </div>

  <div class="card">
    <div class="label">Humidity</div>
    <div class="value" id="hum">--</div>
    <div>% RH</div>
  </div>

  <div class="card">
    <div class="label">Pressure</div>
    <div class="value" id="pres">--</div>
    <div>hPa</div>
  </div>

  <div class="card">
    <div class="label">Estimated Altitude</div>
    <div class="value" id="alt">--</div>
    <div>m</div>
  </div>
</div>

<p id="status">Connecting to sensor...</p>

<div class="footer">
Vision to Reality<br>
Rajan Robotics
</div>
</div>

<script>
async function updateData() {
  try {
    const response = await fetch('/data');
    if (!response.ok) throw new Error('Sensor data unavailable');

    const d = await response.json();

    document.getElementById('temp').innerText =
      Number(d.temperature).toFixed(1);

    document.getElementById('hum').innerText =
      Number(d.humidity).toFixed(1);

    document.getElementById('pres').innerText =
      Number(d.pressure).toFixed(1);

    document.getElementById('alt').innerText =
      Number(d.altitude).toFixed(1);

    document.getElementById('status').innerText =
      'Last updated: ' + new Date().toLocaleTimeString();
  }
  catch(error) {
    document.getElementById('status').innerText =
      'Unable to read sensor data';
  }
}

updateData();
setInterval(updateData, 3000);
</script>
</body>
</html>
)rawliteral";

// -------- Read Sensor --------
void readSensor() {
  if (!bmeFound) return;

  temperature = bme.readTemperature();
  humidity = bme.readHumidity();
  pressure = bme.readPressure() / 100.0F;

  altitude = bme.readAltitude(SEA_LEVEL_PRESSURE_HPA);
}

// -------- OLED Display --------
void updateOLED() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("RAJAN ROBOTICS");
  display.println("----------------");

  if (!bmeFound) {
    display.setTextSize(1);
    display.setCursor(0, 28);
    display.println("BME280 NOT FOUND");
    display.display();
    return;
  }

  display.setCursor(0, 18);
  display.print("Temp: ");
  display.print(temperature, 1);
  display.println(" C");

  display.setCursor(0, 30);
  display.print("Humidity: ");
  display.print(humidity, 1);
  display.println(" %");

  display.setCursor(0, 42);
  display.print("Pressure: ");
  display.print(pressure, 1);
  display.println(" hPa");

  display.setCursor(0, 54);
  display.print("Altitude: ");
  display.print(altitude, 1);
  display.println(" m");

  display.display();
}

// -------- Web Page --------
void handleRoot() {
  server.send_P(200, "text/html", webpage);
}

// -------- JSON Sensor Data --------
void handleData() {
  if (!bmeFound) {
    server.send(503, "application/json",
                "{\"error\":\"BME280 not detected\"}");
    return;
  }

  String json = "{";
  json += "\"temperature\":" + String(temperature, 2) + ",";
  json += "\"humidity\":" + String(humidity, 2) + ",";
  json += "\"pressure\":" + String(pressure, 2) + ",";
  json += "\"altitude\":" + String(altitude, 2);
  json += "}";

  server.send(200, "application/json", json);
}

// -------- Setup --------
void setup() {
  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);

  // Start OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED not detected!");
  } else {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("RAJAN ROBOTICS");
    display.println("Weather Station");
    display.display();
  }

  // Detect BME280
  bmeFound = bme.begin(0x76, &Wire);

  if (!bmeFound) {
    bmeFound = bme.begin(0x77, &Wire);
  }

  if (bmeFound) {
    Serial.println("BME280 detected!");
    readSensor();
  } else {
    Serial.println("BME280 not detected!");
  }

  updateOLED();

  // Start Wi-Fi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("Wi-Fi Weather Station Started");
  Serial.print("SSID: ");
  Serial.println(ssid);
  Serial.print("Dashboard IP: ");
  Serial.println(WiFi.softAPIP());

  // Web server routes
  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();
  Serial.println("Web server started");
}

// -------- Main Loop --------
void loop() {
  server.handleClient();

  unsigned long currentTime = millis();

  if (currentTime - lastReadTime >= readInterval) {
    lastReadTime = currentTime;

    if (bmeFound) {
      readSensor();

      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.print(" C | Humidity: ");
      Serial.print(humidity);
      Serial.print(" % | Pressure: ");
      Serial.print(pressure);
      Serial.print(" hPa | Altitude: ");
      Serial.print(altitude);
      Serial.println(" m");
    }

    updateOLED();
  }
}
