#include <cstdio>
#include "../VoiceControl/voice_parser.h"

static int failures = 0;
static void expect(const char *text, int device, bool on) {
  const VoiceCommand got = parseVoice(text);
  if (got.device != device || (device != NOT_UNDERSTOOD && got.on != on)) {
    failures++;
    std::printf("FAILED: \"%s\" gave device %d %s\n", text, got.device, got.on ? "on" : "off");
  }
}

int main() {
  expect("Light On", 0, true);
  expect("Fan Off", 1, false);
  expect("*turn on the light#", 0, true);
  expect("please switch off the television", 2, false);
  expect("ALL OFF", ALL_DEVICES, false);
  expect("socket on\r\n", 3, true);
  expect("A", 0, true);
  expect("d", 3, false);
  expect(" B \n", 1, true);
  // The first version acted on the letters a, b, c and d inside any sentence.
  expect("a bad cab", NOT_UNDERSTOOD, false);
  expect("light", NOT_UNDERSTOOD, false);
  expect("turn on", NOT_UNDERSTOOD, false);
  expect("lightning on", NOT_UNDERSTOOD, false);
  expect("", NOT_UNDERSTOOD, false);
  expect("averyveryverylongwordindeed light on", 0, true);
  std::printf(failures ? "%d checks failed\n" : "All phrase checks passed\n", failures);
  return failures ? 1 : 0;
}
