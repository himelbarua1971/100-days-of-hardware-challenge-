const int signalGenerator = 11;
const int pwmOut = 9;

int pwmValue;

void setup() {
  Serial.begin(9600);
  pinMode(signalGenerator, OUTPUT);
  pinMode(pwmOut, OUTPUT);
}

void loop() {

  // Generate signal (independent)
  static unsigned long lastToggle = 0;
  static bool state = false;

  if (millis() - lastToggle > 2000) {
    lastToggle = millis();
    state = !state;
    digitalWrite(signalGenerator, state);
  }

  // Read input continuously
  float signal = analogRead(A0) * (5.0 / 1023.0);

  // Control logic
  if (signal > 2.5) {
    pwmValue = 0;
  } else {
    pwmValue = 128;
  }

  analogWrite(pwmOut, pwmValue);

  // Debug
  Serial.print(signal);
  Serial.print(" ");
  Serial.println(pwmValue);

  delay(100);
}