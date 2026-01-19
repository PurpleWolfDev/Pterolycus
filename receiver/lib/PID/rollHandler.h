#ifndef ROLLHANDLER_H
#define ROLLHANDLER_H

extern float rollCorr, rollInt, angleRollInt, angleRollCorr;

void pidRoll(float setpoint);
void anglepidRoll(float setpoint);

#endif