#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <coap-simple.h>
#include <DHT.h>

/* ===== DHT ===== */
#define DHTPIN D4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

/* ===== LED & BUTTON ===== */
#define LED_PIN D5
#define BTN_PIN D1

bool ledState = false;
bool lastBtnState;

/* ===== WiFi ===== */
const char* ssid = "FPT Telecom-6E56";
const char* password = "21091203";

/* ===== CoAP Server ===== */
IPAddress serverIP(192,168, 1, 209);
int serverPort = 5683;

/* ===== CoAP ===== */
WiFiUDP udp;
Coap coap(udp);

void setup() {
  Serial.begin(9600);
  Serial.println("ESP8266 + DHT22 + LED + Button + CoAP");

  /* GPIO */
  pinMode(LED_PIN, OUTPUT);
  pinMode(BTN_PIN, INPUT_PULLUP);
  digitalWrite(LED_PIN, LOW);

  // ✅ ĐỌC TRẠNG THÁI NÚT BAN ĐẦU
  lastBtnState = digitalRead(BTN_PIN);

  /* WiFi */
  WiFi.begin(ssid, password);
  Serial.print("Dang ket noi WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi da ket noi");
  Serial.print("IP ESP: ");
  Serial.println(WiFi.localIP());

  /* DHT */
  dht.begin();

  /* CoAP */
  coap.start();
}

unsigned long lastSend = 0;

void loop() {
  /* ===== BUTTON ===== */
  bool btnState = digitalRead(BTN_PIN);

  if (btnState == LOW && lastBtnState == HIGH) {
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);

    Serial.print("💡 LED: ");
    Serial.println(ledState ? "ON" : "OFF");

    delay(200); // debounce
  }
  lastBtnState = btnState;

  /* ===== SEND COAP EVERY 5s ===== */
  if (millis() - lastSend > 5000) {
    lastSend = millis();

    float hum = dht.readHumidity();
    float temp = dht.readTemperature();

    if (isnan(temp) || isnan(hum)) {
      Serial.println("❌ Loi doc DHT");
      return;
    }

    String payload = "{";
    payload += "\"temp\":";
    payload += String(temp, 1);
    payload += ",\"hum\":";
    payload += String(hum, 1);
    payload += ",\"led\":";
    payload += ledState ? "1" : "0";
    payload += "}";

    Serial.println("📤 Gui CoAP: " + payload);

    uint8_t token[] = { 0x01 };

    coap.send(
      serverIP,
      serverPort,
      "sensor/env",
      COAP_CON,
      COAP_POST,
      token,
      1,
      (uint8_t*)payload.c_str(),
      payload.length()
    );
  }
}

