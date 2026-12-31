#include <Arduino.h>
#include <string.h>
#include "bridge_config.h"
#include "sw900_display.h"

HardwareSerial ControllerToDisplayPort(2);
HardwareSerial DisplayToControllerPort(1);

struct CaptureStats { uint32_t bytes = 0; uint32_t chunks = 0; uint32_t candidateFrames = 0; };
static CaptureStats controllerToDisplayStats, displayToControllerStats;
static uint32_t lastReport = 0;

// Candidate SW900-family 14-byte recognizer. It checks only XOR(bytes 0..12)
// == byte 13. It does NOT establish Lithium II compatibility or decode fields.
class Sw900Candidate14Parser {
 public:
  bool push(uint8_t value, uint8_t out[14]) {
    if (count_ < 14) buffer_[count_++] = value;
    else { memmove(buffer_, buffer_ + 1, 13); buffer_[13] = value; }
    if (count_ != 14) return false;
    uint8_t checksum = 0;
    for (size_t i = 0; i < 13; ++i) checksum ^= buffer_[i];
    if (checksum != buffer_[13]) return false;
    memcpy(out, buffer_, 14);
    memmove(buffer_, buffer_ + 1, 13);
    count_ = 13; // retain overlap so adjacent frames can be found
    return true;
  }
 private:
  uint8_t buffer_[14] = {};
  size_t count_ = 0;
};
static Sw900Candidate14Parser controllerFrameParser;

static void printHex(const uint8_t *data, size_t length) {
  for (size_t i = 0; i < length; ++i) {
    if (data[i] < 0x10) Serial.print('0');
    Serial.print(data[i], HEX);
    if (i + 1 < length) Serial.print(' ');
  }
}

static void capturePort(HardwareSerial &port, const char *name,
                        CaptureStats &stats, bool inspectCandidate) {
  uint8_t buffer[BridgeConfig::MAX_BYTES_PER_REPORT];
  size_t count = 0;
  while (port.available() && count < sizeof(buffer)) {
    int value = port.read();
    if (value < 0) break;
    uint8_t b = static_cast<uint8_t>(value);
    buffer[count++] = b;
    if (inspectCandidate) {
      uint8_t frame[14];
      if (controllerFrameParser.push(b, frame)) {
        ++stats.candidateFrames;
        Serial.print(F("[SW900_CANDIDATE_14B_XOR] "));
        printHex(frame, sizeof(frame));
        Serial.println();
      }
    }
  }
  if (!count) return;
  stats.bytes += count;
  stats.chunks++;
  Serial.print('['); Serial.print(millis()); Serial.print(F(" ms] "));
  Serial.print(name); Serial.print(F(" bytes=")); Serial.print(count);
  Serial.print(F(" data=")); printHex(buffer, count); Serial.println();
}

void setup() {
  Serial.begin(BridgeConfig::CONSOLE_BAUD);
  delay(250);
  Serial.println();
  Serial.println(F("JSBull GDisplay - SW900-VA03 display-side UART capture"));
  Serial.print(F("Display serial: ")); Serial.println(Sw900Display::SERIAL);
  Serial.println(F("Family/manual reference: SW900-VA / Lithium II V6.03 (not packet-verified)"));
  Serial.println(F("TX DISABLED: passive receive only."));
  Serial.println(F("9600 8N1 and 14-byte XOR are candidate settings, not confirmed facts."));
  Serial.println(F("Measure signal voltage and add protection before wiring."));

  // Green = display RX: controller -> display.
  // Yellow = display TX: display -> controller.
  ControllerToDisplayPort.begin(BridgeConfig::CONTROLLER_BAUD, SERIAL_8N1,
                                BridgeConfig::CONTROLLER_RX_PIN, -1);
  DisplayToControllerPort.begin(BridgeConfig::DISPLAY_BAUD, SERIAL_8N1,
                                BridgeConfig::DISPLAY_RX_PIN, -1);
  Serial.print(F("CTRL_TO_DISPLAY_RX green line GPIO "));
  Serial.println(BridgeConfig::CONTROLLER_RX_PIN);
  Serial.print(F("DISPLAY_TO_CTRL_RX yellow line GPIO "));
  Serial.println(BridgeConfig::DISPLAY_RX_PIN);
}

void loop() {
  capturePort(ControllerToDisplayPort, "CTRL_TO_DISPLAY_RX", controllerToDisplayStats, true);
  capturePort(DisplayToControllerPort, "DISPLAY_TO_CTRL_RX", displayToControllerStats, false);
  const uint32_t now = millis();
  if (now - lastReport >= BridgeConfig::REPORT_INTERVAL_MS) lastReport = now;
  delay(1);
}
