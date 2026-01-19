#ifndef BMP280_H
#define BMP280_H

extern float pressure;
extern int32_t t_fine, p_fine;


void initializeBMP();
void calculatePressure();
int32_t compensate_T(int32_t);
int32_t compensate_P(int32_t);
#endif