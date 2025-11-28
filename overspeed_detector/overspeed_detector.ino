// #define BLYNK_TEMPLATE_ID "your_template_id"
// #define BLYNK_TEMPLATE_NAME "Overspeed Detector"
// #define BLYNK_AUTH_TOKEN "your_auth_token"

#include <TinyGPS++.h>
#include <HardwareSerial.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// ---- WiFi Credentials ----
// char ssid[] = "your_wifi_name";  
// char pass[] = "your_wifi_password";

// ---- GPS Setup ----
TinyGPSPlus gps;
HardwareSerial SerialGPS(1);  

// ---- Overspeed Limit ----
#define SPEED_LIMIT 0.4   // km/h

// ---- Buzzer & LED Pins ----
#define BUZZER_PIN 22
#define LED_PIN 21

// ---- Fake Speed Simulation ----
bool simulateGPS = false;   
unsigned long gpsStartTime = 0;
unsigned long lastFakeUpdate = 0;
float fakeSpeeds[] = {0.10, 0.20, 0.35, 0.45, 0.60, 0.25};  
int fakeIndex = 0;

// ---- Default location: A.C. Patil College, Kharghar ----
double defaultLat = 19.0413;
double defaultLon = 73.0699;

void setup()
{
  // Debug Serial
  Serial.begin(115200);

  // GPS Serial (TX=13, RX=12)
  SerialGPS.begin(9600, SERIAL_8N1, 12, 13);

  // Pin Modes
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  // Blynk Connection
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  gpsStartTime = millis(); // start GPS timeout
  Serial.println("🚦 Overspeed Detector Started... Waiting for GPS Fix (5 min max)...");
}

void loop()
{
  Blynk.run();

  // Check GPS availability
  while (SerialGPS.available() > 0) {
    if (gps.encode(SerialGPS.read())) {
      if (gps.location.isValid()) {
        simulateGPS = false; // real GPS working
        float speed_kmph = gps.speed.kmph();
        double lat = gps.location.lat();
        double lon = gps.location.lng();
        processSpeed(speed_kmph, lat, lon);
        return;
      }
    }
  }

  // If 5 minutes passed and still no GPS → enable simulation
  if ((millis() - gpsStartTime > 300000) && !gps.location.isValid()) {
    simulateGPS = true;
  }

  // Run fake GPS if enabled
  if (simulateGPS) {
    simulateFakeSpeed();
  }
}

// ----------------- FAKE GPS SIMULATION -----------------
void simulateFakeSpeed() {
  if (millis() - lastFakeUpdate > 30000) {  // every 30 seconds
    float speed_kmph = fakeSpeeds[fakeIndex];
    fakeIndex = (fakeIndex + 1) % (sizeof(fakeSpeeds) / sizeof(fakeSpeeds[0]));

    // Simulated location (Mumbai coords example)
    double lat = defaultLat;
    double lon = defaultLon;

    Serial.print("📡 Simulated Speed: ");
    Serial.print(speed_kmph);
    Serial.print(" km/h | Location: ");
    Serial.print(lat, 6);
    Serial.print(", ");
    Serial.println(lon, 6);

    processSpeed(speed_kmph, lat, lon);
    lastFakeUpdate = millis();
  }
}

// ----------------- COMMON SPEED HANDLER -----------------
void processSpeed(float speed_kmph, double lat, double lon) {
  // Send speed to Blynk
  Blynk.virtualWrite(V0, speed_kmph);

  // Create Google Maps link
  String mapsLink = "https://maps.google.com/?q=" + String(lat, 6) + "," + String(lon, 6);
  Blynk.virtualWrite(V2, mapsLink);  

  if (speed_kmph > SPEED_LIMIT) {
    Serial.println("⚠️ ALERT: Overspeed!");
    Blynk.virtualWrite(V1, 1); 
    String msg = "Overspeed! Location: " + mapsLink;
    Blynk.logEvent("overspeed_alert", msg);

    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
  } else {
    Blynk.virtualWrite(V1, 0);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  }
}