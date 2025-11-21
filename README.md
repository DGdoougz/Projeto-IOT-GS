# 🚀 TTG-IoT: Treinamento Técnico Gamificado via IoT

## 🎯 Contexto e Objetivo do Projeto

Este projeto é uma solução de **Internet das Coisas (IoT)** desenvolvida para a disciplina Global Solutions 2025, focada no tema **"O Futuro do Trabalho"**.

**Problema:** A alta rotatividade e a necessidade de treinamento rápido em procedimentos técnicos essenciais resultam em baixa retenção de conhecimento e dificuldade em mensurar o desempenho individual.

**Solução:** O **TTG-IoT (Treinamento Técnico Gamificado via IoT)** transforma procedimentos técnicos repetitivos em um jogo interativo, usando a **gamificação** para aumentar o engajamento e a **IoT (MQTT)** para fornecer dados de desempenho em tempo real para a gestão de Recursos Humanos (RH).

---

## 🛠️ Detalhes da Implementação (Simulação Wokwi)

O projeto é simulado na plataforma Wokwi utilizando o microcontrolador **ESP32 DevKit V4**.

### Componentes de Hardware

O circuito simula uma estação de treinamento utilizando os seguintes componentes:

| Componente | Tipo | Conexão (GPIO) | Função no Treinamento |
| :--- | :--- | :--- | :--- |
| **Microcontrolador** | ESP32 DevKit V4 | N/A | Processamento central, lógica do jogo e gerenciamento de rede. |
| **Display** | LCD 20x4 I2C | **SDA: 21, SCL: 22** | Exibe **Pontuação** e **Status** em tempo real. |
| **Botão (B1)** | Pushbutton (Amarelo) | **GPIO 25** | Primeiro passo da sequência. |
| **Botão (B2)** | Pushbutton (Verde) | **GPIO 26** | Terceiro e último passo da sequência. |
| **Botão (B3)** | Pushbutton (Vermelho) | **GPIO 27** | Segundo passo da sequência. |
| **LED Acerto** | LED Verde | **GPIO 14** | **Feedback de Acerto** (Gamificação). |
| **LED Erro** | LED Vermelho | **GPIO 12** | **Feedback de Erro** (Penalidade). |

### Bibliotecas Essenciais

O projeto requer as seguintes bibliotecas para compilação e execução:

* **`WiFi.h`**: Para a conexão com a rede Wi-Fi virtual (`Wokwi-GUEST`).
* **`PubSubClient`**: Implementa o protocolo MQTT para a comunicação IoT.
* **`LiquidCrystal_I2C`**: Driver para o controle do display LCD 20x4 I2C.

---

## 🕹️ Lógica de Gamificação

O treinamento básico exige que o usuário complete a sequência correta de botões.

* **Sequência Correta Programada:** **B1 (GPIO 25) → B3 (GPIO 27) → B2 (GPIO 26)**.

| Ação | Resultado na Lógica | Pontuação | Feedback Visual |
| :--- | :--- | :--- | :--- |
| **Acerto no passo** | Avança para o próximo passo. | **+10 pontos** | LED Verde. |
| **Erro na sequência** | Sequência resetada e penalidade. | **-5 pontos** (Mínimo de 0) | LED Vermelho, Status: `ERROU!`. |
| **Sucesso (Fim)** | Sequência Completa. Reinício. | **+50 pontos** (Bônus) | Status: `+50 BONUS!`. |

---

## 📡 Comunicação IoT (MQTT)

A comunicação MQTT é o pilar de gestão, enviando o desempenho do usuário em tempo real para um sistema central de monitoramento. O ESP32 utiliza a rede virtual `Wokwi-GUEST` sem senha no canal 6 para otimização.

### **Configuração do Broker (Servidor)**

* **Broker:** `test.mosquitto.org` (Usado para garantir a estabilidade na simulação, evitando problemas de conexão).
* **Porta:** `1883`.

### **Tópico de Publicação**

O ESP32 publica dados de desempenho no seguinte tópico:

| Tópico MQTT | Conteúdo Enviado | Frequência |
| :--- | :--- | :--- |
| `ttg-iot/desempenho/pontuacao` | JSON contendo a pontuação atual, nível e IP do dispositivo. | A cada 10 segundos |

#### Exemplo de Payload (JSON)

```json
{
  "pontuacao": 150, 
  "nivel": 1, 
  "ip": "10.10.0.X" 
}
////////////////////////////////////////////////////////////////////////////
⚙️ Instruções para Teste
Código-Fonte: O código principal está no arquivo sketch.ino.

Inicie a Simulação: https://wokwi.com/projects/447841080031834113

Link do video explicativo : https://youtu.be/TxufU85MrUg

Teste: Interaja com os botões (GPIOs 25, 26, 27) seguindo a sequência correta (Amarelo -> Vermelho -> Verde).

Verificação IoT: Abra o Monitor Serial (Baud Rate: 9600) para confirmar as mensagens de conexão e os payloads JSON sendo enviados a cada 10 segundos.

  #================Participantes da operação =======================#

  NOME: Igor Davi Avelar Rosa Cesário RM:568163
  NOME: Douglas Taveira Vilella Roberto RM: 567846
  NOME: Wenderson da Silva Santos RM: 567847