#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// CE, CSN pins for NRF24L01
RF24 radio(9, 10);

// Address for communication
const byte address[6] = "00001";

// Joystick pins
int VRx = A0;
int VRy = A1;

struct Data {
  int x;
  int y;
};

Data joystick;

void setup() {
  Serial.begin(9600);

  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening(); // Set as transmitter
}

void loop() {
  // Read joystick
  joystick.x = analogRead(VRx);
  joystick.y = analogRead(VRy);

  // Send data
  radio.write(&joystick, sizeof(joystick));

  // Debug
  Serial.print("X: "); Serial.print(joystick.x);
  Serial.print(" | Y: "); Serial.println(joystick.y);

  delay(50);
}
