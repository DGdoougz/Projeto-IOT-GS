// =================================================================
// PROJETO GLOBAL SOLUTIONS 2025: TTG-IoT (TREINAMENTO GAMIFICADO)
// Microcontrolador: ESP32 DevKit V1
// Tema: Educação e Requalificação Profissional
// =================================================================

// ----------------- 1. INCLUSÃO DE BIBLIOTECAS --------------------
#include <WiFi.h>
#include <PubSubClient.h> // Para comunicação IoT (MQTT)
#include <LiquidCrystal_I2C.h> // Driver para o LCD 2004 I2C

// ----------------- 2. CONFIGURAÇÕES GERAIS -----------------------
const char* ssid = "Wokwi-GUEST"; 
const char* password = ""; 
const char* mqtt_server = "broker.hivemq.com"; // Broker MQTT Público

// Tópicos MQTT para envio de dados
#define MQTT_TOPIC_PONTUACAO "ttg-iot/desempenho/pontuacao" 
const long INTERVALO_ENVIO_MQTT = 10000; // Enviar dados a cada 10 segundos

// ----------------- 3. CONFIGURAÇÃO DE HARDWARE (PINOS) -----------
// Botões (Sensores - INPUT_PULLUP)
const int BOTAO_1 = 25; 
const int BOTAO_2 = 26; 
const int BOTAO_3 = 27; 

// LEDs (Atuadores - OUTPUT)
const int LED_VERDE = 14; // Feedback de Acerto
const int LED_VERMELHO = 12; // Feedback de Erro

// LCD 2004 I2C (Endereço 0x27. Se travar, tente 0x3F)
LiquidCrystal_I2C lcd(0x27, 20, 4); 

// ----------------- 4. VARIÁVEIS DE LÓGICA DE JOGO -----------------
int pontuacao = 0;
int sequenciaAtual = 0; 
const int SEQUENCIA_LENGTH = 3;
const int sequenciaCorreta[SEQUENCIA_LENGTH] = {BOTAO_1, BOTAO_3, BOTAO_2};
unsigned long tempoUltimoEnvio = 0;
String statusTreinamento = "Iniciando...";

// Objetos Wi-Fi e MQTT
WiFiClient espClient;
PubSubClient client(espClient);

// ----------------- 5. FUNÇÕES DE DISPLAY E FEEDBACK -----------------

// Função para atualizar o LCD 2004
void updateDisplay() {
   lcd.clear();
  
   // Linha 1: Título do Sistema
   lcd.setCursor(0, 0);
   lcd.print("...TREINAMENTO...");
  
   // Linha 2: Pontuação (Gamificação)
   lcd.setCursor(0, 1);
   lcd.print("PONTOS: ");
   lcd.print(pontuacao);
  
   // Linha 3: Progresso (Feedback)
   lcd.setCursor(0, 2);
   lcd.print("ETAPA: ");
   lcd.print(sequenciaAtual + 1);
   lcd.print(" / 3"); 

   // Linha 4: Status do Treinamento
   lcd.setCursor(0, 3);
   lcd.print("STATUS:");
   lcd.print(statusTreinamento); 
}

// Função para dar feedback visual (LEDs)
void feedback(bool acerto) {
   if (acerto) {
      digitalWrite(LED_VERDE, HIGH);
      delay(300);
      digitalWrite(LED_VERDE, LOW);
   } else {
      digitalWrite(LED_VERMELHO, HIGH);
      delay(500);
      digitalWrite(LED_VERMELHO, LOW);
   }
}

// Função para reiniciar a sequência (após erro ou sucesso)
void resetTreinamento() {
   sequenciaAtual = 0;
   Serial.println("\--- SEQUENCIA REINICIADA! ---");
}

// ----------------- 6. FUNÇÕES DE REDE E MQTT -----------------------

void setup_wifi() {
   delay(10);
   Serial.print("Conectando-se a ");
   Serial.println(ssid);
  
   // Otimização de conexão Wi-Fi com canal 6
   WiFi.begin(ssid, password, 6); 

   while (WiFi.status() != WL_CONNECTED) {
      delay(500);
      Serial.print(".");
   }

   Serial.println("\nWiFi conectado!");
   Serial.print("IP: ");
   Serial.println(WiFi.localIP());
}

