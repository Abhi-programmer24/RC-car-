#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// CE, CSN pins for NRF24L01
RF24 radio(9, 10);

// Address for communication
const byte address[6] = "00001";

struct Data {
  int x;
  int y;
};

Data joystick;

// Motor driver pins (L298N)
int IN1 = 2;
int IN2 = 4;
int IN3 = 5;
int IN4 = 10;
// int ENA = 6; // Enable pin for motor A
// int ENB = 7; // Enable pin for motor B

void setup() {
  Serial.begin(9600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  // pinMode(ENA, OUTPUT);
  // pinMode(ENB, OUTPUT);

  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening(); // Set as receiver
}

void loop() {
  if (radio.available()) {
    radio.read(&joystick, sizeof(joystick));

    Serial.print("X: "); Serial.print(joystick.x);
    Serial.print(" | Y: "); Serial.println(joystick.y);

    // Deadzone setup
    int xMid = 512;
    int yMid = 512;
    int tol = 100; // tolerance range

    // Default speed
    // int speed = 200;  // Range 0–255
    // analogWrite(ENA, speed);
    // analogWrite(ENB, speed); 

    if (joystick.y > yMid + tol) {
      // Forward
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    } 
    else if (joystick.y < yMid - tol) {
      // Backward
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    } 
    else if (joystick.x > xMid + tol) {
      // Right turn
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, HIGH);
    } 
    else if (joystick.x < xMid - tol) {
      // Left turn
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(IN3, HIGH);
      digitalWrite(IN4, LOW);
    } 
    else {
      // Stop
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW);
      digitalWrite(IN4, LOW);
    }
  }
}
