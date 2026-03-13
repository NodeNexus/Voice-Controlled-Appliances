/*
 * Voice controlled appliances
 * A phone app turns speech into text and sends it over Bluetooth. This sketch
 * understands phrases such as "light on" or "turn everything off".
 */
#include <SoftwareSerial.h>
#include "voice_parser.h"

const byte RELAY_PINS[4] = {4, 5, 6, 7};
const byte RELAY_ON = LOW;          // most relay boards switch on a low signal. Use HIGH if yours does not.
const unsigned long QUIET_MS = 150;  // some apps send no line ending, so a pause ends the phrase

SoftwareSerial bluetooth(2, 3);  // RX from HC-05 TX, TX to HC-05 RX through a 1k/2k divider
char phrase[48];
byte length = 0;
unsigned long lastByte = 0;

void setRelay(byte device, bool on) {
  digitalWrite(RELAY_PINS[device], on ? RELAY_ON : !RELAY_ON);
}

void handlePhrase() {
  phrase[length] = '\0';
  length = 0;
  const VoiceCommand command = parseVoice(phrase);
  if (command.device == NOT_UNDERSTOOD) {
    bluetooth.println(F("Try: light on, fan off, all off"));
    return;
  }
  for (byte i = 0; i < 4; i++)
    if (command.device == ALL_DEVICES || command.device == i) setRelay(i, command.on);
  bluetooth.println(command.on ? F("Switched on") : F("Switched off"));
  Serial.println(phrase);
}

void setup() {
  Serial.begin(9600);
  bluetooth.begin(9600);
  for (byte i = 0; i < 4; i++) {
    setRelay(i, false);  // set the level first so the relays do not click on at start-up
    pinMode(RELAY_PINS[i], OUTPUT);
  }
}

void loop() {
  while (bluetooth.available()) {
    const char c = bluetooth.read();
    lastByte = millis();
    if (c == '\n' || c == '\r' || c == '#') {  // some apps wrap phrases as *phrase#
      if (length > 0) handlePhrase();
    } else if (length < sizeof(phrase) - 1) {
      phrase[length++] = c;
    }
  }
  if (length > 0 && millis() - lastByte > QUIET_MS) handlePhrase();
}
