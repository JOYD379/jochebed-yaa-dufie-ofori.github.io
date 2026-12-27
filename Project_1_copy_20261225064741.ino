const int sensorPin = A0;
const int relayPin = 7;

const int dryThreshold = 228;

// Common active-LOW relay setting
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

void setup() {
  digitalWrite(relayPin, RELAY_OFF);
  pinMode(relayPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  int moisture = analogRead(sensorPin);

  Serial.print("Soil reading: ");
  Serial.println(moisture);

  if (moisture > dryThreshold) {
    digitalWrite(relayPin, RELAY_ON);
    Serial.println("SOIL DRY - RELAY ON");
  } 
  else {
    digitalWrite(relayPin, RELAY_OFF);
    Serial.println("SOIL MOIST - RELAY OFF");
  }

  delay(1000);
}