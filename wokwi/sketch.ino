/*
  Smart Recharge Pit Filter - Arduino Uno/Wokwi prototype

  The three potentiometers in diagram.json stand in for:
    A0: rain intensity, simulated 0-100 mm/h
    A1: pit water level, simulated 0-100%
    A2: filtered-water turbidity, simulated 0-100 NTU

  Wokwi does not provide the rain/turbidity sensor modules used by the
  physical concept, so these inputs are adjustable simulation controls.
*/

const byte RAIN_PIN = A0;
const byte LEVEL_PIN = A1;
const byte TURBIDITY_PIN = A2;

const byte GREEN_LED_PIN = 8;
const byte AMBER_LED_PIN = 9;
const byte RED_LED_PIN = 10;
const byte BUZZER_PIN = 11;

// Example alert limits for the demo. Calibrate these for real sensors.
const int LEVEL_WARNING_PERCENT = 65;
const int LEVEL_ALARM_PERCENT = 80;
const int TURBIDITY_WARNING_NTU = 25;
const int TURBIDITY_ALARM_NTU = 50;
const int HEAVY_RAIN_MM_H = 50;

enum AlertState { NORMAL, WATCH, ALARM };

int readPercent(byte pin) {
  return map(analogRead(pin), 0, 1023, 0, 100);
}

void setLights(AlertState state) {
  digitalWrite(GREEN_LED_PIN, state == NORMAL ? HIGH : LOW);
  digitalWrite(AMBER_LED_PIN, state == WATCH ? HIGH : LOW);
  digitalWrite(RED_LED_PIN, state == ALARM ? HIGH : LOW);
}

void setup() {
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(AMBER_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  const int rainMmPerHour = readPercent(RAIN_PIN);
  const int levelPercent = readPercent(LEVEL_PIN);
  const int turbidityNtu = readPercent(TURBIDITY_PIN);

  AlertState state = NORMAL;
  if (levelPercent >= LEVEL_ALARM_PERCENT ||
      turbidityNtu >= TURBIDITY_ALARM_NTU) {
    state = ALARM;
  } else if (levelPercent >= LEVEL_WARNING_PERCENT ||
             turbidityNtu >= TURBIDITY_WARNING_NTU ||
             rainMmPerHour >= HEAVY_RAIN_MM_H) {
    state = WATCH;
  }

  setLights(state);

  if (state == ALARM) {
    tone(BUZZER_PIN, 1200);
  } else {
    noTone(BUZZER_PIN);
  }

  Serial.print("Rain: ");
  Serial.print(rainMmPerHour);
  Serial.print(" mm/h | Pit: ");
  Serial.print(levelPercent);
  Serial.print("% | Turbidity: ");
  Serial.print(turbidityNtu);
  Serial.print(" NTU | Status: ");

  if (state == ALARM) {
    Serial.println("ALARM - check overflow or clean filter");
  } else if (state == WATCH) {
    Serial.println("WATCH - monitor pit and filter");
  } else {
    Serial.println("NORMAL - recharge pit operating");
  }

  delay(1000);
}
