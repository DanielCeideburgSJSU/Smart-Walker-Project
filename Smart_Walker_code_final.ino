// -----------------------------
// Stepper Motor Pins
const int stepPin1   = 2;
const int dirPin1    = 5;
const int stepPin2   = 3;
const int dirPin2    = 4;
const int enablePin = 8;


// Joystick Pins
const int vr1x = A0;
const int vr2x = A2;

// Ultrasonic Sensor Pins
const int trigPin = 9;
const int echoPin = 10;

// Safety & Timing
float distance = 0.0f;
int   outOfRangeCount = 0;
const int   maxOutOfRange     = 3;   // how many consecutive out-of-range reads before we disable
const float distanceThreshold = 30.0; // cm

// Stepper control timing
const int SMSpeed = 500; // delay between HIGH/LOW in microseconds (pulse width)
unsigned long lastStepTime1 = 0;
unsigned long lastStepTime2 = 0;
unsigned long stepInterval  = 2UL * SMSpeed; // microseconds between steps

bool enableMotor1 = false;
bool enableMotor2 = false;

void setup() {
  Serial.begin(9600);
  pinMode(stepPin1, OUTPUT);
  pinMode(dirPin1,  OUTPUT);
  pinMode(stepPin2, OUTPUT);
  pinMode(dirPin2,  OUTPUT);
  pinMode(enablePin, OUTPUT);
  pinMode(vr1x, INPUT);
  pinMode(vr2x, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  digitalWrite(enablePin, LOW);
}
void loop() {
  distance = readDistanceCM();  // 0 interpreted as 300 inside
  Serial.print("Distance: ");
  Serial.print(distance, 2);
  Serial.println(" cm");

  if (distance > distanceThreshold) {
    outOfRangeCount++;
  } else {
    outOfRangeCount = 0;
  }

  bool safetyOK = (outOfRangeCount < maxOutOfRange);

  if (!safetyOK) {
    digitalWrite(enablePin, HIGH);
    enableMotor1 = false;
    enableMotor2 = false;
    delay(50); 
    return;  
  } else {
    digitalWrite(enablePin, LOW);
  }

  updateJoystickStates();
  stepMotors();

  delay(50);
}

float readDistanceCM() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);

  float dist = (duration * 0.0343f) / 2.0f;

  if (dist == 0.0f) {
    dist = 300.0f;
  }

  if (dist > 300.0f) {
    dist = 300.0f;
  }

  return dist;
}

void updateJoystickStates() {
  int vr1 = analogRead(vr1x);
  int vr2 = analogRead(vr2x);

  const int HIGH_TH = 700;
  const int LOW_TH  = 300;

  if (vr1 > HIGH_TH) {
    digitalWrite(dirPin1, HIGH); // forward
    enableMotor1 = true;
  } else if (vr1 < LOW_TH) {
    digitalWrite(dirPin1, LOW); // reverse
    enableMotor1 = true;
  } else {
    enableMotor1 = false;
  }

  if (vr2 > HIGH_TH) {
    digitalWrite(dirPin2, HIGH);
    enableMotor2 = true;
  } else if (vr2 < LOW_TH) {
    digitalWrite(dirPin2, LOW);
    enableMotor2 = true;
  } else {
    enableMotor2 = false;
  }
}

void stepMotors() {
  unsigned long now = micros();

  if (enableMotor1 && (now - lastStepTime1 >= stepInterval)) {
    lastStepTime1 = now;
    digitalWrite(stepPin1, HIGH);
    delayMicroseconds(SMSpeed);
    digitalWrite(stepPin1, LOW);
  }

  if (enableMotor2 && (now - lastStepTime2 >= stepInterval)) {
    lastStepTime2 = now;
    digitalWrite(stepPin2, HIGH);
    delayMicroseconds(SMSpeed);
    digitalWrite(stepPin2, LOW);
  }
}
