#include <Arduino.h>
#include <ConectividadeESP32.h>

void iniciarConexao ();
void aoSalvarPortal(const String & ssid);
void aoConectarWiFi();
void aoDesconectarWiFi();
void verificarBotao();

// --- Portal ---
#define NOME_PORTAL "Portal_Pinatti"       // Nome da rede para configurar o WiFi
#define SENHA_PORTAL nullptr               // Ponteiro vazio -> Sem senha
const uint8_t QNT_FALHAS_ABRIR_PORTAL = 3; // QUantidade de tentativas de conexão para abrir o portal automaticamente
const uint32_t TEMPO_PORTAL_SEG = 120;     // Portal aberto pelo botão fecha após 2 minutos

// --- Broket MQTT ---
#define BROKER "test.mosquitto.org"
#define PORTA_BROKER 1883
#define CLIENT_ID "esp32-brunoP-93284685"

// --- HardWare ---
const int PINO_BOOT = 0;
const uint32_t TEMPO_BOTAO_ABRIR_PORTAL_MS = 3000; // Quando o botão for apertado por 3s abre o portal

void setup() 
{
  pinMode(PINO_BOOT, INPUT_PULLUP);
  Serial.begin(115200);
  iniciarConexao();
}

void loop() 
{
  conectividade.update();
  verificarBotao();
}

void iniciarConexao ()
{
  // Diz para a biblioteca quando abrir o portal sozinha e com que nome e senha
  // conectividade.definirPotalAutomatico (ativo, nome, senha, falhas)
  // ativo -> Liga ou desliga a abertura automática por falhas (Obrigatório)
  // nome -> Nome da rede do portal
  // senha -> Senha do portal. Use nullptr para rede aberta
  // falhas -> Quantas tentativas seguidas sem sucesso
  conectividade.definirPortalAutomatico(true, NOME_PORTAL, SENHA_PORTAL, QNT_FALHAS_ABRIR_PORTAL);              

  // Registra a função que a biblioteca chama quando alguem clica em "Salvar e conectar"
  // na página do portal
  conectividade.registrarCallbackPortalSalvo(aoSalvarPortal);

  // Registra a função chamada toda vez que o WiFi conecta
  conectividade.registrarCallbackWiFiConectado(aoConectarWiFi);
  
  // Registra a função chamada quando a conexão que existia cai
  conectividade.registrarCallbackWiFiDesconectado(aoDesconectarWiFi);

  // Função que dá a partida na conexão. Ela só liga o WiFi. E precisa do parametro qual rede usar
  conectividade.beginSomenteWiFi(WIFI_SALVO);
}

void aoSalvarPortal(const String & ssid)
{
  Serial.printf("Rede selecionada: %s\n\r", ssid.c_str());
}

void aoConectarWiFi()
{
  Serial.printf("Conectado a %s - IP %s\n\r", conectividade.ssidAtual().c_str(), WiFi.localIP().toString().c_str());
}

void aoDesconectarWiFi()
{
  Serial.printf("WiFi desconectado - tentando reconectar.\n\r");
}

void verificarBotao()
{
    static uint32_t tempoInicioAperto_ms = 0;
    bool estadoBotaoBoot = digitalRead(PINO_BOOT);

    //* Guarda 1: botão solto zera a contagem e sai
    if(estadoBotaoBoot == HIGH)
    {
      tempoInicioAperto_ms = 0;
      return;
    }

    if (tempoInicioAperto_ms == 0)
    {
      tempoInicioAperto_ms = millis();
    }

    //* Guarda 2: ainda não deu o tempo necessário para executar a ação
    uint32_t duracaoAperto = millis() - tempoInicioAperto_ms;
    if (duracaoAperto < TEMPO_BOTAO_ABRIR_PORTAL_MS)
      return;

    //* Guarda 3: portal já está aberto
    if (conectividade.portalAtivo())
      return;

    conectividade.iniciarPortalConfiguracao(NOME_PORTAL, SENHA_PORTAL, TEMPO_PORTAL_SEG);
}