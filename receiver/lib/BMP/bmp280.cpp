#include <Arduino.h>
#include <Wire.h>
float pressure = 0;

uint16_t dig_T1;
int16_t  dig_T2;
int16_t  dig_T3;
// Pressure calibration
uint16_t dig_P1;
int16_t  dig_P2;
int16_t  dig_P3;
int16_t  dig_P4;
int16_t  dig_P5;
int16_t  dig_P6;
int16_t  dig_P7;
int16_t  dig_P8;
int16_t  dig_P9;

void initializeBMP() {
  Wire1.begin(33, 32);
  Wire1.beginTransmission(0x76);
  Wire1.write(0xF4);     
  Wire1.write(0x27);     
  Wire1.endTransmission();
  if (Wire1.endTransmission() != 0) Serial.println("BMP not found");
  else Serial.println("initialized");
}


int32_t t_fine;

int32_t compensate_T(int32_t adc_T) {
  int32_t var1, var2;

  var1 = ((((adc_T >> 3) - ((int32_t)dig_T1 << 1))) * dig_T2) >> 11;
  var2 = (((((adc_T >> 4) - (int32_t)dig_T1) *
            ((adc_T >> 4) - (int32_t)dig_T1)) >> 12) *
            dig_T3) >> 14;

  t_fine = var1 + var2;

  return (t_fine * 5 + 128) >> 8;  // temperature in 0.01 °C
}

uint32_t compensate_P(int32_t adc_P) {
  int64_t var1, var2, p;

  var1 = ((int64_t)t_fine) - 128000;
  var2 = var1 * var1 * (int64_t)dig_P6;
  var2 = var2 + ((var1 * (int64_t)dig_P5) << 17);
  var2 = var2 + (((int64_t)dig_P4) << 35);

  var1 = ((var1 * var1 * (int64_t)dig_P3) >> 8) +
         ((var1 * (int64_t)dig_P2) << 12);
  var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)dig_P1) >> 33;

  if (var1 == 0) return 0;  // safety

  p = 1048576 - adc_P;
  p = (((p << 31) - var2) * 3125) / var1;

  var1 = ((int64_t)dig_P9 * (p >> 13) * (p >> 13)) >> 25;
  var2 = ((int64_t)dig_P8 * p) >> 19;

  p = ((p + var1 + var2) >> 8) + (((int64_t)dig_P7) << 4);
  return (uint32_t)p;  // Pascals
}

void calculatePressure() {
  Wire.beginTransmission(0x76);
  Wire.write(0xF7);           
  Wire.endTransmission();

  Wire.requestFrom(0x76, 6);

  uint8_t p_msb = Wire.read();
  uint8_t p_lsb = Wire.read();
  uint8_t p_xlsb = Wire.read();
  uint8_t t_msb = Wire.read();
  uint8_t t_lsb = Wire.read();
  uint8_t t_xlsb = Wire.read();
  int32_t adc_P = ((int32_t)p_msb << 12) |
          ((int32_t)p_lsb << 4)  |
          (p_xlsb >> 4);
  int32_t adc_T = ((int32_t)t_msb << 12) |
          ((int32_t)t_lsb << 4)  |
          (t_xlsb >> 4);
          Serial.print("adc_T = ");
Serial.println(adc_T);
Serial.print("adc_P = ");
Serial.println(adc_P);
      float temp = compensate_T(adc_T);
      pressure = compensate_P(adc_P);
      Serial.print("TEMP = ");
      Serial.println(temp);
      Serial.print("Pressure = ");
      Serial.println(pressure);
}

// dont touch this its beyond understanding, bosch maths

