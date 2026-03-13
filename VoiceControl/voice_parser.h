// Turns recognised speech such as "turn on the light" into a command.
// No Arduino code in here, so the same file is tested on a computer.
#pragma once
#include <ctype.h>
#include <stdint.h>
#include <string.h>

constexpr int8_t ALL_DEVICES = -1, NOT_UNDERSTOOD = -2;

struct VoiceCommand {
  int8_t device;  // 0-3, ALL_DEVICES or NOT_UNDERSTOOD
  bool on;
};

struct DeviceWord {
  const char *word;
  int8_t device;
};
// Change these to match what is plugged in.
const DeviceWord DEVICE_WORDS[] = {
  {"light", 0}, {"lights", 0}, {"lamp", 0}, {"one", 0}, {"1", 0},
  {"fan", 1}, {"two", 1}, {"2", 1},
  {"tv", 2}, {"television", 2}, {"three", 2}, {"3", 2},
  {"socket", 3}, {"plug", 3}, {"four", 3}, {"4", 3},
  {"all", ALL_DEVICES}, {"everything", ALL_DEVICES},
};

// Whole words only: "a", "b", "c" and "d" inside normal speech must not switch anything.
inline VoiceCommand parseVoice(const char *text) {
  const VoiceCommand unknown = {NOT_UNDERSTOOD, false};
  char word[16];
  uint8_t length = 0, letters = 0;
  char onlyLetter = 0;
  int8_t device = NOT_UNDERSTOOD, state = -1;

  for (const char *p = text;; p++) {
    const char c = *p;
    if (isalnum((unsigned char)c)) {
      letters++;
      onlyLetter = c;
      if (length < sizeof(word) - 1) word[length++] = tolower((unsigned char)c);
      continue;
    }
    word[length] = '\0';
    if (length > 0) {
      if (strcmp(word, "on") == 0) state = 1;
      else if (strcmp(word, "off") == 0) state = 0;
      for (const DeviceWord &entry : DEVICE_WORDS)
        if (strcmp(word, entry.word) == 0) device = entry.device;
    }
    length = 0;
    if (c == '\0') break;
  }

  // A single letter on its own is a button press: A-D switch on, a-d switch off.
  if (letters == 1 && onlyLetter >= 'A' && onlyLetter <= 'D') return {(int8_t)(onlyLetter - 'A'), true};
  if (letters == 1 && onlyLetter >= 'a' && onlyLetter <= 'd') return {(int8_t)(onlyLetter - 'a'), false};
  if (device == NOT_UNDERSTOOD || state < 0) return unknown;
  return {device, state == 1};
}
