# Monitoramento de Vagas de Estacionamento (`monitor-vagas-tele-ifsul`)

O projeto utiliza sensores ultrassônicos HC-SR04 para detectar veículos em quatorze vagas e LEDs bicolores para sinalização visual em tempo real. O processamento usa uma arquitetura mestre-escravo, onde um Arduino Mega ADK gerencia os sensores e LEDs, enviando os dados via barramento I2C a um ESP32 que atua como servidor Web Wi-Fi.

## Arquitetura do Sistema

O projeto é dividido em dois firmwares que se comunicam via **I2C**:

```text
[14x Sensores HC-SR04 + 14x LEDs Bicolores]
                     │
                     ▼
    [Arduino Mega ADK (Slave - slave-mega-code.ino)]
                     │
           (Barramento I2C + Nível Lógico)
                     │
                     ▼
  [ESP32 (Master + Servidor Web - master-esp32-code.ino)]

```

## Hardware Necessário

* 1x **Arduino Mega ADK**

* 1x **ESP32**

* 14x **Sensores ultrassônicos HC-SR04**

* 14x **LEDs bicolores** 

* Resistores limitadores adequados (220 ohms)

* 1x **Conversor de nível lógico bidirecional (5V ↔ 3.3V)** (para adaptação entre os sinais I2C do Mega ADK e do ESP32)

* Fonte de alimentação dimensionada para o circuito

## Adicionais de Hardware Recomendáveis

* Expansor para Arduino Mega 2560 com Bornes

* Suporte para sensor ultrassônico 

## Como Usar

1. Abra **slave-mega-code.ino** na Arduino IDE, selecione a placa **Arduino Mega ADK (ou Mega)** e a porta serial correspondente e faça o upload.

2. Abra **master-esp32-code.ino** na Arduino IDE, selecione a placa **ESP32** e a porta serial correspondente e faça o upload.

3. Acompanhe a conexão Wi-Fi / endereço IP do servidor web do ESP32 no Monitor Serial para visualizar o status das 14 vagas.

4. Caso o ESP32 não encontre uma rede sem fio previamente salva, ele cria uma rede provisória intitulada **"Estacionamento-Config"** a qual será necessário realizar a autenticação (senha **tele2026**) de modo a escolher uma nova rede gerenciada pelo Wi-Fi Manager

5. Com a conexão estabelecida, insira o IP atribuído ao ESP32 na barra de endereço de um navegador para visualizar o status de ocupação do estacionamento