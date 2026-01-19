#include <Arduino.h>
#include "imu.h"
#include <Math.h>
#include "velocityHandler.h"
float velocityX = 0.0, velocityY = 0.0, velocityZ = 0.0;
int count = 0;
void updateX() {
  float actualAccX = (accX + sin(roll * PI / 180.0)) * 9.81;
  if(abs(actualAccX) > 0.3)
  velocityX += actualAccX * 0.005;
}
void updateY() {
  float actualAccY = (accY - sin(pitch * PI / 180.0)) * 9.81;
  if(abs(actualAccY) > 0.3)
  velocityY += actualAccY * 0.005;
}
