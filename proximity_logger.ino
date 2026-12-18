#include <LiquidCrystal.h>

// Existing LCD pins: (RS, E, D4, D5, D6, D7)
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int trigPin = 9;
const int echoPin = 10;
const int buzzerPin = 8;

const float maxRangeCm = 50.0;       // Maximum reliable range (40-50 cm)
const float alarmThresholdCm = 10.0; // Trigger buzzer below 10 cm

void setup() {
  Serial.begin(9600);   // NEW: start USB communication with the laptop

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Proximity Alarm");
  delay(1000);
  lcd.clear();
}

void loop() {
  // Send a 10-microsecond ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure echo return time (10 ms timeout is plenty for ~50 cm)
  long duration = pulseIn(echoPin, HIGH, 10000);
  float distanceCm = (duration * 0.0343) / 2.0;

  lcd.setCursor(0, 0);
  lcd.print("Distance:       ");
  lcd.setCursor(0, 1);

  // Check if reading is valid and within 50 cm
  if (duration == 0 || distanceCm > maxRangeCm) {
    digitalWrite(buzzerPin, LOW); // Keep buzzer off when out of range
    lcd.print("Out of range    ");
  } else {
    // NEW: send "time,distance" to the laptop
    Serial.print(millis());
    Serial.print(",");
    Serial.println(distanceCm);

    lcd.print(distanceCm, 1);
    lcd.print(" cm ");

    if (distanceCm < alarmThresholdCm) {
      digitalWrite(buzzerPin, HIGH); // Turn buzzer ON (< 10 cm)
      lcd.print("ALARM!  ");
    } else {
      digitalWrite(buzzerPin, LOW);  // Turn buzzer OFF (>= 10 cm)
      lcd.print("Safe    ");
    }
  }

  delay(200);
}