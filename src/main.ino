/* ESP32 WiFi Connection example */
#include "WiFi.h"

#define LED_PIN 2 // Pino do LED embutido no ESP32

const char* ssid = "Rede";       // Nome da rede Wi-Fi
const char* password = "123456789"; // Senha da rede Wi-Fi

bool isConnected = false; // Estado da conexão

void setup() {
    Serial.begin(115200);
    Serial.println("Initializing WiFi...");
    
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW); // LED começa apagado

    // Conecta ao Wi-Fi
    WiFi.begin(ssid, password);
    Serial.print("Connecting to WiFi");

    while (WiFi.status() != WL_CONNECTED) {
        // Pisca o LED enquanto conecta
        digitalWrite(LED_PIN, HIGH);
        delay(300);
        digitalWrite(LED_PIN, LOW);
        delay(300);
        Serial.print(".");
    }

    Serial.println("\nConnected to WiFi!");
    
    // LED acende fixo quando conectar
    digitalWrite(LED_PIN, HIGH);
    isConnected = true;
}

void loop() {
    // Monitora conexão Wi-Fi
    if (WiFi.status() == WL_CONNECTED && !isConnected) {
        digitalWrite(LED_PIN, HIGH); // Acende LED
        Serial.println("WiFi reconnected!");
        isConnected = true;
    } else if (WiFi.status() != WL_CONNECTED && isConnected) {
        digitalWrite(LED_PIN, LOW); // Apaga LED
        Serial.println("WiFi disconnected!");
        isConnected = false;
    }
}