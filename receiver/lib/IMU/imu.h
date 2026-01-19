#ifndef IMU_H
#define IMU_H

extern float accX, accY, accZ, wX, wY, wZ, tiltX, tiltY, pitch, roll, dt, yawInt, yawCorr, avgTiltX, avgTiltY;
// float accX = 0.0, accY = 0.0, accZ = 0.8, wX = 0.0, wY = 0.0, wZ = 0.0, tiltX = 0.0, tiltY = 0.0, pitch = 0.0, roll = 0.0;

void intializeMPU();
void updateMPUData();
void calibrate();
void I2CScanner();
void lowPassFilter(float aX, float aY, float aZ, float wx, float wy, float wz);
void printIMUData();

#endif