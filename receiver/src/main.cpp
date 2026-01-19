#include <Arduino.h>
#include "espnow.h"
#include "imu.h"
#include "actuators.h"
#include "velocityHandler.h"
#include "bmp280.h"

int baseThrottle = 0;
unsigned long now = 0;

Packet myPacket;
// timing variables
unsigned long last = 0;
unsigned long last2 = 0;
unsigned long last3 = 0;

void mapThrottle();

void mapThrottle() {
  if(myPacket.rX >= 85 && baseThrottle<=85) {
    baseThrottle += 1;
  }
  else if(myPacket.rX <= 15 && baseThrottle >=2) {
    baseThrottle -= 1;
  }
}


void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("les go");
  initializeProtocol();
  intializeMPU();I2CScanner();
  initializeBMP();
  calibrate();
  initMotors();
}
/**
  w = lX<15
  s = lX>80
  a = lY<15
  d = lY>80
*/
void loop() {
  now = micros();
  if(((now-last) > 5000)) {
      updateX();
      updateY();
      last = now;
      updateMPUData();
      
      if(myPacket.lX<15 && myPacket.power && baseThrottle>5) {
        // Serial.println("HI1");
        actuators(1);
      }
      else if(myPacket.lY<15 && myPacket.power && baseThrottle>5) {
        // Serial.println("HI2");
        actuators(2);
      }
      else if(myPacket.lX>80 && myPacket.power && baseThrottle>5) {
        // Serial.println("HI3");
        actuators(3);
      }
      else if(myPacket.lY>80 && myPacket.power && baseThrottle>5) {
      // Serial.println("HI4");
        actuators(4);
      }
      else {
         if(myPacket.power && baseThrottle>5) actuators(0);
         else {pitchCorr = 0; rollCorr = 0;}
        //  else Serial.println("last");
      }
  }
  if(now - last2 > 5000) {
    last2 = now;
    mapThrottle();
  }
  if(now - last3 > 50000) {
    last3 = now;
    //  printIncomingData();
    // calculatePressure();
    if(myPacket.power) transmitData();
  }
  if(!myPacket.power) {
    killMotors();
    baseThrottle = 0;
    flV = frV = blV = brV = 0;
  }
  else if(baseThrottle<5) {
    killMotors();
    flV = frV = blV = brV = 0;
  }
}





