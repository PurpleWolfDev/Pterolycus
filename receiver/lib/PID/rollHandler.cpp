#include <Arduino.h>
#include "imu.h";

float rollCorr = 0.0, rollInt = 0.0;
float angleRollCorr = 0.0, angleRollInt = 0.0;
float prevRollErr = 0.0;
float prevAngleRollErr = 0.0;

//
void pidRoll(float setpoint) {
    float kp = 2.5, ki = 0.0015, kd= 0.001;
    float err = setpoint - wY;
    rollInt += dt * err;
    rollInt = constrain(rollInt, -1, 1);
    rollCorr = (kp * err + ki * rollInt - kd * wY)*10;
    // if (!isfinite(rollCorr)) rollCorr = 0;
    // prevRollErr = err;
  }
