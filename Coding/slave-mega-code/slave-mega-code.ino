#include <Wire.h>
#include "Ultrasonic_Tele.h"
#include "Constantes.h"
#include "Leds.h"

#define SLAVE_ADDRESS 0x08

// Variável para armazenar a última distância medida
int distanciaCm = 0;

volatile uint8_t vetor_distancias[TOTAL_VAGAS];
volatile bool requisicaoRecebida = false;

void setup() {
  Serial.begin(115200);
  
  // Entra no barramento I2C como Slave no endereço 0x08
  Wire.begin(SLAVE_ADDRESS);
  
  // Registra as funções de callback para requisição e recepção
  Wire.onRequest(requestEventVetorSensores);
  Wire.onReceive(receiveEvent);  

  for (int i = 0; i < TOTAL_VAGAS; i++ ){
    sensores[i] = new NewPing (TRIGGER, pinosSensores[i], MAX_DISTANCE); // Each sensor's trigger pin, echo pin, and max distance to ping.
  } 

  configuraLeds();

  Serial.println("Arduino Mega I2C Slave pronto!");
}

void loop() {
  // O processamento principal do Mega fica aqui
  
  for (uint8_t i = 0; i < TOTAL_VAGAS; i++ ){
    //vetor_distancias[i] = sensores[i]->ping_cm();
    uint8_t cm = (uint8_t)sensores[i]->ping_cm();

    noInterrupts();
    vetor_distancias[i] = cm;
    interrupts();

    delay(30); // Evita eco cruzado entre sensores próximos    
  }

  if (requisicaoRecebida) {
    uint8_t copia[TOTAL_VAGAS];
    noInterrupts();
    requisicaoRecebida = false;
    memcpy(copia, (const void*)vetor_distancias, sizeof(copia));
    interrupts();

    Serial.print("Enviado via I2C (14 bytes): ");
    for (uint8_t i = 0; i < TOTAL_VAGAS; i++) {
      Serial.print("V");
      Serial.print(i + 1);
      Serial.print("=");
      Serial.print(copia[i]);
      Serial.print("cm ");

      /*Parte nova: integração com leds*/
      if(copia[i] < LIMIAR_OCUPADA_CM){
        comanda_led(i+1,'r');
      }
      else{
        comanda_led(i+1,'g');
      }


    }
    Serial.println();
  }
}

void requestEventVetorSensores(){
  uint8_t snapshot[TOTAL_VAGAS];
  for (uint8_t i = 0; i < TOTAL_VAGAS; i++) {
    snapshot[i] = vetor_distancias[i];
  }
  Wire.write(snapshot, TOTAL_VAGAS);
  requisicaoRecebida = true;
}

// Executado quando a ESP32 envia dados para o Mega
void receiveEvent(int howMany) {
  while (Wire.available()) {
    char c = Wire.read();
    Serial.print(c);
  }
  Serial.println();
}

void imprimeDistancias(int vaga, int dist){    
    Serial.println("------------------------");
    Serial.print("Vaga ");
    Serial.print(vaga + 1);
    Serial.print(" - Distancia ");
    Serial.print(dist);
    Serial.println(" cm");    
}
