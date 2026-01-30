#include <WiFi.h>
#include <WiFiClient.h>
#include <ThingSpeak.h>
#include <DHT.h>

// WiFi credentials
const char* ssid = "S";   
const char* password = "SMILE1234";

// DHT11 setup
#define DHTPIN 4       // GPIO4 for DHT11 data
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ThingSpeak setup
WiFiClient client;
unsigned long myChannelNumber = 3195118; 
const char * myWriteAPIKey = "1WDLTFQ4BK3Z7QQ6";

void setup() {
  Serial.begin(115200);
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");

  ThingSpeak.begin(client);
  dht.begin();
}

void loop() {
  // DHT11 readings
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read data from DHT11 sensor");
    delay(2000);
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C, Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  // Send data to ThingSpeak
  ThingSpeak.writeField(myChannelNumber, 1, temperature, myWriteAPIKey);
  ThingSpeak.writeField(myChannelNumber, 2, humidity, myWriteAPIKey);

  delay(15000); // Wait 15 seconds before next reading
}
