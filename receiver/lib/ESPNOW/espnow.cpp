#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <cstring>  
#include "actuators.h"
#include "espnow.h"
#include "imu.h"
transmitPacket sendPacket;
uint8_t macAddress[6] = {0xCC,0x50,0xE3,0xDA,0xB6,0x01};
void receiveData(const uint8_t *mac_addr, const uint8_t *data, int len) {
  memcpy(&myPacket, data, sizeof(myPacket));
}

void printIncomingData() {
  Serial.print("  rX = ");   Serial.print(myPacket.rX);

  Serial.print("  rY = ");   Serial.print(myPacket.rY);

  Serial.print("  lX = ");   Serial.print(myPacket.lX);

  Serial.print("  lY = ");   Serial.print(myPacket.lY);

  Serial.print("  power = ");Serial.print(myPacket.power);

  Serial.print("  hover = ");Serial.println(myPacket.hover);
  // Serial.print("Packet Type = ");Serial.println(myPacket.packetType);
}

void transmitData() {
  sendPacket.m1 = frV;
  sendPacket.m2 = flV;
  sendPacket.m3 = brV;
  sendPacket.m4 = blV;
  sendPacket.pitch = pitch;
  sendPacket.roll  = roll;
  sendPacket.pcorr = pitchCorr;
  sendPacket.rcorr = rollCorr;
  sendPacket.wx = wX;
  sendPacket.wy = wY;
  esp_now_send(macAddress, (uint8_t*)&sendPacket, sizeof(sendPacket));
}

void initializeProtocol() {
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(receiveData);
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, macAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("❌ Failed to add ESP-01 peer");
    return;
  }

}