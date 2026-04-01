#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_PN532.h>

#define DHT22_PIN 12
DHT dht22(DHT22_PIN, DHT22);

int sensorValue;

const int PIN_TO_SENSOR = 13;
int pinStateCurrent = LOW;
int pinStatePrevious = LOW;

const int TILT_PIN = 13;
int lastState = -1;

Adafruit_PN532 nfc(2, 15);

const int PIR_PIN = 14;

// --- CONFIGURATION ---
const char* ssid = "groupe1_sae401";
const char* password = "groupe1sae401";
const char* mqtt_server = "192.168.33.106";

WiFiClient esp;
PubSubClient client(esp);

const char* mqtt_user = "esp_hall";
const char* mqtt_mdp = "esp_hall";

void setup_wifi() {
  delay(10);
  Serial.print("\nConnexion a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connecte !");
  Serial.println("adresse ip: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    const char* willTopic = "hall/status";
    const char* willMessage = "offline";
    bool willRetain = true;
    int willQos = 1;

    if (client.connect("esp8266_hall", mqtt_user, mqtt_mdp, willTopic, willQos, willRetain, willMessage)) {
      Serial.println("Connecté au Broker !");      
      client.publish(willTopic, "online", true); 
    } 
    else {
      Serial.print("Echec, code d'erreur = ");
      Serial.print(client.state());
      Serial.println(" Réessai dans 5 secondes");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  dht22.begin();
  Wire.begin(4, 5);
  pinMode(PIN_TO_SENSOR, INPUT);
  pinMode(TILT_PIN, INPUT_PULLUP);
  pinMode(PIR_PIN, INPUT);

  Serial.println("Systeme pret !");
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

/*-------------------------------------------*/
//capteur d'humidité
  // read humidity
  float humi  = dht22.readHumidity();
  // read temperature as Celsius
  float temp = dht22.readTemperature();

  // check if any reads failed
  if (isnan(humi) || isnan(temp)) {
    Serial.println("Echec de lecture du capteur DHT22");
  } else {
    Serial.print("DHT22# Humidité: ");
    Serial.print(humi);
    Serial.print("%");

    Serial.print("  |  "); 

    Serial.print("Temperature: ");
    Serial.print(temp);
    Serial.println("°C ");
  }

  //humidité et température
  String tempStr = String(temp);
  String humiStr = String(humi);

  client.publish("hall/temp", tempStr.c_str(), true);
  client.publish("hall/humi", humiStr.c_str(), true);

  /*--------------regarder borne vin car besoin de 5V-----------------------------*/
//capteur qualité de l'air
  sensorValue = analogRead(A0);
  Serial.print("Qualité de l'air= ");
  Serial.println(sensorValue);

  //qualité de l'air
  char gaz[10];
  snprintf(gaz, 10, "%d", sensorValue);
  Serial.println(gaz);
  client.publish("hall/fumee", gaz, true);

  delay(2000);
}