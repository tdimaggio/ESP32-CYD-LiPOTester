#include <ADS1X15.h>
#include <TFT_eSPI.h>
#include <Wire.h>

namespace {
constexpr uint8_t kSdaPin = 27;
constexpr uint8_t kSclPin = 22;
constexpr uint8_t kAds1115Address = 0x48;
constexpr int8_t kTftBacklightPin = 21;
constexpr unsigned long kReadIntervalMs = 500;

ADS1115 ads1115(kAds1115Address, &Wire);
TFT_eSPI tft;
bool ads1115Ready = false;
unsigned long lastReadMs = 0;

bool scanI2cBus() {
  bool expectedAddressFound = false;

  Serial.println("Scanning valid I2C addresses (0x01 through 0x7E)...");
  for (uint8_t address = 1; address < 127; ++address) {
    Wire.beginTransmission(address);
    const uint8_t error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("Discovered I2C device at 0x");
      if (address < 0x10) {
        Serial.print('0');
      }
      Serial.println(address, HEX);
      if (address == kAds1115Address) {
        expectedAddressFound = true;
      }
    } else if (error == 4) {
      Serial.print("Unknown I2C error at 0x");
      if (address < 0x10) {
        Serial.print('0');
      }
      Serial.println(address, HEX);
    }
  }

  if (expectedAddressFound) {
    Serial.println("ADS1115 address 0x48 was found.");
  } else {
    Serial.println("ADS1115 address 0x48 was NOT found.");
  }

  return expectedAddressFound;
}

void drawDiagnosticScreen(bool found) {
  tft.fillScreen(TFT_BLACK);
  tft.setTextWrap(false);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(20, 20);
  tft.println("ADS1115 Test");

  tft.setTextColor(found ? TFT_GREEN : TFT_RED, TFT_BLACK);
  tft.setCursor(20, 65);
  tft.println(found ? "ADS1115 0x48 FOUND" : "ADS1115 0x48 NOT FOUND");
}

void drawAdcRawReadings(const int16_t rawCounts[4]) {
  constexpr int16_t kRowX = 20;
  constexpr int16_t kRowWidth = 280;
  constexpr int16_t kRowHeight = 22;
  constexpr int16_t kFirstRowY = 110;
  constexpr int16_t kRowSpacing = 30;

  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  for (uint8_t channel = 0; channel < 4; ++channel) {
    const int16_t rowY = kFirstRowY + channel * kRowSpacing;
    tft.fillRect(kRowX, rowY, kRowWidth, kRowHeight, TFT_BLACK);
    tft.setCursor(kRowX, rowY);
    tft.print('A');
    tft.print(channel);
    tft.print(" raw: ");
    tft.print(rawCounts[channel]);
  }
}

void printAdcPinReadings() {
  int16_t rawCounts[4];
  float adcPinVoltages[4];

  Serial.println("ADS1115 ADC-pin voltages (not battery voltages):");
  for (uint8_t channel = 0; channel < 4; ++channel) {
    rawCounts[channel] = ads1115.readADC(channel);
    adcPinVoltages[channel] = ads1115.toVoltage(rawCounts[channel]);

    Serial.print("  A");
    Serial.print(channel);
    Serial.print(": raw=");
    Serial.print(rawCounts[channel]);
    Serial.print(", ADC-pin voltage=");
    Serial.print(adcPinVoltages[channel], 6);
    Serial.println(" V");
  }

  drawAdcRawReadings(rawCounts);
}
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println();
  Serial.println("ADS1115 safe bring-up starting.");

  pinMode(kTftBacklightPin, OUTPUT);
  digitalWrite(kTftBacklightPin, HIGH);
  tft.init();
  tft.setRotation(1);
  Serial.printf("TFT size: %d x %d\n", tft.width(), tft.height());
  Serial.println("ILI9341_2 display initialized with TFT_eSPI.");

  Wire.begin(kSdaPin, kSclPin);
  const bool expectedAddressFound = scanI2cBus();

  if (expectedAddressFound) {
    ads1115Ready = ads1115.begin();
  }

  if (ads1115Ready) {
    Serial.println("ADS1115 initialized at 0x48.");
  } else {
    Serial.println("ADS1115 is unavailable; ADC reads are disabled.");
  }
  drawDiagnosticScreen(ads1115Ready);
}

void loop() {
  const unsigned long now = millis();
  if (now - lastReadMs < kReadIntervalMs) {
    return;
  }
  lastReadMs = now;

  if (ads1115Ready) {
    printAdcPinReadings();
  } else {
    Serial.println("No ADS1115 readings: address 0x48 is unavailable.");
  }
}
