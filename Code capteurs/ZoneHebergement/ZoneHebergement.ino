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

const char* mqtt_user = "esp_coeur";
const char* mqtt_mdp = "esp_coeur";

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
    const char* willTopic = "coeur/status";
    const char* willMessage = "offline";
    bool willRetain = true;
    int willQos = 1;

    if (client.connect("esp8266_coeur", mqtt_user, mqtt_mdp, willTopic, willQos, willRetain, willMessage)) {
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
  nfc.begin();
  uint32_t versiondata = nfc.getFirmwareVersion();
  if (!versiondata) {
    Serial.println("PN532 non trouvé !");
  } else {
    Serial.println("NFC Elechouse Prêt !");
    nfc.SAMConfig(); 
  }

  Serial.println("Systeme pret !");
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

/*-------------------------------------------*/
//capteur d'humidité
  float humi  = dht22.readHumidity();
  float temp = dht22.readTemperature();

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

  //humidité
  String tempStr = String(temp);
  String humiStr = String(humi);

  client.publish("coeur/temp", tempStr.c_str(), true);
  client.publish("coeur/humi", humiStr.c_str(), true);

  /*--------------regarder borne vin car besoin de 5V-----------------------------*/
//capteur qualité de l'air
  sensorValue = analogRead(A0);
  Serial.print("Qualité de l'air= ");
  Serial.println(sensorValue);

  //qualité de l'air
  char gaz[10];
  snprintf(gaz, 10, "%d", sensorValue);
  Serial.println(gaz);
  client.publish("coeur/fumee", gaz, true);

  /*--------------regarder borne vin car besoin de 5V-----------------------------*/
//capteur de mouvement
  int val = digitalRead(PIR_PIN);
  if (val == HIGH) {
    Serial.println(">>> MOUVEMENT DÉTECTÉ !");
    client.publish("coeur/mouv", "MOUVEMENT DÉTECTÉ !");
    
  } else {
    Serial.println("RAS");
    client.publish("coeur/mouv", "RAS", true);
  }

  /*-------------------------------------------*/
//capteur de vibrassion
  int currentState = digitalRead(TILT_PIN);
  if (currentState != lastState) {
    if (currentState == LOW) {
      Serial.println("Statut : Capteur activé (Inclinaison/Humide)");
      client.publish("coeur/vibr", "1", true);
    } else {
      Serial.println("Statut : Capteur au repos (Vertical/Sec)");
      client.publish("coeur/vibr", "0", true);
    }
    lastState = currentState;
  }

  /*-------------------------------------------*/
//capteur RFID
  uint8_t success;
  uint8_t uid[] = { 0, 0, 0, 0, 0, 0, 0 };
  uint8_t uidLength;

  success = nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 50);

  if (success) {
    Serial.print("NFC trouvé ! UID: ");
    
    // 1. Conversion de l'UID en String hexadécimale
    String uidString = "";
    for (uint8_t i=0; i < uidLength; i++) {
      if (uid[i] < 0x10) uidString += "0";
      uidString += String(uid[i], HEX);
      Serial.print(uid[i], HEX);
      Serial.print(" ");
    }
    Serial.println("");    
    uidString.toUpperCase();
    client.publish("coeur/RFID", uidString.c_str(), true);
  }
  delay(2000);
}