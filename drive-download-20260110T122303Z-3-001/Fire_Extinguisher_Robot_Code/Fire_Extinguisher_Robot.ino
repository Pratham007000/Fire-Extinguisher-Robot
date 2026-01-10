#include <Servo.h>  //include servo.h library

Servo myservo;

int pos = 0;

int motor_speed = 255;

boolean fire = false;

#define Left 9      // left sensor

#define Right 10    // right sensor

#define Forward 8   //front sensor

#define LM1 2       // left motor (IN1)

#define LM2 7       // left motor (IN2)

#define RM1 4       // right motor (IN3)

#define RM2 12       // right motor (IN4)

#define pump_1  6    //pump input 6

#define pump_2 13    // pump input 13

void setup() {

  pinMode(Left, INPUT);

  pinMode(Right, INPUT);

  pinMode(Forward, INPUT);

  pinMode(LM1, OUTPUT);

  pinMode(LM2, OUTPUT);

  pinMode(RM1, OUTPUT);

  pinMode(RM2, OUTPUT);

  pinMode(pump_1, OUTPUT);

  pinMode(pump_2, OUTPUT);

  analogWrite(3, motor_speed);

  analogWrite(5, motor_speed);

  myservo.attach(11);

  myservo.write(90);
  Serial.begin(9600);

}

void put_off_fire() {

    //delay (500);  

    digitalWrite(LM1, HIGH);

    digitalWrite(LM2, HIGH);

    digitalWrite(RM1, HIGH);

    digitalWrite(RM2, HIGH);

    digitalWrite(pump_1, LOW);

    digitalWrite(pump_2, HIGH);

   delay(500);

    for (pos = 50; pos <= 130; pos += 1) {

    myservo.write(pos);

    delay(10);  

  }

  for (pos = 130; pos >= 50; pos -= 1) {

    myservo.write(pos);

    delay(10);

  }

  digitalWrite(pump_1,LOW);

  digitalWrite(pump_2,LOW);

  myservo.write(90);

  fire=false;

} 

void loop() {

   myservo.write(90); //Sweep_Servo();  
    int left = digitalRead(Left);
    int right = digitalRead(Right);
    int forward = digitalRead(Forward);

    if (left == 0 && right == 0 && forward == 0) {   
      Serial.print("Forward(detected in all directions)\n");
    
    digitalWrite(LM1, HIGH);

    digitalWrite(LM2, LOW);

    digitalWrite(RM1, HIGH);

    digitalWrite(RM2, LOW);

    fire = true;

    }  

    else if (left == 0 && right == 1 && forward == 0) {
      Serial.print("Left and forward\n");

    digitalWrite(LM1, LOW);

    digitalWrite(LM2, HIGH);

    digitalWrite(RM1, HIGH);

    digitalWrite(RM2, LOW);

    fire = true;

    }   

    else if (left == 0 && right == 1 && forward == 1) {
      Serial.print("Left only\n");

    digitalWrite(LM1, LOW);

    digitalWrite(LM2, HIGH);

    digitalWrite(RM1, HIGH);

    digitalWrite(RM2, LOW);

    }

     else if (left == 1 && right == 0 && forward == 0) {
        Serial.print("Right and forward\n");
       digitalWrite(LM1, HIGH);

     digitalWrite(LM2, LOW);

     digitalWrite(RM1, LOW);

     digitalWrite(RM2, HIGH);

    } else if (left == 1 && right == 0 && forward == 1) {
    Serial.println("Fire detected on Right only\n");
    // Turn hard left
    digitalWrite(LM1, HIGH);
    
    digitalWrite(LM2, LOW);
    
    digitalWrite(RM1, LOW);
    
    digitalWrite(RM2, HIGH);
    
    } else if (left == 1 && right == 1 && forward == 0) {
    Serial.println("Fire detected on Forward only\n");
    // Move forward
    digitalWrite(LM1, HIGH);
    
    digitalWrite(LM2, LOW);
    
    digitalWrite(RM1, HIGH);
    
    digitalWrite(RM2, LOW);x
    fire = true;
  } else if (left == 1 && right == 1 && forward == 1) {
    Serial.println("No fire detected\n");
    // Normal operation or stop
    digitalWrite(LM1, LOW);
    
    digitalWrite(LM2, LOW);
    
    digitalWrite(RM1, LOW);
    
    digitalWrite(RM2, LOW);
  }

    delay(800); //change this value to increase the distance  

    while (fire == true) {

      put_off_fire();

     }

}