/*
 * Colour Sorting Machine
 * ----------------------
 * Arduino sketch that reads an object's colour with a TCS3200-style colour
 * sensor (S0-S3 + OUT pins) and rotates a "sorter" servo to a position that
 * depends on the detected colour. A second "picker" servo moves between
 * the pick-up and the read position on every cycle.
 *
 * Originally stored as clour_sorting/clour_sorting.ino; renamed to match the
 * sketch folder (required by the Arduino IDE). Logic is unchanged - only
 * comments were added.
 *
 * Board : Arduino Nano, powered over USB (digital pins 2-8 are used)
 * Libs  : Servo (bundled with the Arduino IDE)
 */

#include <Servo.h>

// ---- Colour sensor pins (TCS3200-style module) ----
#define S0 2          // output frequency scaling, bit 0
#define S1 3          // output frequency scaling, bit 1
#define S2 4          // photodiode filter select, bit 0
#define S3 5          // photodiode filter select, bit 1
#define sensorOut 6   // frequency output of the sensor

Servo topServo;       // picker servo   (signal on pin 7)
Servo bottomServo;    // sorter servo   (signal on pin 8)

unsigned long lastMoveTime = 0;  // time the last pick-up movement finished
bool picking = false;            // true while a pick/read cycle is running
int color = 0;                   // last result of readColor(): 0 = unknown, 1-6 = classes

void setup() {
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);

  // S0=HIGH, S1=LOW selects the 20 % output-frequency scaling
  // (per the usual TCS3200 datasheet table).
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  topServo.attach(7);
  bottomServo.attach(8);

  topServo.write(115);  // initial position

  Serial.begin(9600);   // R/G/B readings are printed here for calibration
}

void loop() {
  // Start a new cycle: move the picker servo down
  if (!picking) {
    picking = true;
    moveTopServoDown();
    lastMoveTime = millis();
  }

  // Wait till topServo reaches bottom
  if (picking && millis() - lastMoveTime > 1500) {  
    color = readColor();

    // Class 1..6 -> sorter servo angle 50, 75, 100, 125, 150, 175 degrees
    if (color > 0) {
      bottomServo.write(50 + (color - 1) * 25);
    }

    delay(300);  // small delay for dropping
    moveTopServoUp(); 
    picking = false;
  }
}

// Move Top Servo Down Smoothly (115 -> 65 degrees in 2-degree steps)
void moveTopServoDown() {
  for (int i = 115; i > 65; i -= 2) {
    topServo.write(i);
    delay(10);
  }
}

// Move Top Servo Up Smoothly (65 -> 29, short pause, then 29 -> 115)
void moveTopServoUp() {
  for (int i = 65; i >= 29; i -= 2) {
    topServo.write(i);
    delay(10);
  }
  delay(100);
  for (int i = 29; i <= 115; i += 2) {
    topServo.write(i);
    delay(10);
  }
}

// Read Color with timeout
// Returns 1-6 for a recognised colour, 0 if no rule matched.
int readColor() {
  int R, G, B;

  // Read RED  (S2=LOW,  S3=LOW)
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  R = pulseIn(sensorOut, LOW, 30000);   // 30 ms timeout; returns 0 on timeout
  Serial.print("R= ");
  Serial.print(R);
  Serial.print("  ");

  // Read GREEN (S2=HIGH, S3=HIGH)
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  G = pulseIn(sensorOut, LOW, 30000);
  Serial.print("G= ");
  Serial.print(G);
  Serial.print("  ");

  // Read BLUE  (S2=LOW,  S3=HIGH)
  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  B = pulseIn(sensorOut, LOW, 30000);
  Serial.print("B= ");
  Serial.println(B);

  // Normalize: each channel as a percentage of R+G+B
  int sum = R + G + B;
  if (sum == 0) sum = 1;  // avoid division by zero
  int normR = (R * 100) / sum;
  int normG = (G * 100) / sum;
  int normB = (B * 100) / sum;

  Serial.print("Norm R: "); Serial.print(normR);
  Serial.print(" | Norm G: "); Serial.print(normG);
  Serial.print(" | Norm B: "); Serial.println(normB);

  // Color Classification (thresholds are hard-coded; see docs/calibration.md)
  if (normR > 40 && normG < 35 && normB < 25) return 1; // Red
  if (normR > 35 && normG > 35 && normB < 30) return 2; // Orange
  if (normR < 30 && normG > 40 && normB < 30) return 3; // Green
  if (normR > 35 && normG > 35 && normB > 35) return 4; // Yellow
  if (normR > 30 && normG > 30 && normB > 30) return 5; // Brown
  if (normR < 30 && normG > 35 && normB > 35) return 6; // Blue

  return 0;
}
