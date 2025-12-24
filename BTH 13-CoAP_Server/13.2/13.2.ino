#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <coap-simple.h>

WiFiUDP udp;
Coap coap(udp);

void callback(CoapPacket &packet, IPAddress ip, int port) {
Serial.print("Response: ");
Serial.println((char*)packet.payload);
}

void setup() {
Serial.begin(115200);
WiFi.begin("SSID", "PASSWORD");
while (WiFi.status() != WL_CONNECTED) delay(500);

coap.response(callback);
coap.start();}

void loop() {
coap.get(
IPAddress(192,168,1,209), // IP Node.js server
5683,
"sensor/temp"
);
delay(2000);
}