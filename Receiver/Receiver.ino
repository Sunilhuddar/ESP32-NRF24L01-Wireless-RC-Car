/*
 * Project  : ESP32-Based Wireless RC Car
 * Firmware : Receiver
 * Author   : Sunil Huddar
 * Platform : ESP32 / Arduino IDE
 * Modules  : NRF24L01 and L298N
 * Purpose  : Wireless command reception, L298N motor control and signal-loss failsafe.
 */

#include <SPI.h>
#include <RF24.h>

// ============================================================
// NRF24 CONNECTIONS
// ============================================================
#define CE_PIN          4
#define CSN_PIN         5

RF24 radio(CE_PIN, CSN_PIN);
const byte address[6] = "NODE1";

// ============================================================
// L298N CONNECTIONS
// ============================================================

// LEFT MOTORS - OUT1 / OUT2
#define ENA             25
#define IN1             26
#define IN2             27

// RIGHT MOTORS - OUT3 / OUT4
#define ENB             32
#define IN3             33
#define IN4             14

// ============================================================
// SETTINGS
// ============================================================
#define MAX_SPEED       250
#define DEADZONE        40
#define FAILSAFE_TIME   200

// ============================================================
// RADIO DATA
// MUST MATCH TRANSMITTER
// ============================================================
struct __attribute__((packed)) ControlData {
  int16_t throttle;
  int16_t steering;
  uint8_t button;
  uint32_t counter;
};

ControlData rxData = {0, 0, 0, 0};

int leftMotorSpeed = 0;
int rightMotorSpeed = 0;

unsigned long lastPacketTime = 0;
unsigned long lastPrintTime = 0;

// ============================================================
// STOP ALL MOTORS
// ============================================================
void stopMotors() {
  digitalWrite(ENA, LOW);
  digitalWrite(ENB, LOW);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  leftMotorSpeed = 0;
  rightMotorSpeed = 0;
}

// ============================================================
// LEFT MOTOR CONTROL
// ============================================================
void setLeftMotor(int direction) {
  if (direction > 0) {
    // LEFT FORWARD
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else if (direction < 0) {
    // LEFT REVERSE
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }
}

// ============================================================
// RIGHT MOTOR CONTROL
// ============================================================
void setRightMotor(int direction) {
  if (direction > 0) {
    // RIGHT FORWARD
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else if (direction < 0) {
    // RIGHT REVERSE
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
}

// ============================================================
// JOYSTICK CONTROL
// ============================================================
void controlMotors(int throttle, int steering) {
  // BUTTON PRESSED = STOP
  if (rxData.button == 1) {
    stopMotors();
    return;
  }

  throttle = constrain(throttle, -MAX_SPEED, MAX_SPEED);
  steering = constrain(steering, -MAX_SPEED, MAX_SPEED);

  // JOYSTICK CENTER = STOP
  if (abs(throttle) <= DEADZONE &&
      abs(steering) <= DEADZONE) {
    stopMotors();
    return;
  }

  int left = 0;
  int right = 0;

  // ============================================================
  // STRAIGHT FORWARD
  // ============================================================
  if (throttle > DEADZONE &&
      abs(steering) <= DEADZONE) {
    left = MAX_SPEED;
    right = MAX_SPEED;
  }

  // ============================================================
  // STRAIGHT REVERSE
  // ============================================================
  else if (throttle < -DEADZONE &&
           abs(steering) <= DEADZONE) {
    left = -MAX_SPEED;
    right = -MAX_SPEED;
  }

  // ============================================================
  // LEFT TURN
  // ============================================================
  else if (steering > DEADZONE &&
           abs(throttle) <= DEADZONE) {
    left = MAX_SPEED;
    right = -MAX_SPEED;
  }

  // ============================================================
  // RIGHT TURN
  // ============================================================
  else if (steering < -DEADZONE &&
           abs(throttle) <= DEADZONE) {
    left = -MAX_SPEED;
    right = MAX_SPEED;
  }

  // ============================================================
  // DIAGONAL MOVEMENT
  // ============================================================
  else {
    left = throttle + steering;
    right = throttle - steering;

    int maximum = max(abs(left), abs(right));

    if (maximum > MAX_SPEED) {
      left = (left * MAX_SPEED) / maximum;
      right = (right * MAX_SPEED) / maximum;
    }
  }

  // APPLY MOTOR COMMANDS
  leftMotorSpeed = left;
  rightMotorSpeed = right;

  setLeftMotor(left);
  setRightMotor(right);

  // ENABLE DRIVER
  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);
}

// ============================================================
// SETUP
// ============================================================
void setup() {
  Serial.begin(115200);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();

  SPI.begin(18, 19, 23, CSN_PIN);

  if (!radio.begin()) {
    Serial.println("NRF24 INITIALIZATION FAILED!");

    while (true) {
      stopMotors();
      delay(100);
    }
  }

  radio.setChannel(76);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_MIN);
  radio.setCRCLength(RF24_CRC_16);
  radio.setAutoAck(false);

  radio.openReadingPipe(1, address);
  radio.startListening();

  lastPacketTime = millis();

  Serial.println("RC CAR RECEIVER READY");
}

// ============================================================
// MAIN LOOP
// ============================================================
void loop() {
  while (radio.available()) {
    radio.read(&rxData, sizeof(rxData));

    lastPacketTime = millis();

    controlMotors(
      rxData.throttle,
      rxData.steering
    );
  }

  // NRF24 FAILSAFE
  if (millis() - lastPacketTime > FAILSAFE_TIME) {
    stopMotors();
  }

  // SERIAL MONITOR
  if (millis() - lastPrintTime >= 200) {
    lastPrintTime = millis();

    Serial.print("Throttle: ");
    Serial.print(rxData.throttle);

    Serial.print(" | Steering: ");
    Serial.print(rxData.steering);

    Serial.print(" | Left: ");
    Serial.print(leftMotorSpeed);

    Serial.print(" | Right: ");
    Serial.println(rightMotorSpeed);
  }
}
