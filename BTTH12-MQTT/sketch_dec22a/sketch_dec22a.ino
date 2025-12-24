#include <ESP8266WiFi.h>
#include <PubSubClient.h>

/* ================== WIFI ================== */
const char* ssid = "FPT Telecom-6E56";
const char* password = "21091203";

/* ================== MQTT ================== */
const char* mqtt_server = "192.168.1.202";
const int   mqtt_port   = 1883;
const char* mqtt_user   = "mqtt-user";
const char* mqtt_pass   = "1234";

/* ================== INFO ================== */
const char* student_id  = "10123321";

/* ================== MQTT TOPIC ================== */
const char* topic_cmd   = "iot/lab2/10123321/cmd";
const char* topic_state = "iot/lab2/10123321/state";

/* ================== HARDWARE ================== */
#define LED_PIN 2            // LED onboard ESP8266 (ACTIVE LOW)
bool ledState = false;       // false = OFF, true = ON

WiFiClient espClient;
PubSubClient client(espClient);

/* ================== WIFI CONNECT ================== */
void setup_wifi() {
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

/* ================== MQTT CALLBACK ================== */
void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("MQTT [");
  Serial.print(topic);
  Serial.print("] -> ");
  Serial.println(message);

  if (message == "ON") {
    ledState = true;
    digitalWrite(LED_PIN, LOW);   // ESP8266 ACTIVE LOW
  }
  else if (message == "OFF") {
    ledState = false;
    digitalWrite(LED_PIN, HIGH);
  }

  // Gửi trạng thái về Home Assistant (RETAINED)
  client.publish(topic_state, ledState ? "ON" : "OFF", true);
}

/* ================== MQTT RECONNECT ================== */
void reconnect() {
  while (!client.connected()) {
    String clientId = "ESP8266-Lab2-";
    clientId += student_id;

    Serial.print("Connecting MQTT... ");
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("CONNECTED");

      client.subscribe(topic_cmd);
      Serial.print("Subscribed: ");
      Serial.println(topic_cmd);

      // Gửi trạng thái hiện tại NGAY KHI KẾT NỐI
      client.publish(topic_state, ledState ? "ON" : "OFF", true);
    } 
    else {
      Serial.print("FAILED, rc=");
      Serial.print(client.state());
      Serial.println(" -> retry in 2s");
      delay(2000);
    }
  }
}

/* ================== SETUP ================== */
void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);   // OFF mặc định

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  client.setKeepAlive(60);
}

/* ================== LOOP ================== */
void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}
