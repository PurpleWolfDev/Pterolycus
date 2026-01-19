#include <Arduino.h>
#include "actuators.h"
#include "pitchHandler.h"
#include "rollHandler.h"
#include "yawHandler.h"
#include "imu.h"
#include "espnow.h"
const int fr = 12;
const int fl = 26;
const int br = 13;
const int bl = 27;
const int freq = 1000;
const int resolution = 8; 
// uint8_t flV = 0, frV = 0, blV = 0, frV = 0;
uint8_t flV = 0;
uint8_t frV = 0;
uint8_t blV = 0;
uint8_t brV = 0;

float degToRate(float err);

void runMotors() {
  if(myPacket.power && baseThrottle>5) { 
  ledcWrite(0, (uint8_t)((float)frV / 100.0 * 255.0));

  ledcWrite(1, (uint8_t)((float)flV / 100.0 * 255.0));
ledcWrite(2, (uint8_t)((float)brV / 100.0 * 255.0));
 
//   // // M4: Back Left Motor
  ledcWrite(3, (uint8_t)((float)blV / 100.0 * 255.0));
  }

}
void killMotors() {
  ledcWrite(0, 0);

  ledcWrite(1, 0);
ledcWrite(2, 0);
 
//   // // M4: Back Left Motor
  ledcWrite(3, 0);
}

void motorMixing() {

  if (!isfinite(pitchCorr)) pitchCorr = 0;
  if (!isfinite(rollCorr))  rollCorr  = 0;
  if (!isfinite(yawCorr))   yawCorr   = 0;
  // Serial.println("THIS IS YES");
  pitchCorr = constrain(pitchCorr, -20, 20); 
  rollCorr  = constrain(rollCorr,  -20, 20);
  float fl = baseThrottle + pitchCorr - rollCorr - yawCorr;  // Front Left
  float fr = baseThrottle + pitchCorr + rollCorr + yawCorr;  // Front Right
  float bl = baseThrottle - pitchCorr - rollCorr + yawCorr;  // Back Left
  float br = baseThrottle - pitchCorr + rollCorr - yawCorr; 
  fl = constrain(fl, 0, 100);
  fr = constrain(fr, 0, 100);
  bl = constrain(bl, 0, 100);
  br = constrain(br, 0, 100);

  flV = (uint8_t)fl;
  frV = (uint8_t)fr;
  blV = (uint8_t)bl;
  brV = (uint8_t)br;
  // uint8_t temp = flV;
  // flV = frV;
  // frV = temp;
  // temp = blV;
  // blV = brV;
  // brV = temp;
  runMotors();
  Serial.print("flV : ");
  Serial.print(flV);
  Serial.print(" | frV : ");
  Serial.print(frV);
  Serial.print(" | blV : ");
  Serial.print(blV);
  Serial.print(" | brV : ");
  Serial.println(brV);
}


void initMotors() {
  ledcSetup(0, freq, resolution);
  ledcAttachPin(fr, 0);
  ledcSetup(1, freq, resolution);
  ledcAttachPin(fl, 1);
  ledcSetup(2, freq, resolution);
  ledcAttachPin(br, 2);
  ledcSetup(3, freq, resolution);
  ledcAttachPin(bl, 3);
}

float angleInt = 0.0;
float degToRate(float angle) {
  float kp = 1.2, ki = 0.01;
  angleInt += angle * dt;
  angleInt = constrain(angleInt, -5, 5);
  return kp * angle + angleInt * ki;

}

void actuators(int dirn = -1) {
  /*
  -1 = still
  0 = ascendUp/down
  1-4 = wasd;

  */
    // Serial.print("wY : ");
    // Serial.print(wY);
    // Serial.print(" | wX : ");
    // Serial.print(wX);
    if(dirn!=-1) {
    float rollAngleError = (0.0 - (roll - avgTiltY))/57.3;  
    float pitchAngleError = (0.0 - (pitch - avgTiltX))/57.3;  
    rollAngleError = degToRate(-rollAngleError);
    pitchAngleError = degToRate(pitchAngleError);
    pidPitch(pitchAngleError);
    pidRoll(rollAngleError);
    pidYaw(0.0);
    
  }
  motorMixing();
}