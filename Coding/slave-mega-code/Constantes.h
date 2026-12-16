//Pinos digitais do Arduino Mega não utilizados como saídas digitais para evitar conflitos:
// 0 e 1 (RX e TX da Serial)
// 20 e 21 (SDA – Serial Data e SCL – Serial Clock)

#define TOTAL_VAGAS 14
#define ATRASO 2000
#define LIMIAR_OCUPADA_CM 10 // Ocupada se distancia > 0 e < 10 cm

#define MAX_DISTANCE 100 // Distância máxima que queremos medir (em cm). Cabe, com folga, em 1 byte

//Fios cinzas
#define ECHO_SENSOR_1 2
#define ECHO_SENSOR_2 3
#define ECHO_SENSOR_3 4
#define ECHO_SENSOR_4 5
#define ECHO_SENSOR_5 6
#define ECHO_SENSOR_6 7
#define ECHO_SENSOR_7 8
#define ECHO_SENSOR_8 9
#define ECHO_SENSOR_9 10
#define ECHO_SENSOR_10 11
#define ECHO_SENSOR_11 12
#define ECHO_SENSOR_12 13
#define ECHO_SENSOR_13 14
#define ECHO_SENSOR_14 15

//Fios azuis (todos devem estar interligados)
#define TRIGGER 16

//Fios amarelos (anodo vermelho, pinos ímpares) e brancos (anodo verde, pinos pares)
#define LED_VM_SENSOR_1 17
#define LED_VD_SENSOR_1 18

#define LED_VM_SENSOR_2 19
#define LED_VD_SENSOR_2 22

//#define LED_VD_SENSOR_3 23 //não estava com tensão nos pinos 23 e 24
//#define LED_VM_SENSOR_3 24

#define LED_VM_SENSOR_3 23
#define LED_VD_SENSOR_3 24

#define LED_VM_SENSOR_4 25
#define LED_VD_SENSOR_4 26

#define LED_VM_SENSOR_5 27
#define LED_VD_SENSOR_5 28

#define LED_VM_SENSOR_6 29
#define LED_VD_SENSOR_6 30

#define LED_VM_SENSOR_7 31
#define LED_VD_SENSOR_7 32

#define LED_VM_SENSOR_8 47
#define LED_VD_SENSOR_8 48

#define LED_VM_SENSOR_9 35
#define LED_VD_SENSOR_9 36

#define LED_VM_SENSOR_10 37
#define LED_VD_SENSOR_10 38

#define LED_VM_SENSOR_11 39
#define LED_VD_SENSOR_11 40

#define LED_VM_SENSOR_12 41
#define LED_VD_SENSOR_12 42

#define LED_VM_SENSOR_13 43
#define LED_VD_SENSOR_13 44

#define LED_VM_SENSOR_14 45
#define LED_VD_SENSOR_14 46