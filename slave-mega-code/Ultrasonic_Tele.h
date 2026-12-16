/*
Baseado no exemplo de biblioteca NewPing: NewPing3Sensors.ino
Pinos especiais não utilizados:
0 e 1   -> utilizados na comunicação serial/USB
20 e 21 -> utilizados na comunicação I2C (SDA e SCL, respectivamente)
*/

#include <NewPing.h>
#include "Constantes.h"

int pinosSensores[TOTAL_VAGAS] = {
    ECHO_SENSOR_1, ECHO_SENSOR_2, ECHO_SENSOR_3, ECHO_SENSOR_4, ECHO_SENSOR_5, ECHO_SENSOR_6, ECHO_SENSOR_7,
    ECHO_SENSOR_8, ECHO_SENSOR_9, ECHO_SENSOR_10, ECHO_SENSOR_11, ECHO_SENSOR_12, ECHO_SENSOR_13, ECHO_SENSOR_14
};

NewPing *sensores[TOTAL_VAGAS]; // Vetor de ponteiros para os sensores (NewPing não possui um construtor vazio para criação prévia antes de inicializar)
/*
Não posso ter um for fora de função
for (int i = 0; i < TOTAL_VAGAS; i++ ){
        sensores[i] = new NewPing (TRIGGER, pinosSensores[i], MAX_DISTANCE); // Each sensor's trigger pin, echo pin, and max distance to ping.
}    
*/

