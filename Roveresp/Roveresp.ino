#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <SoftwareSerial.h>

#define TOKEN "3wpc6288kxa2t1bp3040"

const char* ssid = "AirtelSystem";
const char* password = "90499049";
const char* mqtt_server = "thingsboard.cloud";

SoftwareSerial linkSerial(-1, D7);   // TX only on D7

WiFiClient espClient;
PubSubClient client(espClient);

void callback(char* topic, byte* payload, unsigned int length) {
  String msg = "";

  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }

  Serial.print("Topic: ");
  Serial.println(topic);
  Serial.print("Payload: ");
  Serial.println(msg);

  if (msg.indexOf("\"command\":\"F\"") != -1) {
    linkSerial.write('F');
    Serial.println("FORWARD sent");
  }
  else if (msg.indexOf("\"command\":\"B\"") != -1) {
    linkSerial.write('B');
    Serial.println("BACKWARD sent");
  }
  else if (msg.indexOf("\"command\":\"L\"") != -1) {
    linkSerial.write('L');
    Serial.println("LEFT sent");
  }
  else if (msg.indexOf("\"command\":\"R\"") != -1) {
    linkSerial.write('R');
    Serial.println("RIGHT sent");
  }
  else if (msg.indexOf("\"command\":\"S\"") != -1) {
    linkSerial.write('S');
    Serial.println("STOP sent");
  }

  int speedPos = msg.indexOf("\"speed\":");
  if (speedPos != -1) {
    int start = speedPos + 8;
    String num = "";

    while (start < msg.length() && isDigit(msg[start])) {
      num += msg[start];
      start++;
    }

    if (num.length() > 0) {
      int speed = num.toInt();
      linkSerial.print("V");
      linkSerial.println(speed);

      Serial.print("SPEED sent: ");
      Serial.println(speed);
    }
  }

  Serial.println("------------------------");
}

void reconnect() {
  while (!client.connected()) {
    Serial.println("Connecting to ThingsBoard...");

    if (client.connect("rover", TOKEN, NULL)) {
      Serial.println("Connected!");
      client.subscribe("v1/devices/me/rpc/request/+");
      Serial.println("Subscribed to RPC");
      Serial.println("------------------------");
    } else {
      Serial.print("Failed, rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(9600);
  linkSerial.begin(9600);

  Serial.println();
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  Serial.println("------------------------");

  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}