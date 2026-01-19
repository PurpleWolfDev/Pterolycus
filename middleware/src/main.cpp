#include <ESP8266WiFi.h>
#include <espnow.h>

// ===== TELEMETRY STRUCT (MUST MATCH DRONE STRUCT) =====
typedef struct __attribute__((packed)) {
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

} TelemetryPacket;

TelemetryPacket telemetry;

// ===== ESP-NOW RECEIVE CALLBACK =====
void onDataRecv(uint8_t *mac, uint8_t *incomingData, uint8_t len) {
  if (len == sizeof(TelemetryPacket)) {
    memcpy(&telemetry, incomingData, sizeof(telemetry));

    // ✅ PRINT IN EXACT FORMAT YOUR NODE SERVER EXPECTS:
    // m1,m2,m3,m4,pitch,roll,pcorr,rcorr
    Serial.print(telemetry.m1); Serial.print(",");
    Serial.print(telemetry.m2); Serial.print(",");
    Serial.print(telemetry.m3); Serial.print(",");
    Serial.print(telemetry.m4); Serial.print(",");
    Serial.print(telemetry.pitch); Serial.print(",");
    Serial.print(telemetry.roll); Serial.print(",");
    Serial.print(telemetry.pcorr); Serial.print(",");
    Serial.print(telemetry.rcorr);Serial.print(",");
    Serial.print(telemetry.wx); Serial.print(",");
    Serial.println(telemetry.wy);
  }
}

void setup() {
  Serial.begin(9600);
  delay(3000);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();   // ✅ IMPORTANT for clean ESP-NOW start
  Serial.println(WiFi.macAddress());
  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW Init Failed!");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(onDataRecv);

  Serial.println("✅ ESP-01 Telemetry Receiver Ready");
}

void loop() {
  // Nothing needed here — ESP-NOW runs via callback
}
