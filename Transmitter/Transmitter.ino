/*
 * Project  : ESP32-Based Wireless RC Car
 * Firmware : Transmitter
 * Author   : Sunil Huddar
 * Platform : ESP32 / Arduino IDE
 * Modules  : NRF24L01
 * Purpose  : Joystick sampling, calibration and wireless command transmission.
 */

#include <SPI.h>
#include <RF24.h>

// NRF24
#define CE_PIN          4
#define CSN_PIN         5

RF24 radio(CE_PIN, CSN_PIN);
const byte address[6] = "NODE1";

// JOYSTICK
#define JOY_X           34
#define JOY_Y           35
#define JOY_SW          32

// SETTINGS
#define MAX_SPEED       250
#define DEADZONE        500
#define TX_INTERVAL     10

#define INVERT_X        false
#define INVERT_Y        false

struct __attribute__((packed)) ControlData {
  int16_t throttle;
  int16_t steering;
  uint8_t button;
  uint32_t counter;
};

ControlData txData;

int centerX = 2048;
int centerY = 2048;

uint32_t packetCounter = 0;
unsigned long lastSend = 0;
unsigned long lastPrint = 0;

// ============================================================
// READ AVERAGE ADC
// ============================================================
int readAxis(int pin) {
  long total = 0;

  for (int i = 0; i < 8; i++) {
    total += analogRead(pin);
  }

  return total / 8;
}

// ============================================================
// JOYSTICK CALIBRATION
// ============================================================
void calibrateJoystick() {
  Serial.println("Keep joystick at CENTER...");

  delay(1500);

  long sumX = 0;
  long sumY = 0;

  for (int i = 0; i < 100; i++) {
    sumX += readAxis(JOY_X);
    sumY += readAxis(JOY_Y);
    delay(5);
  }

  centerX = sumX / 100;
  centerY = sumY / 100;

  Serial.print("Center X: ");
  Serial.println(centerX);

  Serial.print("Center Y: ");
  Serial.println(centerY);
}

// ============================================================
// NORMALIZE JOYSTICK
// ============================================================
int normalizeAxis(int raw, int center, bool invert) {
  int value = raw - center;

  if (invert) {
    value = -value;
  }

  if (abs(value) < DEADZONE) {
    return 0;
  }

  int result;

  if (value > 0) {
    result = map(value, DEADZONE, 4095 - center,
                 0, MAX_SPEED);
  } else {
    result = map(value, -DEADZONE, -center,
                 0, -MAX_SPEED);
  }

  return constrain(result, -MAX_SPEED, MAX_SPEED);
}

// ============================================================
// SETUP
// ============================================================
void setup() {
  Serial.begin(115200);

  analogReadResolution(12);

  pinMode(JOY_SW, INPUT_PULLUP);

  calibrateJoystick();

  SPI.begin(18, 19, 23, CSN_PIN);

  if (!radio.begin()) {
    Serial.println("NRF24 ERROR!");
    while (true) delay(100);
  }

  radio.setChannel(76);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_MIN);
  radio.setCRCLength(RF24_CRC_16);
  radio.setAutoAck(false);

  radio.openWritingPipe(address);
  radio.stopListening();

  Serial.println("TRANSMITTER READY");
}

// ============================================================
// MAIN LOOP
// ============================================================
void loop() {
  if (millis() - lastSend >= TX_INTERVAL) {
    lastSend = millis();

    int rawX = readAxis(JOY_X);
    int rawY = readAxis(JOY_Y);

    // X AXIS = LEFT / RIGHT
    int steering = normalizeAxis(
      rawX, centerX, INVERT_X
    );

    // Y AXIS = FORWARD / REVERSE
    int throttle = normalizeAxis(
      rawY, centerY, INVERT_Y
    );

    txData.throttle = throttle;
    txData.steering = steering;

    txData.button = (digitalRead(JOY_SW) == LOW);
    txData.counter = packetCounter++;

    if (txData.button) {
      txData.throttle = 0;
      txData.steering = 0;
    }

    radio.write(&txData, sizeof(txData));

    if (millis() - lastPrint >= 150) {
      lastPrint = millis();

      Serial.print("Throttle: ");
      Serial.print(txData.throttle);

      Serial.print(" | Steering: ");
      Serial.print(txData.steering);

      Serial.print(" | Button: ");
      Serial.println(txData.button);
    }
  }
}
