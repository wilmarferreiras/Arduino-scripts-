#define PIR_PIN 13       // PIR motion sensor pin
#define LED_PIN 4        // LED flash pin (built-in on most ESP32-CAMs)

void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW); // Ensure LED is off at start
  Serial.begin(115200);
  Serial.println("ESP32-CAM Motion Detector Initialized");
}

void loop() {
  int motionDetected = digitalRead(PIR_PIN);

  if (motionDetected == HIGH) {
    Serial.println("Motion Detected!");
    flashLED(3, 200);  // Flash LED 3 times, 200ms each
    delay(2000);       // Optional cooldown
  }

  delay(100); // Reduce CPU usage
}

void flashLED(int times, int duration) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(duration);
    digitalWrite(LED_PIN, LOW);
    delay(duration);
  }
}
