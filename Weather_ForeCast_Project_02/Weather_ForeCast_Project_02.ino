#include <DHT11.h>
#include <WiFi.h>

// Define Pins
#define MQ135_PIN 25       // MQ135 Sensor Pin 
#define DPIN 13            // Pin Connected to DHT11
#define RAIN_SENSOR_PIN 34 // Rain Sensor Pin
#define ANALOG_PIN 35      // Sound Sensor Pin 
#define LDRPIN 32          // LDR Sensor Pin
#define DHT11_TYPE DHT11     // Initialize DHT11 Sensor


// Wi-Fi Credentials
const char* ssid = "HONOR"; //Your SSID
const char* password = "80363358"; //Your Password



// Create an AsyncWebServer Port
WiFiServer server(80);

// Define Global Sensor Variables
float temperature; //DHT!! Sensor Value
float humidity;    //DHT!! Sensor Value
int analogValue;   // MQ135 Analog Value
int rainValue;     // Rain Sensor Value
int soundLevel;    // Sound Level Value
int ldrValue;      // Light Level Value (LDR)

void setup() {
  Serial.begin(115200);

  // Initialize Sensors


  // Connect to Wi-Fi
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  // Once Connected, Print the IP Address
  Serial.println("");
  Serial.println("Wi-Fi connected.");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Start Server
  server.begin();
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    String requestText = "";
    
    // Read the Request From the Client
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        requestText += c;
        if (c == '\n') {
          if (requestText.startsWith("GET /")) {
            String response = generateResponse();
            client.println("HTTP/1.1 200 OK");
            client.println("Content-Type: application/json");
            client.println();
            client.println(response);
            break;  
          }
        }
      }
    }
    client.stop();  // Close the Client Connection
  }
  delay(2000);
}

String generateResponse() {

  readValues();  // Read Values From Sensors

  // Create JSON Response With Sensor Data
  String jsonResponse = "{";
  jsonResponse += "\"temperature\": " + String(temperature) + ", ";
  jsonResponse += "\"humidity\": " + String(humidity) + ", ";
  jsonResponse += "\"smokeLevel\": " + String(analogValue) + ", ";
  jsonResponse += "\"rainLevel\": " + String(rainValue) + ", ";
  jsonResponse += "\"soundLevel\": " + String(soundLevel) + ", ";
  jsonResponse += "\"lightLevel\": " + String(ldrValue);
  jsonResponse += "}";

  return jsonResponse;

}

void readValues() {

  // Read Temperature And Humidity From DHT Sensor
  temperature = analogRead(DPIN);
  humidity = analogRead(DPIN);
  Serial.println("Temperature  : " + String(temperature));
  Serial.println("Humidity     : " + String(humidity));

  // Read Smoke Sensor (MQ135)
  analogValue = analogRead(MQ135_PIN);
  Serial.println("Air Level    : " + (analogValue));

  // Read Rain Sensor Value
  rainValue = analogRead(RAIN_SENSOR_PIN);
  Serial.println("Rain Level   : " + (rainValue));

  // Read Sound Sensor Value
  soundLevel = analogRead(ANALOG_PIN);
  Serial.println("Sound Level  : " + (soundLevel));

  // Read Light Level (LDR)
  ldrValue = analogRead(LDRPIN);
  Serial.println("Light Level  : " + (ldrValue));

}
