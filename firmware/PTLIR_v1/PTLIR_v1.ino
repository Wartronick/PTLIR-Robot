//Comandos de controle:
//Função: tecla

//Comandos atuação:

//Parar motores: "w"
//Atuar positivo: "q"
//Atuar negativo: "e"

//Selecionar motores:

//Motor 1: "1"
//Motor 2: "2"
//Motor 3: "3"
//Motor 4: "4"
//Motor 5: "5"
//Motor 6: "6"
//Motor dc 1: "7"


//Motor dc 2: "8"


// Bibliotecas
#include <AccelStepper.h>

// Configuração dos motores
//Numero de passos
#include <AccelStepper.h>
#define motor1_step 1000
#define motor2_step 10000
#define motor3_step 16000
#define motor4_step 16000
#define motor5_step 100
#define motor6_step 100
#define motor_dc_1_step 255
#define motor_dc_2_step 255

//Motores de passo
#define step_1 22
#define dir_1 23
#define step_2 24
#define dir_2 25
#define step_3 26
#define dir_3 27
#define step_4 28
#define dir_4 29
#define step_5 30
#define dir_5 31
#define step_6 32
#define dir_6 33

#define motor_speed 2000
#define motor_max_speed 5000
#define motor_acceleration 2000

AccelStepper motor_1(AccelStepper::DRIVER, step_1, dir_1);
AccelStepper motor_2(AccelStepper::DRIVER, step_2, dir_2);
AccelStepper motor_3(AccelStepper::DRIVER, step_3, dir_3);
AccelStepper motor_4(AccelStepper::DRIVER, step_4, dir_4);
AccelStepper motor_5(AccelStepper::DRIVER, step_5, dir_5);
AccelStepper motor_6(AccelStepper::DRIVER, step_6, dir_6);

//Motores DC

#define DC_Motor_11 8
#define DC_Motor_12 9
#define DC_Motor_1_en 2

#define DC_Motor_21 10
#define DC_Motor_22 11
#define DC_Motor_2_en 3

// #define Atuador_1 38
// #define Atuador_2 39

bool motores_inercia = 0;

//Funções Motores DC

// Função para desligar o motor
void motorOff(int pin1, int pin2) {
  digitalWrite(pin1, LOW);
  digitalWrite(pin2, LOW);
}

// Função para mover o motor para frente
void motorForward(int pin1, int pin2) {
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, LOW);
}

// Função para mover o motor para trás
void motorReverse(int pin1, int pin2) {
  digitalWrite(pin1, LOW);
  digitalWrite(pin2, HIGH);
}

void setMotorSpeed(int enablePin, int pwmValue) {
  pwmValue = constrain(pwmValue, 0, 255);

  analogWrite(enablePin, pwmValue);
}

//Globais
int motor_atual = 0;

// Funções de controle
void Stop() {
  motor_1.setSpeed(0);
  motor_1.move(0);
  motor_2.setSpeed(0);
  motor_2.move(0);
  motor_3.setSpeed(0);
  motor_3.move(0);
  motor_4.setSpeed(0);
  motor_4.move(0);
  motor_5.setSpeed(0);
  motor_5.move(0);
  motor_6.setSpeed(0);
  motor_6.move(0);

  motorOff(DC_Motor_11, DC_Motor_12);
  motorOff(DC_Motor_21, DC_Motor_22);
  // motorOff(Atuador_1,Atuador_2);
  motores_inercia = 0;
}

void motor1(int steps) {
  motor_1.setSpeed(motor_speed);
  motor_1.move(steps);
}

void motor2(int steps) {
  motor_2.setSpeed(motor_speed);
  motor_2.move(steps);
}

void motor3(int steps) {
  motor_3.setSpeed(motor_speed);
  motor_3.move(steps);
}

void motor4(int steps) {
  motor_4.setSpeed(motor_speed);
  motor_4.move(steps);
}

void motor5(int steps) {
  motor_5.setSpeed(motor_speed);
  motor_5.move(steps);
}

void motor6(int steps) {
  motor_6.setSpeed(motor_speed);
  motor_6.move(steps);
}