void reconnect() {
   while (!client.connected()) {
      Serial.print("Tentando conexão MQTT...");
      String clientId = "ESP32Client-";
      clientId += String(random(0xffff), HEX);
      if (client.connect(clientId.c_str())) {
         Serial.println("conectado.");
      } else {
        Serial.print("Falhou, rc=");
         Serial.print(client.state());
         Serial.println(" Tenta novamente em 2 segundos.");
         delay(2000);
      }
   }
}

// Envia a pontuação via MQTT (Dados para gestão de RH/Treinamento)
void enviarPontuacao() {
   // Cria o payload JSON
   String jsonPayload = "{\"pontuacao\": " + String(pontuacao) + ", \"nivel\": 1, \"ip\": \"" + WiFi.localIP().toString() + "\"}";
  
   if (client.publish(MQTT_TOPIC_PONTUACAO, jsonPayload.c_str())) {
      Serial.print("MQTT: Pontuação enviada: ");
      Serial.println(jsonPayload);
   } else {
      Serial.println("MQTT: Falha ao enviar a pontuação.");
   }
}

// ----------------- 7. LÓGICA DE GAMIFICAÇÃO -------------------------

void checkButton(int pinoBotao) {
   // Verifica se o botão apertado é o esperado na sequência (índice sequenciaAtual)
   if (pinoBotao == sequenciaCorreta[sequenciaAtual]) {
  
      pontuacao += 10;
     feedback(true); // LED Verde
      sequenciaAtual++;

    // Se a sequência foi completada (fim do treinamento/nível)
      if (sequenciaAtual >= SEQUENCIA_LENGTH) {
         pontuacao += 50; // Bônus por sucesso
         statusTreinamento = "Sucess!+50pts";
         updateDisplay();
         Serial.println("\n*** SUCESSO! Sequência Completa! ***");
         delay(2000); 
         resetTreinamento(); 
      } else {
            statusTreinamento = "Acerto!";
      }
   } else {
      // Erro na sequência
      pontuacao = (pontuacao >= 5) ? (pontuacao - 5) : 0; // Penalidade
      feedback(false); // LED Vermelho
      statusTreinamento = "ERROU!";
      updateDisplay();
      delay(2000); 
      resetTreinamento(); 
   }
   updateDisplay(); 
}

// ----------------- 8. FUNÇÕES PRINCIPAIS ARDUINO -------------------

void setup() {
   // Taxa de Baud Reduzida para maior estabilidade na simulação
   Serial.begin(9600); 
  
   // Configuração dos Pinos
   pinMode(BOTAO_1, INPUT_PULLUP);
   pinMode(BOTAO_2, INPUT_PULLUP);
   pinMode(BOTAO_3, INPUT_PULLUP);
   pinMode(LED_VERDE, OUTPUT);
   pinMode(LED_VERMELHO, OUTPUT);

   // Inicialização do LCD 2004 I2C
   lcd.init();
   lcd.backlight(); 
  
   lcd.print(" ...INICIANDO!...");
  
   setup_wifi();
   client.setServer(mqtt_server, 1883); 
   randomSeed(micros()); 
  
   statusTreinamento = "Aperte B1!";
   Serial.println("pronto. A sequência é B1 -> B3 -> B2.");
   updateDisplay(); 
}

void loop() {
   if (!client.connected()) {
      reconnect();
   }
   client.loop(); // Mantém a conexão MQTT viva

   // Lógica de Leitura dos Botões (Debounce Simples)
   if (digitalRead(BOTAO_1) == LOW) {
      delay(50); 
      if (digitalRead(BOTAO_1) == LOW) {
        checkButton(BOTAO_1);
         while (digitalRead(BOTAO_1) == LOW); 
      }
   }

   if (digitalRead(BOTAO_2) == LOW) {
      delay(50); 
      if (digitalRead(BOTAO_2) == LOW) {
         checkButton(BOTAO_2);
         while (digitalRead(BOTAO_2) == LOW); 
      }
   }

   if (digitalRead(BOTAO_3) == LOW) {
      delay(50); 
      if (digitalRead(BOTAO_3) == LOW) {
         checkButton(BOTAO_3);
         while (digitalRead(BOTAO_3) == LOW); 
      }
   }

   // Lógica de Envio de Dados via MQTT por tempo
   if (millis() - tempoUltimoEnvio >= INTERVALO_ENVIO_MQTT) {
      tempoUltimoEnvio = millis();
      enviarPontuacao();
      updateDisplay(); 
   }
}