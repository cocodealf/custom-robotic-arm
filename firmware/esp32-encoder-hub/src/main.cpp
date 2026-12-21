#include <Arduino.h>

#include <Wire.h>
#include "Encoders.h"
#include "UartEsp.h"

#define RXD2 20
#define TXD2 21

bool debug = true;

void setup() {
  Serial1.begin(921600, SERIAL_8N1, RXD2, TXD2);
  initializeUARTEsp();
  Wire.begin();
  Wire.setClock(400000);
}

void loop() {
  
}
