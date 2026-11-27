#include <Arduino.h>
#include <ConectividadeESP32.h>

// --- Portal ---
#define NOME_PORTAL "Portal_Pinatti"       // Nome da rede para configurar o WiFi
#define SENHA_PORTAL nullptr               // Ponteiro vazio -> Sem senha
const uint8_t QNT_FALHAS_ABRIR_PORTAL = 3; // QUantidade de tentativas de conexão para abrir o portal automaticamente
const uint32_t TEMPO_PORTAL_SEG = 120;     // Portal aberto pelo botão fecha após 2 minutos

// --- Broket MQTT ---
#define BROKER "test.mosquitto.org"
#define PORTA_BROKER 1883
#define CLIENT_ID "esp32-brunoP-9328468"

// --- HardWare ---

void setup() 
{
  
}

void loop() 
{
  
}