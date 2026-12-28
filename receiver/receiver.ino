// RC radio link: receiver
// Arduino Nano + nRF24L01 + two servos
#include <SPI.h>
#include <RF24.h>
#include <Servo.h>

const uint8_t PIN_CE = 9, PIN_CSN = 10;
const uint8_t PIN_SERVO_X = 5, PIN_SERVO_Y = 6;
const uint8_t RADIO_CHANNEL = 100;          // must match the transmitter
const byte ADDRESS[6] = "RCL01";            // must match the transmitter
const uint32_t FAILSAFE_MS = 500;

struct Packet {
  int16_t x;
  int16_t y;
  uint8_t button;
};

RF24 radio(PIN_CE, PIN_CSN);
Servo servoX, servoY;
uint32_t lastPacket = 0;

void center() {
  servoX.writeMicroseconds(1500);
  servoY.writeMicroseconds(1500);
}

void setup() {
  Serial.begin(115200);
  servoX.attach(PIN_SERVO_X);
  servoY.attach(PIN_SERVO_Y);
  center();

  if (!radio.begin()) {
    Serial.println(F("nRF24L01 not found, check the wiring"));
    while (true) {}
  }
  radio.setChannel(RADIO_CHANNEL);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.setAutoAck(false);
  radio.openReadingPipe(1, ADDRESS);
  radio.startListening();
}

void loop() {
  if (radio.available()) {
    Packet p;
    radio.read(&p, sizeof(p));
    lastPacket = millis();
    servoX.writeMicroseconds(1500 + constrain(p.x, -500, 500));
    servoY.writeMicroseconds(1500 + constrain(p.y, -500, 500));
  }
  // Signal lost: return both servos to the center.
  if (millis() - lastPacket > FAILSAFE_MS) center();
}
