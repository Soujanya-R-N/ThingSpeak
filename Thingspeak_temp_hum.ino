#include <WiFi.h>
#include <WiFiClient.h>
#include <ThingSpeak.h>
#include <DHT.h>

// WiFi Credentials
const char* ssid = "S";
const char* password = "SMILE1234";

// DHT11 Sensor
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ThingSpeak Credentials
WiFiClient client;
unsigned long myChannelNumber = 3195118;
const char * myWriteAPIKey = "1WDLTFQ4BK3Z7QQ6";

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  // Wi-Fi Connection
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Initialize ThingSpeak & DHT
  ThingSpeak.begin(client);
  dht.begin();
}

void loop() {
  // Read sensor values
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // Check for invalid reading
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read DHT11 sensor!");
    delay(2000);
    return;
  }

  // Display on Serial Monitor
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print("°C | Humidity: ");
  Serial.print(humidity);
  Serial.println("%");

  // Set fields and upload together
  ThingSpeak.setField(1, temperature);
  ThingSpeak.setField(2, humidity);

  int status = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);

  if (status == 200) {
    Serial.println("📌 Data uploaded to ThingSpeak successfully.");
  } else {
    Serial.print("⚠️ Upload failed. HTTP error: ");
    Serial.println(status);
  }

  delay(15000); // ThingSpeak minimum delay = 15 seconds
}
