// LUMINA - Smart Motion Light Detection System

const int PIR_PIN = 2;
const int LED_PIN = 8;
const int BUZZER_PIN = 9;

unsigned long lastMotionTime = 0;
const unsigned long lightDuration = 10000; // 10 seconds

bool motionDetected = false;

void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(9600);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("LUMINA SYSTEM STARTED");
}

void loop() {

  int sensorValue = digitalRead(PIR_PIN);

  if (sensorValue == HIGH) {

    lastMotionTime = millis();

    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);

    if (!motionDetected) {
      Serial.println("Motion Detected!");
      motionDetected = true;
    }

  } 
  else {

    digitalWrite(BUZZER_PIN, LOW);

    if (millis() - lastMotionTime >= lightDuration) {

      digitalWrite(LED_PIN, LOW);

      if (motionDetected) {
        Serial.println("No Motion - Light OFF");
        motionDetected = false;
      }
    }
  }
}
