# monitor-vagas-tele-ifsul
O projeto utiliza sensores ultrassônicos HC-SR04 para detectar veículos em quatorze vagas e LEDs bicolores para sinalização visual em tempo real. O processamento usa uma arquitetura mestre-escravo, onde um Arduino Mega ADK gerencia os sensores e LEDs, enviando os dados via barramento I2C a um ESP32 que atua como servidor Web Wi-Fi.
