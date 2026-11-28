
#include <math.h>
#include <Adafruit_NeoPixel.h>

// ==================================================
// HARDWARE
// ==================================================

const int thermistorPin = 29;
const int ledPin = 16;

Adafruit_NeoPixel led(1, ledPin, NEO_RGB + NEO_KHZ800);

// ==================================================
// NTC SETTINGS
// ==================================================

const float seriesResistor = 10000.0;
const float nominalResistance = 10000.0;
const float nominalTemp = 25.0;
const float bCoefficient = 3950.0;

// ==================================================
// TEMPERATURE LIMITS
// ==================================================

const float warningTemperature = 40.0;
const float minValidTemperature = 0.0;
const float maxValidTemperature = 100.0;

// ==================================================
// INSTABILITY DETECTION
// ==================================================

const float maxTemperatureChange = 1.5;

const int unstableReadingsRequired = 2;
const int stableReadingsRequired = 3;

float previousTemperature = 0.0;

bool previousTemperatureValid = false;
bool sensorUnstable = false;

int unstableCounter = 0;
int stableCounter = 0;

// ==================================================
// LED COLORS
// ==================================================

const uint32_t COLOR_BLUE =
  led.Color(0, 0, 255);

const uint32_t COLOR_GREEN =
  led.Color(0, 255, 0);

const uint32_t COLOR_ORANGE =
  led.Color(255, 70, 0);

const uint32_t COLOR_RED =
  led.Color(255, 0, 0);

const uint32_t COLOR_PURPLE =
  led.Color(128, 0, 255);

// ==================================================
// LED CONTROL
// ==================================================

void setLed(uint32_t color) {
  led.setPixelColor(0, color);
  led.show();
}

// ==================================================
// SENSOR ERROR
// ==================================================

void sensorError() {

  setLed(COLOR_RED);

  sensorUnstable = false;
  previousTemperatureValid = false;

  unstableCounter = 0;
  stableCounter = 0;

  // Emergency value for Fan Control
  Serial.println("{\"temp2\":100.0}");
}

// ==================================================
// SETUP
// ==================================================

void setup() {

  Serial.begin(9600);

  analogReadResolution(12);

  led.begin();

  // Original brightness – unchanged
  led.setBrightness(40);

  // Startup indication
  setLed(COLOR_BLUE);

  delay(1000);
}

// ==================================================
// MAIN LOOP
// ==================================================

void loop() {

  // ----------------------------------------------
  // ADC measurement – average of 20 readings
  // ----------------------------------------------

  float average = 0;

  for (int i = 0; i < 20; i++) {
    average += analogRead(thermistorPin);
    delay(10);
  }

  average /= 20.0;

  // ----------------------------------------------
  // ADC range validation
  // ----------------------------------------------

  if (average <= 2 || average >= 4093) {
    sensorError();
    delay(1000);
    return;
  }

  // ----------------------------------------------
  // Calculate NTC resistance
  // ----------------------------------------------

  float resistance =
    seriesResistor * (4095.0 / average - 1.0);

  // ----------------------------------------------
  // Calculate temperature – Beta equation
  // ----------------------------------------------

  float steinhart = resistance / nominalResistance;

  steinhart = log(steinhart);
  steinhart /= bCoefficient;
  steinhart += 1.0 / (nominalTemp + 273.15);
  steinhart = 1.0 / steinhart;

  float temperature = steinhart - 273.15;

  // ----------------------------------------------
  // Temperature validation
  // ----------------------------------------------

  if (
    isnan(temperature) ||
    isinf(temperature) ||
    temperature < minValidTemperature ||
    temperature > maxValidTemperature
  ) {
    sensorError();
    delay(1000);
    return;
  }

  // ----------------------------------------------
  // Instability detection
  // ----------------------------------------------

  if (previousTemperatureValid) {

    float temperatureChange =
      fabs(temperature - previousTemperature);

    if (temperatureChange > maxTemperatureChange) {

      unstableCounter++;
      stableCounter = 0;

      if (unstableCounter >= unstableReadingsRequired) {
        sensorUnstable = true;
      }

    } else {

      unstableCounter = 0;

      if (sensorUnstable) {

        stableCounter++;

        if (stableCounter >= stableReadingsRequired) {
          sensorUnstable = false;
          stableCounter = 0;
        }

      } else {
        stableCounter = 0;
      }
    }
  }

  previousTemperature = temperature;
  previousTemperatureValid = true;

  // ----------------------------------------------
  // LED status – priority order
  // ----------------------------------------------

  if (sensorUnstable) {

    setLed(COLOR_PURPLE);

  } else if (temperature > warningTemperature) {

    setLed(COLOR_ORANGE);

  } else {

    setLed(COLOR_GREEN);
  }

  // ----------------------------------------------
  // Fan Control – CustomLoop JSON protocol
  // ----------------------------------------------

  Serial.print("{\"temp2\":");
  Serial.print(temperature, 2);
  Serial.println("}");

  delay(1000);
}
