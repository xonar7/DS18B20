#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <OneWire.h>
#include <DallasTemperature.h> 

#define ID_MQTT    "ESP32_0"  //identificador mqtt para la sesion
#define TOPICO_PUB "test/temp"  //tópico para temperatura que se publica en el Broker
#define TOPICO_SUB "test/led"           //tópico para controlar el LED

const char* SSID        = "Flia_Agreda";
const char* PASSWORD    = "777XonarGen";
const char* BROKER_MQTT = "broker.emqx.io";
const int BROKER_PORT   = 1883;

unsigned long intervalo = 1000;   // 1 segundo
unsigned long valorActual;

#define ONE_WIRE_BUS 21
#define LED_PIN 18

OneWire oneWire(ONE_WIRE_BUS); 
DallasTemperature sensors(&oneWire); 

WiFiClient espClient;
PubSubClient client(espClient);

//Prototipos
void initSerial();
void initWiFi();
void initMQTT();
void reconectWiFi(); 
void VerificaConexWiFiyMQTT(void);
void mqttCallback(char* topic, byte* payload, unsigned int length);

void initSerial() {
  Serial.begin(115200);
}

void initWiFi() {
  delay(100);
  Serial.println("------Conexion WiFi------");
  Serial.print("Conectandose a la red: ");
  Serial.println(SSID);
  Serial.println("Aguarde");
  reconectWiFi();
}

void initMQTT() {
  client.setServer(BROKER_MQTT, BROKER_PORT);   //IP y puerto del Broker
  client.setCallback(mqttCallback);             //función callback para mensajes recibidos
}

// Función callback que se ejecuta cuando llega un mensaje
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String mensaje = "";
  
  // Convertir el payload a String
  for (int i = 0; i < length; i++) {
    mensaje += (char)payload[i];
  }
  
  Serial.print("Mensaje recibido en topico [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(mensaje);
  
  // Controlar el LED según el mensaje
  if (mensaje == "on" || mensaje == "ON") {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LED encendido");
  } 
  else if (mensaje == "off" || mensaje == "OFF") {
    digitalWrite(LED_PIN, LOW);
    Serial.println("LED apagado");
  }
}

void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("* Intentando conectar al Broker MQTT: ");
    Serial.println(BROKER_MQTT);
    if (client.connect(ID_MQTT)) {
        Serial.println("Conectado con éxito al Broker MQTT!");
        
        // Suscribirse al tópico después de conectar
        client.subscribe(TOPICO_SUB);
        Serial.print("Suscrito al topico: ");
        Serial.println(TOPICO_SUB);
    } 
    else {
        Serial.println("Falla al reconectar al Broker.");
        Serial.println("Habra nueva tentativa de conexion en 2s");
        delay(2000);
    }
  }
}
  
void reconectWiFi() {
  if (WiFi.status() == WL_CONNECTED)
    return;
  WiFi.begin(SSID, PASSWORD); //se conecta a la red WiFi
  while (WiFi.status() != WL_CONNECTED) {
    delay(100);
    Serial.print(".");
  }
   
  Serial.println();
  Serial.print("Conectado con éxito a la red WiFi ");
  Serial.print(SSID);
  Serial.println("IP obtenido: ");
  Serial.println(WiFi.localIP());
}

void VerificaConexWiFiyMQTT(void) {
  if (!client.connected()) 
    reconnectMQTT();  //si se pierde la conexión con el Broker, se reinicia
  reconectWiFi();     //si se pierde la conexión con la red WiFi, se reinicia
}

void EnviaTempMQTT(void) {
  if(millis() - valorActual >= intervalo) {
    valorActual = millis();
    sensors.requestTemperatures();
    float celsius = sensors.getTempCByIndex(0);
    Serial.print("Temperatura: ");
    Serial.print(celsius, 1);
    Serial.println(" °C");
    
    char tempstring[8];
    dtostrf(celsius, 4, 1, tempstring);
    client.publish(TOPICO_PUB, tempstring);
  }
}

void setup() {
  initSerial();
  
  // Configurar el pin del LED como salida
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);  // LED apagado al inicio
  
  initWiFi();
  initMQTT();
  sensors.begin();
  
  Serial.println("Sistema iniciado correctamente");
}

void loop() {
  VerificaConexWiFiyMQTT();
  EnviaTempMQTT();
  client.loop();  // IMPORTANTE: mantiene la conexión MQTT activa y procesa mensajes entrantes
}






/*
#include <WiFi.h>

const char* SSID     = "Flia_Agreda";
const char* PASSWORD = "777XonarGen";

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n========================================");
  Serial.println("   PRUEBA DE CONEXION WiFi - ESP32");
  Serial.println("========================================\n");
  
  Serial.print("Conectando a: ");
  Serial.println(SSID);
  Serial.println("Aguarde...");
  
  WiFi.begin(SSID, PASSWORD);
  
  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED && intentos < 20) {
    delay(500);
    Serial.print(".");
    intentos++;
  }
  
  Serial.println("\n");
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("✓ CONEXION EXITOSA!");
    Serial.println("========================================");
    Serial.print("SSID: ");
    Serial.println(WiFi.SSID());
    Serial.print("IP asignada: ");
    Serial.println(WiFi.localIP());
    Serial.print("Intensidad señal (RSSI): ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
    Serial.print("MAC Address: ");
    Serial.println(WiFi.macAddress());
    Serial.println("========================================");
  } else {
    Serial.println("✗ ERROR: No se pudo conectar");
    Serial.println("Verifique SSID y contraseña");
  }
}

void loop() {
  // Monitoreo continuo de la conexión
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Conectado | IP: ");
    Serial.print(WiFi.localIP());
    Serial.print(" | RSSI: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
  } else {
    Serial.println("⚠ Conexión perdida. Intentando reconectar...");
    WiFi.begin(SSID, PASSWORD);
  }
  
  delay(5000); // Verifica cada 5 segundos
}
*/