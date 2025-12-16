// Include necessary libraries
#include <Arduino.h>  // Core Arduino library for ESP32
#include <WiFi.h>     // Library for WiFi connectivity
#include <PubSubClient.h>  // Library for MQTT client functionality

// ===== WIFI CONFIGURATION =====
// WiFi network credentials
const char* ssid = "IZZI-45F9";  // WiFi network name
const char* password = "C863FC2945F9";  // WiFi password

// ===== MQTT CONFIGURATION =====
// MQTT broker details
const char* mqtt_server = "192.168.0.27";   // IP address of the MQTT broker (laptop or Raspberry Pi)
const int mqtt_port = 1883;  // Standard MQTT port
const char* mqtt_topic = "blink/test";  // MQTT topic to publish to

// ===== OBJECTS =====
// Create WiFi and MQTT client objects
WiFiClient espClient;  // WiFi client for network communication
PubSubClient client(espClient);  // MQTT client using the WiFi client

// ===== ADC PIN =====
// Pin connected to the potentiometer for analog reading
const int potPin = 34;

// Function to connect to WiFi
void setup_wifi() {
  Serial.print("Connecting to WiFi");  // Print connection status
  WiFi.begin(ssid, password);  // Initiate WiFi connection

  // Wait until connected
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);  // Wait 500ms
    Serial.print(".");  // Print dots to indicate progress
  }

  Serial.println("\nWiFi connected");  // Confirm connection
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());  // Print the assigned IP address
}

// Function to reconnect to MQTT broker if connection is lost
void reconnect() {
  // Loop until connected
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");  // Print connection attempt
    // Attempt to connect with client ID "ESP32_POT"
    if (client.connect("ESP32_POT")) {
      Serial.println("connected");  // Confirm successful connection
    } else {
      Serial.print("failed, rc=");  // Print failure reason
      Serial.print(client.state());  // Print MQTT state code
      Serial.println(" retrying...");  // Indicate retry
      delay(2000);  // Wait 2 seconds before retrying
    }
  }
}

// Setup function runs once at startup
void setup() {
  Serial.begin(115200);  // Initialize serial communication at 115200 baud rate

  setup_wifi();  // Call WiFi setup function

  client.setServer(mqtt_server, mqtt_port);  // Set MQTT server and port

  analogReadResolution(12);   // Set ADC resolution to 12 bits (0–4095 range)
}

// Main loop function runs repeatedly
void loop() {
  // Check if MQTT client is connected, reconnect if not
  if (!client.connected()) {
    reconnect();  // Call reconnect function
  }
  client.loop();  // Maintain MQTT connection

  // Read analog value from potentiometer
  int potValue = analogRead(potPin);
  // Map the value from 0-4095 to 0-100 for easier interpretation
  int mappedValue = map(potValue, 0, 4095, 0, 100);

  // Convert the mapped value to a string for MQTT publishing
  char msg[10];
  snprintf(msg, sizeof(msg), "%d", mappedValue);

  // Publish the message to the MQTT topic
  client.publish(mqtt_topic, msg);

  // Print values to serial monitor for debugging
  Serial.print("Pot: ");
  Serial.print(potValue);
  Serial.print(" -> MQTT: ");
  Serial.println(mappedValue);

  delay(500);  // Wait 500ms before next reading
}
