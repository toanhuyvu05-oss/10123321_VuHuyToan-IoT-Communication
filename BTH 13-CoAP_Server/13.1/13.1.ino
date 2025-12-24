#if defined(ESP8266)
#include <ESP8266WiFi.h>
#else
#include <WiFi.h>
#endif

#include <WiFiUdp.h>
#include <coap-simple.h>

const char* WIFI_SSID = "FPT Telecom-6E56";
const char* WIFI_PASS = "21091203";

IPAddress coap_server_ip(192, 168, 1, 209);
const int coap_port = 5683;
const char* coap_resource = "sensor/temp";
const unsigned long SEND_INTERVAL = 5000;

WiFiUDP udp;
Coap coap(udp);
unsigned long lastSend = 0;

void setup_wifi() {
  Serial.print("Connecting WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nWiFi connection failed!");
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("\n\n=== CoAP Client Starting ===");
  setup_wifi();
  coap.start();
  Serial.println("CoAP client started");
  Serial.print("Target server: ");
  Serial.print(coap_server_ip);
  Serial.print(":");
  Serial.println(coap_port);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected! Reconnecting...");
    setup_wifi();
    delay(1000);
    return;
  }
  
  coap.loop();
  
  if (millis() - lastSend >= SEND_INTERVAL) {
    lastSend = millis();
    
    float temp = random(200, 350) / 10.0;
    String payload = "temp=" + String(temp);
    
    Serial.print("Sending to ");
    Serial.print(coap_server_ip);
    Serial.print(":");
    Serial.print(coap_port);
    Serial.print("/");
    Serial.print(coap_resource);
    Serial.print(" | ");
    Serial.println(payload);
    
    uint8_t* payloadData = (uint8_t*)payload.c_str();
    size_t payloadLen = payload.length();
    
    int result = coap.send(
      coap_server_ip,
      coap_port,
      coap_resource,
      COAP_CON,        // Confirmable message - Yêu cầu ACK từ server
      COAP_POST,       // Method: POST
      NULL,            // Token
      0,               // Token length
      payloadData,     // Payload
      payloadLen       // Độ dài payload
    );
    
    if (result == 0) {
      Serial.println("✓ Sent (waiting ACK)");
    } else {
      Serial.print("✗ FAIL: ");
      Serial.println(result);
    }
  }
}