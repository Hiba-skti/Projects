#include <IRremote.h>

// ==========================================
// IR REMOTE
// ==========================================
#define IR_RECEIVE_PIN 11

// ==========================================
// ULTRASONIC SENSORS
// ==========================================

// Front ultrasonic
const int trigFront = 12;
const int echoFront = 13;

// Back ultrasonic
const int trigBack = A0;
const int echoBack = A1;

// ==========================================
// IR LINE SENSORS
// ==========================================
#define IR_SENSOR_RIGHT 6
#define IR_SENSOR_LEFT 8

// ==========================================
// LED PINS
// ==========================================
#define RED_LED A2
#define GREEN_LED 7

// ==========================================
// MOTOR SETTINGS
// ==========================================
#define MOTOR_SPEED 80
#define OBSTACLE_DISTANCE 3

// ==========================================
// MOTOR DRIVER PINS (L298N)
// ==========================================

// Right motor
int enableRightMotor = 9;
int rightMotorPin1 = 2;
int rightMotorPin2 = 3;

// Left motor
int enableLeftMotor = 10;
int leftMotorPin1 = 4;
int leftMotorPin2 = 5;

// ==========================================
// MODE
// ==========================================
// true = autonomous line follower
// false = remote control
bool autoMode = true;

void setup()
{
  Serial.begin(9600);

  // Start IR receiver
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);

  // PWM frequency
  TCCR0B = TCCR0B & B11111000 | B00000010;

  // Motor pins
  pinMode(enableRightMotor, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);

  pinMode(enableLeftMotor, OUTPUT);
  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);

  // IR sensors
  pinMode(IR_SENSOR_RIGHT, INPUT);
  pinMode(IR_SENSOR_LEFT, INPUT);

  // Ultrasonic sensors
  pinMode(trigFront, OUTPUT);
  pinMode(echoFront, INPUT);

  pinMode(trigBack, OUTPUT);
  pinMode(echoBack, INPUT);

  // LED pins
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  rotateMotor(0, 0);

  Serial.println("Robot Ready");
}

void loop()
{
  // ==========================================
  // LED MODE INDICATOR
  // ==========================================

  // Autonomous line follower mode
  if (autoMode)
  {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
  }
  // Remote control mode
  else
  {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
  }

  // ==========================================
  // REMOTE CONTROL
  // ==========================================
  if (IrReceiver.decode())
  {
    unsigned long code = IrReceiver.decodedIRData.decodedRawData;

    Serial.println(code, HEX);

    // UP
    if (code == 0xE718FF00)
    {
      autoMode = false;

      long frontDistance = getDistance(trigFront, echoFront);

      if (frontDistance > OBSTACLE_DISTANCE || frontDistance == 0)
      {
        rotateMotor(MOTOR_SPEED, MOTOR_SPEED);
      }
      else
      {
        rotateMotor(0, 0);
      }
    }

    // DOWN
    else if (code == 0xAD52FF00)
    {
      autoMode = false;

      long backDistance = getDistance(trigBack, echoBack);

      if (backDistance > OBSTACLE_DISTANCE || backDistance == 0)
      {
        rotateMotor(-MOTOR_SPEED, -MOTOR_SPEED);
      }
      else
      {
        rotateMotor(0, 0);
      }
    }

    // LEFT
    else if (code == 0xF708FF00)
    {
      autoMode = false;
      rotateMotor(-MOTOR_SPEED, MOTOR_SPEED);
    }

    // RIGHT
    else if (code == 0xA55AFF00)
    {
      autoMode = false;
      rotateMotor(MOTOR_SPEED, -MOTOR_SPEED);
    }

    // OK = STOP
    else if (code == 0xE31CFF00)
    {
      autoMode = false;
      rotateMotor(0, 0);
    }

    // * button = autonomous mode
    else if (code == 0xE916FF00)
    {
      autoMode = true;
    }

    IrReceiver.resume();
  }

  // ==========================================
  // AUTONOMOUS LINE FOLLOWER
  // ==========================================
  if (autoMode)
  {
    long frontDistance = getDistance(trigFront, echoFront);

    // Stop if obstacle detected
    if (frontDistance <= OBSTACLE_DISTANCE && frontDistance != 0)
    {
      rotateMotor(0, 0);
      return;
    }

    int rightIRSensorValue = digitalRead(IR_SENSOR_RIGHT);
    int leftIRSensorValue = digitalRead(IR_SENSOR_LEFT);

    // Move straight
    if (rightIRSensorValue == LOW && leftIRSensorValue == LOW)
    {
      rotateMotor(MOTOR_SPEED, MOTOR_SPEED);
    }

    // Turn right
    else if (rightIRSensorValue == HIGH && leftIRSensorValue == LOW)
    {
      rotateMotor(-MOTOR_SPEED, MOTOR_SPEED);
    }

    // Turn left
    else if (rightIRSensorValue == LOW && leftIRSensorValue == HIGH)
    {
      rotateMotor(MOTOR_SPEED, -MOTOR_SPEED);
    }

    // Stop
    else
    {
      rotateMotor(0, 0);
    }
  }
}

// ==========================================
// ULTRASONIC FUNCTION
// ==========================================
long getDistance(int trigPin, int echoPin)
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);

  long distance = duration * 0.034 / 2;

  return distance;
}

// ==========================================
// MOTOR FUNCTION
// ==========================================
void rotateMotor(int rightMotorSpeed, int leftMotorSpeed)
{
  // Right motor
  if (rightMotorSpeed < 0)
  {
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, HIGH);
  }
  else if (rightMotorSpeed > 0)
  {
    digitalWrite(rightMotorPin1, HIGH);
    digitalWrite(rightMotorPin2, LOW);
  }
  else
  {
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, LOW);
  }

  // Left motor
  if (leftMotorSpeed < 0)
  {
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, HIGH);
  }
  else if (leftMotorSpeed > 0)
  {
    digitalWrite(leftMotorPin1, HIGH);
    digitalWrite(leftMotorPin2, LOW);
  }
  else
  {
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, LOW);
  }

  analogWrite(enableRightMotor, abs(rightMotorSpeed));
  analogWrite(enableLeftMotor, abs(leftMotorSpeed));
}