#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

uint8_t receiverMAC[6] = {0xEC, 0xE3, 0x34, 0x1B, 0x44, 0xB0};

const int rX = 34;   
const int rY = 35;   
const int lX = 39;   
const int lY = 36;   


const int power = 22;
const int hover = 27;
const int lSW = 32;
const int rSW = 25;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status);
void updateValues();
struct Packet {
  uint8_t rX, rY, lX, lY;
  uint8_t rSW, lSW;
  uint8_t hover, power;

  Packet() {
    rX = rY = lX = lY = 50;
    rSW = lSW = 0;
    hover = power = 1;
  }
};

Packet myPacket;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "OK" : "FAIL");
}


void updateValues() {
  myPacket.rX = map(analogRead(rX), 0, 4095, 0, 100);
  myPacket.rY = map(analogRead(rY), 0, 4095, 0, 100);

  myPacket.lX = map(analogRead(lX), 0, 4095, 0, 100);
  myPacket.lY = map(analogRead(lY), 0, 4095, 0, 100);

  myPacket.rSW = !digitalRead(rSW); 
  myPacket.lSW = !digitalRead(lSW);
    
  
  myPacket.power = !digitalRead(power);
  myPacket.hover = !digitalRead(hover);
}



void setup() {
  Serial.begin(115200);
  delay(2000);

  WiFi.mode(WIFI_STA);
  esp_wifi_set_max_tx_power(78);
  WiFi.disconnect();
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
  
  pinMode(hover, INPUT_PULLUP);
  pinMode(power, INPUT_PULLUP);
  pinMode(rSW, INPUT_PULLUP);
  pinMode(lSW, INPUT_PULLUP);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverMAC, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
  }

  Serial.println("ESP-NOW Sender Ready");
}


void loop() {
  updateValues();

  esp_err_t result = esp_now_send(receiverMAC, (uint8_t*)&myPacket, sizeof(myPacket));

  if (result == ESP_OK) {
    Serial.println("Packet Sent");
  } else {
    Serial.println("Send Error");
  }

  delay(50); 
}