// AltSoftSerial transmit/Receive Test
//
// from https://github.com/PaulStoffregen/AltSoftSerial/blob/master/examples/ReceiveTest/ReceiveTest.ino
//
// Transmit data with Serial1 and try to receive
// it with AltSoftSerial.  You must connect a wire
// from Serial1 TX to AltSoftSerial RX.

#include <AltSoftSerial.h>

AltSoftSerial altser;
const int mybaud = 9600;

// UNO connection to a RS232-TTL
// UNO PIN 8 Rx to RS232 RXD
// UNO pin 9 Tx to RS232 TXD

// Board            Serial1 TX   AltSoftSerial RX
// -----            ----------   ----------------
// UNO/nano              9              8
// Teensy 3.x            1              20
// Teensy 2.0            8 (D3)         10 (C7)
// Teensy++ 2.0          3 (D3)          4 (D4)
// Arduino Leonardo      1              13
// Arduino Mega         18              48

// Serial1 on AVR @ 16 MHz minimum baud is 245
// Serial1 on Teensy 3.2 @ 96 MHz minimum baud is 733

void setup() {
  delay(200);
  Serial.begin(115200);
  while (!Serial)
    ;                    // wait for Arduino Serial Monitor
  altser.begin(mybaud);  // to AltSoftSerial RX
  Serial.println("\n\nAltSoftSerial transmit/ Receive Test");
  Serial.println("on a UNO connect pins 8 and 9 for a loopback test");
  Serial.println("using RS232 module connect pins 2 and 3 for a loopback test");
  Serial.println("characters entered on serial monitor keyboard are echoed back via serial to the display");
}

void loop() {
  // transmit a test byte on Serial 1
  if (Serial.available() > 0) {
    char ch=Serial.read();
    //Serial.write(ch);
    altser.write(ch);
  }
  // attempt to receive it by AltSoftSerial
  if (altser.available() > 0) {
    Serial.write(altser.read());
  }
}
