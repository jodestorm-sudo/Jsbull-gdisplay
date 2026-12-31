#include <Arduino.h>
#include <string.h>
#include "bridge_config.h"
#include "sw900_display.h"

HardwareSerial ControllerToDisplayPort(2);
HardwareSerial DisplayToControllerPort(1);

struct CaptureStats {
  uint32_t bytes = 0;
  uint32_t chunks = 0;
  uint32_t xor14Candidates = 0;
  uint32_t xor20Candidates = 0;
};
static CaptureStats controllerToDisplayStats, displayToControllerStats;

// Sliding XOR frame probe. This is deliberately a diagnostic only: a matching
// length/checksum is not proof of protocol identity or correct byte alignment.
template <size_t FrameLength>
class XorFrameProbe {
 public:
  bool push(uint8_t value, uint8_t out[FrameLength]) {
    if (count_ < FrameLength) {
      buffer_[count_++] = value;
    } else {
      memmove(buffer_, buffer_ + 1, FrameLength - 1);
      buffer_[FrameLength - 1] = value;
    }
    if (count_ != FrameLength) return false;

    uint8_t checksum = 0;
    for (size_t i = 0; i < FrameLength - 1; ++i) checksum ^= buffer_[i];
    if (checksum != buffer_[FrameLength - 1]) return false;

    memcpy(out, buffer_, FrameLength);
    // Keep the final FrameLength-1 bytes to find back-to-back frames.
    memmove(buffer_, buffer_ + 1, FrameLength - 1);
    count_ = FrameLength - 1;
    return true;
  }

 private:
  uint8_t buffer_[FrameLength] = {};
  size_t count_ = 0;
};

static XorFrameProbe<14> controller14Probe;
static XorFrameProbe<20> display20Probe;

static void printHex(const uint8_t *data, size_t length) {
  for (size_t i = 0; i < length; ++i) {
    if (data[i] < 0x10) Serial.print('0');
    Serial.print(data[i], HEX);
    if (i + 1 < length) Serial.print(' ');
  }
}

static void capturePort(HardwareSerial &port, const char *name,
                        CaptureStats &stats, bool probe14, bool probe20) {
  uint8_t buffer[BridgeConfig::MAX_BYTES_PER_REPORT];
  size_t count = 0;

  while (port.available() && count < sizeof(buffer)) {
    const int value = port.read();
    if (value < 0) break;
    const uint8_t byteValue = static_cast<uint8_t>(value);
    buffer[count++] = byteValue;

    uint8_t frame14[14];
    uint8_t frame20[20];
    if (probe14 && controller14Probe.push(byteValue, frame14)) {
      ++stats.xor14Candidates;
      Serial.print(F("[CANDIDATE_14B_XOR "));
      Serial.print(name);
      Serial.print(F("] "));
      printHex(frame14, sizeof(frame14));
      Serial.println();
    }
    if (probe20 && display20Probe.push(byteValue, frame20)) {
      ++stats.xor20Candidates;
      Serial.print(F("[CANDIDATE_20B_XOR "));
      Serial.print(name);
      Serial.print(F("] "));
      printHex(frame20, sizeof(frame20));
      Serial.println();
    }
  }

  if (!count) return;
  stats.bytes += count;
  ++stats.chunks;
  Serial.print('[');
  Serial.print(millis());
  Serial.print(F(" ms] "));
  Serial.print(name);
  Serial.print(F(" bytes="));
  Serial.print(count);
  Serial.print(F(" data="));
  printHex(buffer, count);
  Serial.println();
}

void setup() {
  Serial.begin(BridgeConfig::CONSOLE_BAUD);
  delay(250);
  Serial.println();
  Serial.println(F("JSBull GDisplay - SW900-VA03 passive UART capture"));
  Serial.print(F("Display model: "));
  Serial.println(Sw900Display::MODEL);
  Serial.print(F("Display serial: "));
  Serial.println(Sw900Display::SERIAL);
  Serial.println(F("SW900-VA / Lithium II is a family/manual reference, not packet-verified."));
  Serial.println(F("RX ONLY: firmware does not transmit on either UART."));
  Serial.println(F("9600 8N1 and XOR frame lengths are diagnostic candidates only."));
  Serial.println(F("Use a protected interface; never connect display VCC/K to ESP32 GPIO."));

  // Green = display RX: controller -> display.
  // Yellow = display TX: display -> controller.
  ControllerToDisplayPort.begin(BridgeConfig::CONTROLLER_BAUD, SERIAL_8N1,
                                BridgeConfig::CONTROLLER_RX_PIN, -1);
  DisplayToControllerPort.begin(BridgeConfig::DISPLAY_BAUD, SERIAL_8N1,
                                BridgeConfig::DISPLAY_RX_PIN, -1);

  Serial.print(F("CTRL_TO_DISPLAY_RX (green) GPIO "));
  Serial.println(BridgeConfig::CONTROLLER_RX_PIN);
  Serial.print(F("DISPLAY_TO_CTRL_RX (yellow) GPIO "));
  Serial.println(BridgeConfig::DISPLAY_RX_PIN);
}

void loop() {
  // The 14-byte probe is based on public SW900/No.2-family observations.
  // The 20-byte probe is based on the EBiCS No.2 display-to-controller frame.
  // Neither match proves that this particular Lithium II display uses No.2.
  capturePort(ControllerToDisplayPort, "CTRL_TO_DISPLAY_RX",
              controllerToDisplayStats, true, false);
  capturePort(DisplayToControllerPort, "DISPLAY_TO_CTRL_RX",
              displayToControllerStats, false, true);
  delay(1);
}
