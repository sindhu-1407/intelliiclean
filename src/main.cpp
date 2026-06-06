// =====================================================
// IntelliClean IoT Waste Collector
// ESP32 + Blynk + IR + Ultrasonic + HX711 + L298N
// =====================================================

// ---------------- BLYNK ----------------
#define BLYNK_TEMPLATE_ID "TMPL3TFYqbdkj"
#define BLYNK_TEMPLATE_NAME "IntelliClean"
#define BLYNK_AUTH_TOKEN "UDnjxBdvhxXffgmB6QGjJVUJDGb4TzI8"

// ---------------- LIBRARIES ----------------
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include "HX711.h"

// ---------------- WIFI ----------------
char ssid[] = "ComedKares";
char pass[] = "ckih@234";

// ---------------- IR Sensors ----------------
#define IR_LEFT 34
#define IR_RIGHT 35

// ---------------- Ultrasonic ----------------
#define TRIG 5
#define ECHO 18

// ---------------- Buzzer & LED ----------------
#define BUZZER 4
#define LED 2

// ---------------- HX711 ----------------
#define DT 25
#define HX_SCK 26

// ---------------- L298N ----------------
#define IN1 12
#define IN2 13
#define IN3 14
#define IN4 27

HX711 scale;

// =====================================================
// FUNCTION DECLARATIONS
// =====================================================

void moveForward();
void moveLeft();
void moveRight();
void stopMotors();
long getDistance();

// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);

  // ---------------- BLYNK ----------------
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // ---------------- IR ----------------
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);

  // ---------------- ULTRASONIC ----------------
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // ---------------- BUZZER + LED ----------------
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);

  // ---------------- MOTOR DRIVER ----------------
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // ---------------- HX711 ----------------
  scale.begin(DT, HX_SCK);

  // ---------------- STOP MOTORS ----------------
  stopMotors();

  Serial.println("=================================");
  Serial.println(" IntelliClean System Started ");
  Serial.println("=================================");
}

// =====================================================
// MOTOR FUNCTIONS
// =====================================================

void moveForward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveLeft() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveRight() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// =====================================================
// ULTRASONIC FUNCTION
// =====================================================

long getDistance() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH);

  long distance = duration * 0.034 / 2;

  return distance;
}

// =====================================================
// MAIN LOOP
// =====================================================

void loop() {

  // ---------------- RUN BLYNK ----------------
  Blynk.run();

  // ---------------- SENSOR VALUES ----------------

  int leftIR = digitalRead(IR_LEFT);
  int rightIR = digitalRead(IR_RIGHT);

  long distance = getDistance();

  // HX711 RAW VALUE TO GRAMS
  float weight = scale.read() / 100.0;

  // CREATE STRING FOR APP
  String wasteText = String(weight) + " g Waste Collected";

  // =====================================================
  // SERIAL MONITOR
  // =====================================================

  Serial.println("--------------------------------");

  Serial.print("Left IR: ");
  Serial.println(leftIR);

  Serial.print("Right IR: ");
  Serial.println(rightIR);

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  Serial.print("Waste: ");
  Serial.println(wasteText);

  // =====================================================
  // SEND DATA TO BLYNK
  // =====================================================

  Blynk.virtualWrite(V0, wasteText);

  String binText = String(distance) + " cm Bin Space Remaining";

  Blynk.virtualWrite(V1, binText);

  // =====================================================
  // MOVEMENT LOGIC
  // =====================================================

  if (leftIR == LOW && rightIR == HIGH) {

    Serial.println("Turning Left");

    moveLeft();

    digitalWrite(LED, HIGH);
    digitalWrite(BUZZER, HIGH);

    Blynk.virtualWrite(V3, "Turning Left");
  }

  else if (rightIR == LOW && leftIR == HIGH) {

    Serial.println("Turning Right");

    moveRight();

    digitalWrite(LED, HIGH);
    digitalWrite(BUZZER, HIGH);

    Blynk.virtualWrite(V3, "Turning Right");
  }

  else if (leftIR == LOW && rightIR == LOW) {

    Serial.println("Collecting Waste");

    moveForward();

    digitalWrite(LED, HIGH);
    digitalWrite(BUZZER, HIGH);

    Blynk.virtualWrite(V3, "Collecting Waste");
  }

  else {

    Serial.println("Searching");

    moveForward();

    digitalWrite(LED, LOW);
    digitalWrite(BUZZER, LOW);

    Blynk.virtualWrite(V3, "Searching");
  }

  // =====================================================
  // BIN FULL ALERT
  // =====================================================

  if (distance < 5) {

    Serial.println("BIN FULL");

    stopMotors();

    digitalWrite(LED, HIGH);
    digitalWrite(BUZZER, HIGH);

    Blynk.virtualWrite(V3, "BIN FULL");
  }

  delay(300);
}