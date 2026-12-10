#define DIR_PIN 2
#define STEP_PIN 3

// Number of steps for one revolution (depends on motor step angle)
const int stepsPerRevolution = 2000; // Typically 1.8°/step motor

void setup() {
  pinMode(DIR_PIN, OUTPUT);
  pinMode(STEP_PIN, OUTPUT);
}

void loop() {
  // Rotate clockwise
  rotateStepper(stepsPerRevolution, 2000);  // 200 steps, 2000 µs per step

  delay(500); // Pause

  // Rotate counter-clockwise
  digitalWrite(DIR_PIN, LOW);
  rotateStepper(stepsPerRevolution, 2000);

  delay(500); // Pause
}

void rotateStepper(int steps, int speedMicros) {
  digitalWrite(DIR_PIN, HIGH); // Set direction before calling if needed
  for (int i = 0; i < steps; i++) {
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(speedMicros / 2); // Half time high
    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(speedMicros / 2); // Half time low
  }
}
