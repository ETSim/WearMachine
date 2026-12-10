// WearMachine: reciprocating abrasion rig controller.
//
// Drives one stepper motor through any STEP/DIR driver (A4988, DRV8825, TMC2208,
// TB6600, DM542...). The carriage goes back and forth over the sandpaper at a set
// speed until it has slid a set distance, then stops back at its start position.
//
// Wiring (same pins as firmware/original/sketch_jun17a.ino):
//   Arduino D3  -> driver STEP (or PUL+)
//   Arduino D2  -> driver DIR  (or DIR+)
//   Arduino GND -> driver GND  (or PUL- and DIR-)
//   Motor supply -> driver VMOT/V+ and GND (voltage from your driver's datasheet)
//   Motor coils  -> driver A+/A- and B+/B-
//
// Use: open the Serial Monitor at 115200 baud, line ending "Newline", then type
//   run 150        slide 150 mm (counted on every pass, both directions)
//   speed 10       set the sliding speed in mm/s (default 10)
//   stroke 100     set the length of one pass in mm
//   status         print the settings and what a run would take
// Any character typed during a run stops the motor.

// ---- Pins ------------------------------------------------------------------
const int DIR_PIN = 2;
const int STEP_PIN = 3;

// ---- Mechanics: set these to match your build -------------------------------
// Driver pulses for one motor turn. A 1.8 deg motor is 200 full steps per turn,
// times the microstepping set on the driver. The original sketch used 2000.
const float PULSES_PER_REV = 2000.0;
// Carriage travel for one motor turn, in mm. For a T8 lead screw this is the
// lead: 8 mm on the common 4-start T8x8, 2 mm on a T8x2. Check yours.
const float LEAD_MM = 8.0;

// ---- Test settings (can be changed over Serial) ------------------------------
float speedMmS = 10.0;   // sliding speed, mm/s
float strokeMm = 100.0;  // length of one pass, mm

const float STEPS_PER_MM = PULSES_PER_REV / LEAD_MM;

unsigned long stepPeriodUs() {
  return (unsigned long)(1000000.0 / (speedMmS * STEPS_PER_MM));
}

// A run is made of full round trips (out and back, 2 x stroke each) plus, if
// the distance is not a multiple of 2 x stroke, one shorter round trip for the
// rest. The carriage always ends where it started and slides exactly the
// requested distance.
unsigned long fullTrips(float distanceMm) {
  return (unsigned long)(distanceMm / (2.0 * strokeMm));
}

float restMm(float distanceMm) {
  return distanceMm - fullTrips(distanceMm) * 2.0 * strokeMm;
}

void printStatus(float distanceMm) {
  Serial.print(F("speed "));        Serial.print(speedMmS);  Serial.println(F(" mm/s"));
  Serial.print(F("stroke "));       Serial.print(strokeMm);  Serial.println(F(" mm"));
  Serial.print(F("steps/mm "));     Serial.println(STEPS_PER_MM);
  Serial.print(F("step period "));  Serial.print(stepPeriodUs()); Serial.println(F(" us"));
  if (distanceMm > 0) {
    Serial.print(F("round trips "));  Serial.print(fullTrips(distanceMm));
    Serial.print(F(" + last one of ")); Serial.print(restMm(distanceMm)); Serial.println(F(" mm"));
    Serial.print(F("sliding distance ")); Serial.print(distanceMm); Serial.println(F(" mm"));
    Serial.print(F("time "));       Serial.print(distanceMm / speedMmS); Serial.println(F(" s"));
  }
}

// Moves the carriage lengthMm in one direction. Returns false if it was
// stopped from the Serial Monitor.
bool movePass(bool forward, float lengthMm) {
  digitalWrite(DIR_PIN, forward ? HIGH : LOW);
  delayMicroseconds(10);
  unsigned long steps = (unsigned long)(lengthMm * STEPS_PER_MM + 0.5);
  unsigned long half = stepPeriodUs() / 2;  // delayMicroseconds is exact up to ~16000 us
  for (unsigned long i = 0; i < steps; i++) {
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(half);
    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(half);
    if ((i & 255) == 0 && Serial.available()) return false;
  }
  return true;
}

void runTest(float distanceMm) {
  printStatus(distanceMm);
  Serial.println(F("running, type any key to stop"));
  unsigned long start = millis();
  unsigned long trips = fullTrips(distanceMm);
  float rest = restMm(distanceMm) / 2.0;
  float slid = 0;
  for (unsigned long t = 0; t <= trips; t++) {
    float len = (t < trips) ? strokeMm : rest;
    if (len <= 0) break;
    for (int dir = 0; dir < 2; dir++) {
      if (!movePass(dir == 0, len)) {
        while (Serial.available()) Serial.read();
        Serial.print(F("stopped after about ")); Serial.print(slid); Serial.println(F(" mm"));
        return;
      }
      slid += len;
    }
  }
  Serial.print(F("done: ")); Serial.print(slid);
  Serial.print(F(" mm in ")); Serial.print((millis() - start) / 1000.0); Serial.println(F(" s"));
}

void setup() {
  pinMode(DIR_PIN, OUTPUT);
  pinMode(STEP_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println(F("WearMachine ready. Commands: run <mm>, speed <mm/s>, stroke <mm>, status"));
  printStatus(0);
}

void loop() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  int sp = cmd.indexOf(' ');
  String name = sp < 0 ? cmd : cmd.substring(0, sp);
  float value = sp < 0 ? 0 : cmd.substring(sp + 1).toFloat();

  if (name == "run" && value > 0) runTest(value);
  else if (name == "speed" && value > 0) { speedMmS = value; printStatus(0); }
  else if (name == "stroke" && value > 0) { strokeMm = value; printStatus(0); }
  else if (name == "status") printStatus(value);
  else Serial.println(F("? commands: run <mm>, speed <mm/s>, stroke <mm>, status [mm]"));
}