void motor_dc1(int speed) {
  if (speed > 0 & motores_inercia == 0) {
    setMotorSpeed(DC_Motor_1_en, speed);
    motorForward(DC_Motor_11, DC_Motor_12);
    motores_inercia = 1;
  }
  if (speed < 0 & motores_inercia == 0) {
    setMotorSpeed(DC_Motor_1_en, -speed);
    motorReverse(DC_Motor_11, DC_Motor_12);
    motores_inercia = 1;
  }
}

void motor_dc2(int speed) {
  if (speed > 0 & motores_inercia == 0) {
    setMotorSpeed(DC_Motor_2_en, speed);
    motorForward(DC_Motor_21, DC_Motor_22);
    motores_inercia = 1;
  }
  if (speed < 0 & motores_inercia == 0) {
    setMotorSpeed(DC_Motor_2_en, speed);
    motorReverse(DC_Motor_21, DC_Motor_22);
    motores_inercia = 1;
  }
}
// void atuador(int speed){
//   if(speed>0){
//     setMotorSpeed(Atuador_1, speed);
//     motorForward(Atuador_1,Atuador_2);
//   }
//   if(speed<0){
//     setMotorSpeed(Atuador_1, speed);
//     motorReverse(Atuador_1,Atuador_2);
//   }
// }

// Configuração
void setup() {
  Serial.begin(57600);

  motor_1.setMaxSpeed(motor_max_speed);
  motor_1.setAcceleration(motor_acceleration);
  motor_1.setSpeed(0);

  motor_2.setMaxSpeed(motor_max_speed);
  motor_2.setAcceleration(motor_acceleration);
  motor_2.setSpeed(0);

  motor_3.setMaxSpeed(motor_max_speed);
  motor_3.setAcceleration(motor_acceleration);
  motor_3.setSpeed(0);

  motor_4.setMaxSpeed(motor_max_speed);
  motor_4.setAcceleration(motor_acceleration);
  motor_4.setSpeed(0);

  motor_5.setMaxSpeed(motor_max_speed);
  motor_5.setAcceleration(motor_acceleration);
  motor_5.setSpeed(0);

  motor_6.setMaxSpeed(motor_max_speed);
  motor_6.setAcceleration(motor_acceleration);
  motor_6.setSpeed(0);

  pinMode(DC_Motor_11, OUTPUT);
  pinMode(DC_Motor_12, OUTPUT);
  pinMode(DC_Motor_21, OUTPUT);
  pinMode(DC_Motor_22, OUTPUT);
  pinMode(DC_Motor_1_en, OUTPUT);
  pinMode(DC_Motor_2_en, OUTPUT);
  // pinMode(Atuador_1, OUTPUT);
  // pinMode(Atuador_2, OUTPUT);


  motorOff(DC_Motor_11, DC_Motor_12);
  motorOff(DC_Motor_21, DC_Motor_22);

  // motorOff(Atuador_1,Atuador_2);
}

bool rotina_in = 0;
unsigned long tempo_atual;
unsigned long prox_tempo;
int contador = 0;
#define tempo_entre 5000

