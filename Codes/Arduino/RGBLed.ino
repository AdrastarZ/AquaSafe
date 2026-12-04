int redPin= 17;
int greenPin = 16;
int bluePin = 15;

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

void loop() {
  setRGB(255, 0, 0); // Red Color
  delay(1000);
  setRGB(0, 255, 0); // Green Color
  delay(1000);
  setRGB(0, 0, 255); // Blue Color
  delay(1000);
  setRGB(0, 255, 255); // Cyan Color
  delay(1000);
  setRGB(255, 255, 0); // Yellow Color
  delay(1000);
}

void setRGB(int redValue, int greenValue, int blueValue) {
  analogWrite(redPin, redValue);
  analogWrite(greenPin, greenValue);
  analogWrite(bluePin, blueValue);
}