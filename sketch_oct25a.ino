#include <Servo.h>

#define TRIG 9
#define ECHO 8
#define RED_LED 3
#define GREEN_LED 2
#define BUZZER 4
#define SERVO_PIN 5

Servo gate;

const int ALERT_DIST = 50;
const int CLEAR_DIST = 60;

float distance;
long duration;
String currentState = "CLEAR";

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  gate.attach(SERVO_PIN);
  gate.write(0);                       // gate UP at start
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
}

float getDistance() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  duration = pulseIn(ECHO, HIGH, 30000);
  if (duration == 0) return 999;
  return (duration * 0.034 / 2.0);
}

void printStatus() {
  Serial.print("DIST:");
  Serial.print(distance);
  Serial.print(",STATUS:");
  Serial.print(currentState);
  Serial.print(",SERVO:");
  Serial.print(gate.read() == 0 ? "UP" : "DOWN");
  Serial.print(",RED_LED:");
  Serial.print(digitalRead(RED_LED) ? "ON" : "OFF");
  Serial.print(",GREEN_LED:");
  Serial.print(digitalRead(GREEN_LED) ? "ON" : "OFF");
  Serial.print(",BUZZER:");
  Serial.println(digitalRead(BUZZER) ? "ON" : "OFF");
}

void loop() {
  distance = getDistance();

  // Automatic barrier control
  if (distance <= ALERT_DIST && currentState == "CLEAR") {
    currentState = "ALERT";
    gate.write(90);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER, HIGH);
    delay(500);
    digitalWrite(BUZZER, LOW);
  } 
  else if (distance > CLEAR_DIST && currentState == "ALERT") {
    currentState = "CLEAR";
    gate.write(0);
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
    delay(300);
    digitalWrite(BUZZER, LOW);
  }

  // Manual control from Flask
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "SERVO:UP") {
      gate.write(0);
      digitalWrite(GREEN_LED, HIGH);
      digitalWrite(RED_LED, LOW);
    } 
    else if (cmd == "SERVO:DOWN") {
      gate.write(90);
      digitalWrite(GREEN_LED, LOW);
      digitalWrite(RED_LED, HIGH);
    }
    else if (cmd == "RED_LED:ON") digitalWrite(RED_LED, HIGH);
    else if (cmd == "RED_LED:OFF") digitalWrite(RED_LED, LOW);
    else if (cmd == "GREEN_LED:ON") digitalWrite(GREEN_LED, HIGH);
    else if (cmd == "GREEN_LED:OFF") digitalWrite(GREEN_LED, LOW);
    else if (cmd == "BUZZER:ON") digitalWrite(BUZZER, HIGH);
    else if (cmd == "BUZZER:OFF") digitalWrite(BUZZER, LOW);
  }

  printStatus();
  delay(250);
}
