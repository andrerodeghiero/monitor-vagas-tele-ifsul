#include "Constantes.h"

int pinosLeds[TOTAL_VAGAS*2] = {
    LED_VD_SENSOR_1, LED_VM_SENSOR_1, 
    LED_VD_SENSOR_2, LED_VM_SENSOR_2,
    LED_VD_SENSOR_3, LED_VM_SENSOR_3,
    LED_VD_SENSOR_4, LED_VM_SENSOR_4,
    LED_VD_SENSOR_5, LED_VM_SENSOR_5,
    LED_VD_SENSOR_6, LED_VM_SENSOR_6,
    LED_VD_SENSOR_7, LED_VM_SENSOR_7,
    LED_VD_SENSOR_8, LED_VM_SENSOR_8,
    LED_VD_SENSOR_9, LED_VM_SENSOR_9,
    LED_VD_SENSOR_10, LED_VM_SENSOR_10,
    LED_VD_SENSOR_11, LED_VM_SENSOR_11,
    LED_VD_SENSOR_12, LED_VM_SENSOR_12,
    LED_VD_SENSOR_13, LED_VM_SENSOR_13,
    LED_VD_SENSOR_14, LED_VM_SENSOR_14
};

void configuraLeds(){
    for (int i = 0; i < TOTAL_VAGAS*2; i++ ){
        pinMode(pinosLeds[i],OUTPUT);
    }
}

void comanda_led(uint8_t led, char cor){
  switch(led){
    case 1:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_1,HIGH);
        digitalWrite(LED_VD_SENSOR_1,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_1,LOW);
          digitalWrite(LED_VD_SENSOR_1,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_1,LOW);
          digitalWrite(LED_VD_SENSOR_1,LOW);
        }
      }
      break;

    case 2:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_2,HIGH);
        digitalWrite(LED_VD_SENSOR_2,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_2,LOW);
          digitalWrite(LED_VD_SENSOR_2,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_2,LOW);
          digitalWrite(LED_VD_SENSOR_2,LOW);
        }
      }
      break;
    
    case 3:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_3,HIGH);
        digitalWrite(LED_VD_SENSOR_3,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_3,LOW);
          digitalWrite(LED_VD_SENSOR_3,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_3,LOW);
          digitalWrite(LED_VD_SENSOR_3,LOW);
        }
      }
      break;
    
    case 4:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_4,HIGH);
        digitalWrite(LED_VD_SENSOR_4,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_4,LOW);
          digitalWrite(LED_VD_SENSOR_4,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_4,LOW);
          digitalWrite(LED_VD_SENSOR_4,LOW);
        }
      }
      break;

    case 5:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_5,HIGH);
        digitalWrite(LED_VD_SENSOR_5,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_5,LOW);
          digitalWrite(LED_VD_SENSOR_5,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_5,LOW);
          digitalWrite(LED_VD_SENSOR_5,LOW);
        }
      }
      break;
    
    case 6:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_6,HIGH);
        digitalWrite(LED_VD_SENSOR_6,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_6,LOW);
          digitalWrite(LED_VD_SENSOR_6,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_6,LOW);
          digitalWrite(LED_VD_SENSOR_6,LOW);
        }
      }
      break;
    
    case 7:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_7,HIGH);
        digitalWrite(LED_VD_SENSOR_7,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_7,LOW);
          digitalWrite(LED_VD_SENSOR_7,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_7,LOW);
          digitalWrite(LED_VD_SENSOR_7,LOW);
        }
      }
      break;

    case 8:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_8,HIGH);
        digitalWrite(LED_VD_SENSOR_8,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_8,LOW);
          digitalWrite(LED_VD_SENSOR_8,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_8,LOW);
          digitalWrite(LED_VD_SENSOR_8,LOW);
        }
      }
      break;
    
    case 9:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_9,HIGH);
        digitalWrite(LED_VD_SENSOR_9,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_9,LOW);
          digitalWrite(LED_VD_SENSOR_9,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_9,LOW);
          digitalWrite(LED_VD_SENSOR_9,LOW);
        }
      }
      break;
    
    case 10:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_10,HIGH);
        digitalWrite(LED_VD_SENSOR_10,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_10,LOW);
          digitalWrite(LED_VD_SENSOR_10,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_10,LOW);
          digitalWrite(LED_VD_SENSOR_10,LOW);
        }
      }
      break;

    case 11:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_11,HIGH);
        digitalWrite(LED_VD_SENSOR_11,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_11,LOW);
          digitalWrite(LED_VD_SENSOR_11,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_11,LOW);
          digitalWrite(LED_VD_SENSOR_11,LOW);
        }
      }
      break;
    
    case 12:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_12,HIGH);
        digitalWrite(LED_VD_SENSOR_12,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_12,LOW);
          digitalWrite(LED_VD_SENSOR_12,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_12,LOW);
          digitalWrite(LED_VD_SENSOR_12,LOW);
        }
      }
      break;

    case 13:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_13,HIGH);
        digitalWrite(LED_VD_SENSOR_13,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_13,LOW);
          digitalWrite(LED_VD_SENSOR_13,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_13,LOW);
          digitalWrite(LED_VD_SENSOR_13,LOW);
        }
      }
      break;

    case 14:
      if (cor == 'r'){//red
        digitalWrite(LED_VM_SENSOR_14,HIGH);
        digitalWrite(LED_VD_SENSOR_14,LOW);
      }
      else{
        if (cor == 'g'){//g
          digitalWrite(LED_VM_SENSOR_14,LOW);
          digitalWrite(LED_VD_SENSOR_14,HIGH);
        }
        else{
          digitalWrite(LED_VM_SENSOR_14,LOW);
          digitalWrite(LED_VD_SENSOR_14,LOW);
        }
      }
      break;

  }//fecha switch
}