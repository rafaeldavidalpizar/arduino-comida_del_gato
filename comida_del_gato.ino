#include <Servo.h>

Servo myservo;  // create Servo object to control a servo
int val;    // variable to read the value from the analog pin
int step;
unsigned long timer_start;
unsigned long timer_current;
int led;
int seconds;
int hours;
int food_hours;

void setup() {
  pinMode(13, OUTPUT);
  val = 0;
  step = 1;
  myservo.attach(9);  // attaches the servo on pin 9 to the Servo object
  myservo.write(0);
  timer_start = millis();
  led = HIGH;
  food_hours = 5;   // This is the amount of time between food operation
  seconds = 0;
  hours = 0;
  food_operation();
}

void food_operation(){
  // Mover a 120 grados
  for (int i=0; i<7; i++){
    myservo.write(120);
    delay(800); // Esperar un segundo en 120 grados

    // Regresar a 0 grados
    myservo.write(0);
    delay(800); // Esperar un segundo en 0 grados
  }
}

void loop() {
  timer_current = millis();
  if ((timer_current - timer_start) > 1000){
    timer_start = millis();
    seconds++;
    led = !led;
    digitalWrite(13, led);
  }

  if (seconds >= 3600){
    seconds = 0;
    hours++;
  }

  if (hours >= food_hours){
    hours = 0;
    food_operation();
  }
}                       