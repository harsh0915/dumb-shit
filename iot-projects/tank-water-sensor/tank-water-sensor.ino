#include <ESP8266WiFi.h>
#include <WiFiSetup.h>
#include <PubSubClient.h>
#include <EspMQTTClient.h> 

int trig_pin = 13;  //D7
int echo_pin = 5;   //D1
int duration;
float distance;
int total_distance = 11;
float water_level_percentage;

WiFiSetup wm;

unsigned long lastMeasurementTime = 0;
const unsigned long measurementInterval = 1000;

EspMQTTClient* client = nullptr;

void setup() {
  Serial.begin(9600);
  Serial.println("Check 1");

  // Try connecting to saved network (15-second timeout)
  if (wm.autoConnect(15)) {
    Serial.println("Wi-Fi connected!");
    Serial.println(WiFi.localIP());

    client = new EspMQTTClient(
      "harsh-raspberry-pi-0wh.local",  // broker
      1883,                             // mqtt port, default to 1883
      "ESP8266-WS"                    // unique client name
    );

  } else {
    Serial.println("Starting Config Portal...");
    wm.startConfigPortal("esp8266", "harshmehra");
  }

  //Define inputs and outputs
  pinMode(trig_pin, OUTPUT);
  pinMode(echo_pin, INPUT);
}

void onConnectionEstablished() {
  Serial.println("Connection established!");
}

void loop() {

  // Keep captive portal and DNS alive
  wm.process();

  if (WiFi.status() == WL_CONNECTED) {
    
    client->loop();

    if (!client->isConnected()) {
      return;
    }

    unsigned long now = millis();

    if (now - lastMeasurementTime >= measurementInterval) {
      lastMeasurementTime = now;
      // the sensor is triggered by a HIGH pulse of 10 or more microseconds.
      // give a short LOW pulse beforehand to ensure a clean HIGH pulse:
      digitalWrite(trig_pin, LOW);
      delayMicroseconds(2);
      digitalWrite(trig_pin, HIGH);
      delayMicroseconds(10);
      digitalWrite(trig_pin, LOW);

      duration = pulseIn(echo_pin, HIGH, 26000);  // read in times pulse

      if (duration == 0) {
        return;
      }

      distance = duration / 58;  //convert to cm
      // Wait 50ms before next ranging
      delay(50);

      water_level_percentage = ((float)(total_distance - distance) / (float)total_distance) * 100;
      //Serial.println(distance);
      String message = String(distance);

      client->publish("sensors/water-sensor", message);
    }
  }

  delay(10);
}