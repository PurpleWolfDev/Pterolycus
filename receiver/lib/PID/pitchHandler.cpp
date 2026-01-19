#include <Arduino.h>
#include "imu.h"

float pitchCorr = 0.0, pitchInt = 0.0;
float anglePitchInt = 0.0, anglePitchCorr = 0.0;
float prevPitchErr = 0.0;
float prevAnglePitchErr = 0.0;

//
void pidPitch(float setpoint) {
  // Serial.print("wX : ");
  // Serial.print(wX);
  // Serial.print(" | wY : ");
  // Serial.println(wY);
    float kp = 2.5, ki = 0.00015, kd= 0.001;
    float err = setpoint - wX;
    pitchInt += dt * err;
    pitchInt = constrain(pitchInt, -1, 1);
    pitchCorr = (kp * err + ki * pitchInt - kd * wX)*10;
  // Serial.print("Err : ");
  // Serial.print(err);
  // Serial.print(" | setpoint : ");
  // Serial.print(setpoint);
  // Serial.print(" | pitch : ");
  // Serial.println(wX);
    // if (!isfinite(pitchCorr)) pitchCorr = 0;
    // prevPitchErr = err;
}


void anglepidPitch(float setpoint) {
  // Serial.print("wX : ");
  // Serial.print(wX);
  // Serial.print(" | wY : ");
  // Serial.println(wY);
    float kp = 1.2, ki = 0.015, kd= 0.01;
    float err = setpoint - (pitch-avgTiltX);
    anglePitchInt += dt * err;
    anglePitchInt = constrain(anglePitchInt, -5, 5);
    anglePitchCorr = kp * err + ki * anglePitchInt;
  // Serial.print("Err : ");
  // Serial.print(err);
  // Serial.print(" | setpoint : ");
  // Serial.print(setpoint);
  // Serial.print(" | pitch : ");
  // Serial.println(wX);
    // if (!isfinite(anglePitchCorr)) anglePitchCorr = 0;
    // prevAnglePitchErr = err;
}