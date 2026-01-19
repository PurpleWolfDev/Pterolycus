#include <Arduino.h>
#include <Wire.h>
#include <Math.h>
#include "espnow.h"
float accX = 0.0, accY = 0.0, accZ = 0.8, wX = 0.0, wY = 0.0, wZ = 0.0, pitch = 0.0, roll = 0.0, tiltX = 0.0, tiltY = 0.0, dt = 0.005, avgTiltX = .5, avgTiltY = -.5;
float prevRoll = 0.0, prevPitch = 0.0;
int i = 0;

void intializeMPU() {
  Wire.begin();
  Wire.beginTransmission(0x68);
  Wire.write(0x6B);
  Wire.write(0x00);  
  Wire.endTransmission(true);
 
  Wire.beginTransmission(0x68);
  Wire.write(0x1C);
  Wire.write(0x00);
  Wire.endTransmission(true);
 
  Wire.beginTransmission(0x68);
  Wire.write(0x1B);
  Wire.write(0x00);
  Wire.endTransmission(true);
 
  Wire.beginTransmission(0x68);
  Wire.write(0x1A);
  Wire.write(0x00); 
  Wire.endTransmission(true);
}

void calibrate() {
//   Serial.print("Calibrating MPU... Do not move drone.");
//   float pitchAcc = 0.0;
//   float rollAcc = 0.0;
//   for (int i = 0; i < 1000; i++) {
//     Wire.beginTransmission(0x68);
//     Wire.write(0x3B);
//     Wire.endTransmission(false);
//     Wire.requestFrom(0x68, 14, true);
//     int16_t ax_raw = (Wire.read() << 8) | Wire.read();
//     int16_t ay_raw = (Wire.read() << 8) | Wire.read();
//     int16_t az_raw = (Wire.read() << 8) | Wire.read();
//     Wire.read(); Wire.read(); 
//     for(int j = 0; j < 6; j++) Wire.read();
//     float ax = (float)ax_raw;
//     float ay = (float)ay_raw;
//     ax = ax/16384.0;
//     ay = ay/16384.0;
//     avgTiltX += ax;
//     avgTiltY += ay;
//     delay(2);
//     if(i%100 == 0) Serial.print(".");
//   }
//   avgTiltX /= 1000.0;
//   avgTiltY /= 1000.0;
//   Serial.println(avgTiltX); 
//   Serial.println(avgTiltY); 
//   Serial.println("\nCalibration Complete. Starting loop.");
}
void I2CScanner() {
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found I2C device at 0x");
      Serial.println(addr, HEX);
    }
  }
}
void compFilter() {
  float alpha = 0.98;
  roll  = alpha * (prevRoll  + dt * wY) + (1 - alpha) * tiltX;
  pitch = alpha * (prevPitch + dt * wX) + (1 - alpha) * tiltY;
  prevRoll  = roll;
  prevPitch = pitch;
  // if(i<1000 && myPacket.power) {
  //   avgTiltX = (avgTiltX * i + pitch)/(i+1);
  //   avgTiltY = (avgTiltY * i + roll)/(i+1);
  //   i++;
  // }
  // else if(i==1000){
  //   Serial.print("Pitch : ");
  //   Serial.print(avgTiltX);
  //   Serial.print(" | Roll : ");
  //   Serial.println(avgTiltY);
  //   i++;
  // }
  // else {
    
  // }
}


void lowPassFilter(float aX, float aY, float aZ, float wx, float wy, float wz) {
  float alpha = .2;
  accX = alpha * aX + (1-alpha) * accX;
  accY = alpha * aY + (1-alpha) * accY;
  accZ = alpha * aZ + (1-alpha) * accZ;
  wX = alpha * wx + (1-alpha) * wX;
  wY = alpha * wy + (1-alpha) * wY;
  wZ = alpha * wz + (1-alpha) * wZ;
  wX = wX / 57.3;
  wY = wY / 57.3;
  tiltY = atan2(accY, accZ) * 180.0 / PI;
  tiltX = atan2(-accX, sqrt(accY*accY + accZ*accZ)) * 180.0 / PI;
  compFilter();
}
//Filtered Angle = α * (Previous Angle + Gyro Change) + (1 - α) * Accelerometer Angle




void updateMPUData() {
  Wire.beginTransmission(0x68);
  Wire.write(0x3B); 
  Wire.endTransmission(false);

  Wire.requestFrom(0x68, 14, true);

  int16_t ax_raw = (Wire.read() << 8) | Wire.read();   
  int16_t ay_raw = (Wire.read() << 8) | Wire.read();
  int16_t az_raw = (Wire.read() << 8) | Wire.read();

  Wire.read(); Wire.read(); 

  int16_t gx_raw = (Wire.read() << 8) | Wire.read();
  int16_t gy_raw = (Wire.read() << 8) | Wire.read();
  int16_t gz_raw = (Wire.read() << 8) | Wire.read();
  float ax = (float)ax_raw;
  float ay = (float)ay_raw;
  float az = (float)az_raw;
  const float ACCEL_SENSITIVITY = 16384.0;
  float acX = ax_raw / ACCEL_SENSITIVITY;
  float acY = ay_raw / ACCEL_SENSITIVITY;
  float acZ = az_raw / ACCEL_SENSITIVITY;
  float wy = gy_raw / 131.0; 
  float wx = gx_raw / 131.0; 
  float wz = gz_raw / 131.0;
  lowPassFilter(acX, acY, acZ, wx, wy, wz);
}


void printIMUData() {
  Serial.print("AccX : "); Serial.print(accX, 1);
  Serial.print(" | AccY : "); Serial.print(accY, 1);
  Serial.print(" | AccZ : "); Serial.print(accZ, 1);
  Serial.print(" | wX : "); Serial.print(wX, 1);
  Serial.print(" | wY : "); Serial.print(wY, 1);
  Serial.print(" | wZ : "); Serial.print(wZ, 1);
  Serial.print(" | pitch : ");Serial.print(pitch, 1);
  Serial.print(" | roll : ");Serial.println(roll, 1);
}



