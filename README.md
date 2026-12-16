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