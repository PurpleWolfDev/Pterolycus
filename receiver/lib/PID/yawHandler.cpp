#include <Arduino.h>
#include "imu.h";

float yawCorr = 0.0, yawInt = 0.0;
float prevYawErr = 0.0;

//
void pidYaw(float setpoint) {
  float kp = 0.5;
  float ki = 0.001;
  float kd = 0.02;
  float err = setpoint - wZ;
  yawInt += dt * err;
  yawInt = constrain(yawInt, -200, 200);
  yawCorr = kp * err + ki * yawInt + kd * ((err - prevYawErr)/dt);
  if (!isfinite(yawCorr)) yawCorr = 0;

  prevYawErr = err;
}