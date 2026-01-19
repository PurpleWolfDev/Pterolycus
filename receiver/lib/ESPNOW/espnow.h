#ifndef ESPNOW_H
#define ESPNOW_H

#include <stdint.h>

// ✅ Packet definition (ONLY define this ONCE in the whole project)
struct Packet {
  uint8_t lY, lX, rY, rX, rSW, lSW, hover, power;
};
struct transmitPacket {
  uint8_t m1;
  uint8_t m2;
  uint8_t m3;
  uint8_t m4;
  float pitch;
  float roll;
  float pcorr;
  float rcorr;
  float wx;
  float wy;
};

extern Packet myPacket;
extern transmitPacket sendPacket;
extern uint8_t flV, frV, blV, brV;
extern float roll, pitch, pitchCorr, rollCorr;
extern uint8_t macAddress[6];

// ✅ Function prototypes
void receiveData(const uint8_t *mac_addr, const uint8_t *data, int len);
void transmitData();
void printIncomingData();
void initializeProtocol();

#endif
