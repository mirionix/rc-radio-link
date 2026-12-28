// RC radio link: transmitter
// Arduino Nano + joystick + nRF24L01
#include <SPI.h>
#include <RF24.h>

const uint8_t PIN_CE = 9, PIN_CSN = 10;
const uint8_t PIN_X = A0, PIN_Y = A1, PIN_BTN = 2;
const uint8_t RADIO_CHANNEL = 100;          // must match the receiver
const byte ADDRESS[6] = "RCL01";            // must match the receiver
const int DEADBAND = 12;                    // ignores small stick noise

struct Packet {
  int16_t x;        // -500..500
  int16_t y;        // -500..500
  uint8_t button;   // 1 = pressed
};

RF24 radio(PIN_CE, PIN_CSN);
int centerX = 512, centerY = 512;

int readCenter(uint8_t pin) {
  long sum = 0;
  for (int i = 0; i < 64; i++) { sum += analogRead(pin); delay(2); }
  return sum / 64;
}

int16_t readAxis(uint8_t pin, int center) {
  int d = analogRead(pin) - center;
  if (abs(d) < DEADBAND) return 0;
  long range = d > 0 ? 1023 - center : center;
  return constrain((long)d * 500 / max(range, 1L), -500, 500);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BTN, INPUT_PULLUP);
  // Do not touch the stick while the board starts.
  centerX = readCenter(PIN_X);
  centerY = readCenter(PIN_Y);

  if (!radio.begin()) {
    Serial.println(F("nRF24L01 not found, check the wiring"));
    while (true) {}
  }
  radio.setChannel(RADIO_CHANNEL);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.setAutoAck(false);
  radio.openWritingPipe(ADDRESS);
  radio.stopListening();
}

void loop() {
  static uint32_t last = 0;
  if (millis() - last < 20) return;         // 50 packets per second
  last = millis();

  Packet p;
  p.x = readAxis(PIN_X, centerX);
  p.y = readAxis(PIN_Y, centerY);
  p.button = digitalRead(PIN_BTN) == LOW;
  radio.write(&p, sizeof(p));
}
