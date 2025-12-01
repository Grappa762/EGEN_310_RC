#include <SoftwareSerial.h>
#include <Servo.h>

//initialize Bluetooth serial on pins 2 and 3
SoftwareSerial BTSerial(2, 3); 
//motor driver control pins
const int motorPin1 = 4; 
const int motorPin2 = 5; 
const int enablePin = 6; 
int motorSpeed = 150;  //default PWM speed for motor
//initialize servo and assign pin and signal values
Servo steeringServo;
int servoPin = 9;
int stopSignal = 94;     //servo position for straight
int leftSignal = 84;     //servo position for left turn
int rightSignal = 104;   //servo position for right turn

void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600);
  //set motor pins as outputs
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
  pinMode(enablePin, OUTPUT);
  analogWrite(enablePin, motorSpeed);  //set initial motor speed
  //attach servo and set initial position
  steeringServo.attach(servoPin);
  steeringServo.write(stopSignal);
  Serial.println("Bluetooth RC car ready.");
}

void loop() {
  //check if data is available from Bluetooth module
  if (BTSerial.available()) {
    char cmd = BTSerial.read();
    Serial.print("Received command: ");
    Serial.println(cmd);
    //motor control commands
    switch (cmd) {
      case 'w':  //forward
        digitalWrite(motorPin1, HIGH);
        digitalWrite(motorPin2, LOW);
        break;
      case 's':  //reverse
        digitalWrite(motorPin1, LOW);
        digitalWrite(motorPin2, HIGH);
        break;
      case 'x':  //stop motor
        digitalWrite(motorPin1, LOW);
        digitalWrite(motorPin2, LOW);
        break;
    }
    //steering control commands
    switch (cmd) {
      case 'a':  //turn left
        steeringServo.write(leftSignal);
        break;
      case 'd':  //turn right
        steeringServo.write(rightSignal);
        break;
      case 'c':  //center steering
        steeringServo.write(stopSignal);
        break;
    }
  }
}
