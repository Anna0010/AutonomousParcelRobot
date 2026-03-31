// ===== DELIVERY ROBOT CODE =====
// Line Following + Obstacle Avoidance + Stop at destination

// Motor Driver Pins
#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 5
#define ENA 9
#define ENB 10

// Sensor Pins
#define IR_LEFT   6
#define IR_RIGHT  7
#define TRIG_PIN  11
#define ECHO_PIN  12
#define BUZZER    13

// Speed (0-255)
#define SPEED 150
#define TURN_SPEED 120

// Junction counter - how many T-junctions to pass before stopping
int targetJunctions = 1; // Change this for different rooms
int junctionCount = 0;
bool delivered = false;

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IR_LEFT, INPUT);
  pinMode(IR_RIGHT, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
  delay(2000); // Wait 2 seconds before starting
}

void loop() {
  if (delivered) {
    stopMotors();
    return;
  }

  // Check for obstacle
  long distance = getDistance();
  if (distance < 20 && distance > 0) {
    stopMotors();
    delay(500);
    return;
  }

  // Read IR sensors (0 = on white tape, 1 = off tape)
  int left  = digitalRead(IR_LEFT);
  int right = digitalRead(IR_RIGHT);

  // Both sensors on tape = junction detected!
  if (left == 0 && right == 0) {
    junctionCount++;
    Serial.println("Junction detected: " + String(junctionCount));
    if (junctionCount >= targetJunctions) {
      stopMotors();
      delivered = true;
      arrivedBuzz();
      return;
    }
    // Cross the junction - go straight briefly
    moveForward();
    delay(300);
    return;
  }

  // Line following logic
  if (left == 0 && right == 1) {
    turnLeft();   // Drifted right, correct left
  } else if (left == 1 && right == 0) {
    turnRight();  // Drifted left, correct right
  } else {
    moveForward(); // Both on line, go straight
  }
}

// ===== MOTOR FUNCTIONS =====
void moveForward() {
  analogWrite(ENA, SPEED); analogWrite(ENB, SPEED);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void turnLeft() {
  analogWrite(ENA, TURN_SPEED); analogWrite(ENB, TURN_SPEED);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void turnRight() {
  analogWrite(ENA, TURN_SPEED); analogWrite(ENB, TURN_SPEED);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

// ===== ULTRASONIC =====
long getDistance() {
  digitalWrite(TRIG_PIN, LOW); delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  return duration * 0.034 / 2; // cm
}

// ===== ARRIVAL ALERT =====
void arrivedBuzz() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER, HIGH); delay(300);
    digitalWrite(BUZZER, LOW);  delay(200);
  }
}