
#include <ESP8266WiFi.h>
#include <KiwisIoT.h>
#include <DHT.h>

// WiFi Credentials
const char* ssid = "wifi name";
const char* pass = "wifi password";

// KiwisIoT Topic ID
const char* topic = "dash_ID";

// KiwisIoT Initialization
KiwisIoT kiwisiot(ssid, pass, topic);

// DHT11 Configuration
#define DHT_PIN D4
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);

// Sensor Pins
#define MQ135_PIN A0
#define LDR_PIN D6
#define VIBRATION_PIN D5

// Output Pins
#define RED_LED D1
#define GREEN_LED D2
#define BUZZER D7

// Sensor Logic Configuration
// Change these if your modules work in reverse
#define LIGHT_ACTIVE LOW
#define VIBRATION_ACTIVE LOW

// Anomaly Thresholds (adjust after testing)
float MAX_TEMPERATURE = 35.0;
float MAX_HUMIDITY = 80.0;
int MQ135_THRESHOLD = 500;

// Timing
unsigned long previousMillis = 0;
const unsigned long interval = 3000;

void setup() {

  Serial.begin(115200);

  dht.begin();

  pinMode(LDR_PIN, INPUT);
  pinMode(VIBRATION_PIN, INPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);

  Serial.println();
  Serial.println("AI-Based Environmental Anomaly Detection");
  Serial.println("Starting System...");

  kiwisiot.begin();
}

void loop() {

  kiwisiot.run();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    // Read DHT11
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    // Read MQ135
    int airQuality = analogRead(MQ135_PIN);

    // Read LDR
    int lightRaw = digitalRead(LDR_PIN);
    int lightStatus = (lightRaw == LIGHT_ACTIVE) ? 1 : 0;

    // Read Vibration Sensor
    int vibrationRaw = digitalRead(VIBRATION_PIN);
    int vibrationStatus =
      (vibrationRaw == VIBRATION_ACTIVE) ? 1 : 0;

    // Check DHT11
    bool dhtValid = !isnan(temperature) && !isnan(humidity);

    // Anomaly Detection
    bool anomaly = false;

    if (dhtValid) {
      if (temperature > MAX_TEMPERATURE ||
          humidity > MAX_HUMIDITY) {
        anomaly = true;
      }
    }

    if (airQuality > MQ135_THRESHOLD) {
      anomaly = true;
    }

    if (vibrationStatus == 1) {
      anomaly = true;
    }

    // LED and Buzzer Control
    if (anomaly) {

      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);
      digitalWrite(BUZZER, HIGH);

    } else {

      digitalWrite(RED_LED, LOW);
      digitalWrite(GREEN_LED, HIGH);
      digitalWrite(BUZZER, LOW);
    }

    // Serial Monitor Output
    Serial.println("\n----------------------------");

    if (dhtValid) {
      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.println(" C");

      Serial.print("Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");
    } else {
      Serial.println("DHT11 reading failed");
    }

    Serial.print("Air Quality Raw Value: ");
    Serial.println(airQuality);

    Serial.print("Light Status: ");
    Serial.println(lightStatus == 1 ? "Bright" : "Dark");

    Serial.print("Vibration Status: ");
    Serial.println(vibrationStatus == 1 ? "Detected" : "Normal");

    Serial.print("Anomaly Status: ");
    Serial.println(anomaly ? "WARNING" : "NORMAL");

    // Send data to KiwisIoT
    if (dhtValid) {
      kiwisiot.send("0", temperature);
      kiwisiot.send("1", humidity);
    }

    kiwisiot.send("2", airQuality);
    kiwisiot.send("3", lightStatus);
    kiwisiot.send("4", vibrationStatus);
    kiwisiot.send("5", anomaly ? 1 : 0);

    Serial.println("----------------------------");
  }
}
