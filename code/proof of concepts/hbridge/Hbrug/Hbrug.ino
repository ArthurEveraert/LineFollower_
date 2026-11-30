// PoC: H-brug (DRV8833) met twee motoren
// Board: Arduino Nano ESP32 (ESP32-S3, logica 3,3 V)
// Pinnen zijn dezelfde als in de finale robot (zie code/finaal):
//   linker motor:  D3 (IN1) en D5 (IN2)
//   rechter motor: D6 (IN1) en D9 (IN2)

// ---------- Motorpinnen ----------
const uint8_t MOTOR_L_IN1 = D3;
const uint8_t MOTOR_L_IN2 = D5;
const uint8_t MOTOR_R_IN1 = D6;
const uint8_t MOTOR_R_IN2 = D9;

// ---------- Snelheid ----------
const int MIN_SPEED = 50;     // onder deze waarde draaien de motoren vaak niet
const int MAX_SPEED = 180;    // PWM-maximum: 180/255 is ca. 6 V gemiddeld bij 8,4 V accuspanning (6 V-motoren)
const int STEP = 5;           // stapgrootte van de snelheid
const int DELAY_MS = 200;     // wachttijd tussen twee snelheidsstappen

// Stuurt één motor. speed > 0 = vooruit, speed < 0 = achteruit, 0 = stop.
// Er staat altijd maar één van de twee ingangen op PWM; de andere is 0.
void driveMotor(uint8_t in1, uint8_t in2, int speed) {
  if (speed > 0) {
    analogWrite(in1, speed);
    analogWrite(in2, 0);
  } else if (speed < 0) {
    analogWrite(in1, 0);
    analogWrite(in2, -speed);
  } else {
    analogWrite(in1, 0);
    analogWrite(in2, 0);
  }
}

void stopAll() {
  driveMotor(MOTOR_L_IN1, MOTOR_L_IN2, 0);
  driveMotor(MOTOR_R_IN1, MOTOR_R_IN2, 0);
}

// Laat één motor oplopend en aflopend draaien, de andere blijft stil.
void testMotor(const char* naam, uint8_t in1, uint8_t in2) {
  for (int s = MIN_SPEED; s <= MAX_SPEED; s += STEP) {
    driveMotor(in1, in2, s);
    Serial.print(naam); Serial.print(" vooruit: "); Serial.println(s);
    delay(DELAY_MS);
  }
  for (int s = MAX_SPEED; s >= MIN_SPEED; s -= STEP) {
    driveMotor(in1, in2, -s);
    Serial.print(naam); Serial.print(" achteruit: "); Serial.println(s);
    delay(DELAY_MS);
  }
  driveMotor(in1, in2, 0);
}

void setup() {
  Serial.begin(115200);
  delay(100);

  pinMode(MOTOR_L_IN1, OUTPUT);
  pinMode(MOTOR_L_IN2, OUTPUT);
  pinMode(MOTOR_R_IN1, OUTPUT);
  pinMode(MOTOR_R_IN2, OUTPUT);
  stopAll();

  Serial.println("Setup klaar! Motoren test start...");
}

void loop() {
  // Eén keer de test doorlopen, daarna stoppen. Reset het bord om opnieuw te testen.
  static bool klaar = false;
  if (klaar) return;

  testMotor("Motor links", MOTOR_L_IN1, MOTOR_L_IN2);
  testMotor("Motor rechts", MOTOR_R_IN1, MOTOR_R_IN2);

  stopAll();
  Serial.println("Test klaar. Motoren gestopt.");
  klaar = true;
}