// Loop
void loop() {
  //Motores de passo
  if (motor_1.distanceToGo() != 0) {
    motor_1.run();
  } else {
    motor_1.setSpeed(0);
  }

  if (motor_2.distanceToGo() != 0) {
    motor_2.run();
  } else {
    motor_2.setSpeed(0);
  }

  if (motor_3.distanceToGo() != 0) {
    motor_3.run();
  } else {
    motor_3.setSpeed(0);
  }

  if (motor_4.distanceToGo() != 0) {
    motor_4.run();
  } else {
    motor_4.setSpeed(0);
  }

  if (motor_5.distanceToGo() != 0) {
    motor_5.run();
  } else {
    motor_5.setSpeed(0);
  }

  if (motor_6.distanceToGo() != 0) {
    motor_6.run();
  } else {
    motor_6.setSpeed(0);
  }

  //Controle
  if (Serial.available() > 0) {
    char command = Serial.read();
    switch (command) {

      case '1':
        motor_atual = 1;
        Serial.println("Motor atual = 1");
        break;
      case '2':
        motor_atual = 2;
        Serial.println("Motor atual = 2");
        break;
      case '3':
        motor_atual = 3;
        Serial.println("Motor atual = 3");
        break;
      case '4':
        motor_atual = 4;
        Serial.println("Motor atual = 4");
        break;
      case '5':
        motor_atual = 5;
        Serial.println("Motor atual = 5");
        break;
      case '6':
        motor_atual = 6;
        Serial.println("Motor atual = 6");
        break;
      case '7':
        motor_atual = 7;
        Serial.println("Motor DC atual = 1");
        break;
      case '8':
        motor_atual = 8;
        Serial.println("Motor DC atual = 2");
        break;
      case '9':
        motor_atual = 9;
        Serial.println("Atuador");
        break;

      case 'w':
        Stop();
        // motor_atual = 0;
        break;
      case 'e':
        if (motor_atual != 0) {
          switch (motor_atual) {
            case 1: motor1(motor1_step); break;
            case 2: motor2(motor2_step); break;
            case 3: motor3(motor3_step); break;
            case 4: motor4(motor4_step); break;
            case 5: motor5(motor5_step); break;
            case 6: motor6(motor6_step); break;
            case 7: motor_dc1(motor_dc_1_step); break;
            case 8: motor_dc2(motor_dc_2_step); break;
            // case 9: atuador(150); break;
            default: break;
          }
        }
        break;
      case 'q':
        if (motor_atual != 0) {
          switch (motor_atual) {
            case 1: motor1(-motor1_step); break;
            case 2: motor2(-motor2_step); break;
            case 3: motor3(-motor3_step); break;
            case 4: motor4(-motor4_step); break;
            case 5: motor5(-motor5_step); break;
            case 6: motor6(-motor6_step); break;
            case 7: motor_dc1(-motor_dc_1_step); break;
            case 8: motor_dc2(-motor_dc_2_step); break;
            // case 9: atuador(-150); break;
            default: break;
          }
        }
        break;
      case 'r':
        Serial.println("Rotina ativada, código travado");

        tempo_atual = millis();
        prox_tempo = tempo_atual;
        rotina_in = 1;
        contador = 0;
        break;
      case 't':
        Serial.println("Rotina desativada, código destravado");

        rotina_in = 0;
        break;
      default: break;
    }
  }
  if (rotina_in) {
    tempo_atual = millis();
    if (tempo_atual >= prox_tempo) {
      if (contador == 0) {
        prox_tempo = tempo_atual + 2000;
        Serial.println("<M1>");
        motor1(-motor1_step);
      }
      if (contador == 1) {
        prox_tempo = tempo_atual + 6000;
        Serial.println("<down M3>");
        motor3(-motor3_step);
      }
      if (contador == 2) {
        prox_tempo = tempo_atual + 6000;
        Serial.println("<down M4>");
        motor4(-motor4_step);
      }
      if (contador == 3) {
        prox_tempo = tempo_atual + 5000;
        Serial.println("<M2>");
        motor2(motor2_step);
      }
      if (contador == 4) {
        prox_tempo = tempo_atual + 2000;
        Serial.println("<M1>");
        motor1(motor1_step);
      }
      if (contador == 5) {
        prox_tempo = tempo_atual + 6000;
        Serial.println(">up M3<");
        motor3(motor3_step);
      }
      if (contador == 6) {
        prox_tempo = tempo_atual + 6000;
        Serial.println(">up M4<");
        motor4(motor4_step);
      }
      if (contador == 7) {
        prox_tempo = tempo_atual + 5000;
        Serial.println(">M2<");
        motor2(-motor2_step);
        contador = -1;
      }
      if (contador == 8) {  //Ligar motor 1
        prox_tempo = tempo_atual + 2000;
        Serial.println(">Mdc1<");
        motor_dc1(motor_dc_1_step);
      }

      if (contador == 9) {  //Desligar motor 1 e 2 (Vai desligar os dois)
        prox_tempo = tempo_atual + 2000;
        Serial.println(">Moff<");
        Stop();
        contador = -1;
      }
      contador++;
    }
  }
}
