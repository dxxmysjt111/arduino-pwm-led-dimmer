// 外部中断 + 电位器ADC + PWM调光
const int potPin = A0;
const int btnPin = 2;
const int ledPin = 6;

volatile bool ledOn = true;
unsigned long lastDebounce = 0;
const unsigned long debounceTime = 20;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(btnPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(btnPin), toggleLed, FALLING);
  Serial.begin(9600);
}

void loop() {
  int adcVal = analogRead(potPin);
  int brightness = map(adcVal, 0, 1023, 0, 255);

  if (ledOn) {
    analogWrite(ledPin, brightness);
  } else {
    analogWrite(ledPin, 0);
  }
  Serial.print("ADC: ");
  Serial.print(adcVal);
  Serial.print("  PWM: ");
  Serial.println(brightness);
  delay(20);
}

void toggleLed() {
  unsigned long now = millis();
  if (now - lastDebounce > debounceTime) {
    ledOn = !ledOn;
    lastDebounce = now;
  }
}
