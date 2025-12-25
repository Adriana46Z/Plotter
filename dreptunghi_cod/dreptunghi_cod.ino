#include <AccelStepper.h>

//motor X
#define X_IN1 A1
#define X_IN2 A2
#define X_IN3 A3
#define X_IN4 A4

//motor Y
#define Y_IN1 2
#define Y_IN2 3
#define Y_IN3 4
#define Y_IN4 5

const float STEPS_PER_ROTATION = 4096.0;
const float wheelDiameter_mm = 10.0;
float stepsPerCm;

AccelStepper stepperX(AccelStepper::HALF4WIRE, X_IN1, X_IN2, X_IN4, X_IN3);
AccelStepper stepperY(AccelStepper::HALF4WIRE, Y_IN1, Y_IN2, Y_IN4, Y_IN3);

void moveToAbsolute(AccelStepper &stepper, long target) {
  stepper.moveTo(target);
  while (stepper.distanceToGo() != 0) {
    stepper.run();
  }
}

void setup() {
  Serial.begin(9600);
  delay(500);

  float circumference_cm = (3.14159 * wheelDiameter_mm) / 10.0;
  stepsPerCm = STEPS_PER_ROTATION / circumference_cm;

  stepperX.setMaxSpeed(700);
  stepperX.setAcceleration(300);
  stepperY.setMaxSpeed(700);
  stepperY.setAcceleration(300);

  stepperX.setPinsInverted(true, false, false);
  stepperY.setPinsInverted(true, false, false);

  stepperX.setCurrentPosition(0);
  stepperY.setCurrentPosition(0);
}

void loop() {
  long dist = stepsPerCm * 3.0;           
  long distStanga = stepsPerCm * 2.0;     

  moveToAbsolute(stepperY, dist); //X

  moveToAbsolute(stepperX, dist); //Y

  moveToAbsolute(stepperY, 0); //-Y

  moveToAbsolute(stepperX, dist - distStanga); //-X

  while (1);
}
