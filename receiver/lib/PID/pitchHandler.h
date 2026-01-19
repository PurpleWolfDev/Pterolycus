#ifndef PITCHHANDLER_H
#define PITCHHANDLER_H

extern float pitchCorr, pitchInt, anglePitchInt, anglePitchCorr;

void pidPitch(float setpoint);
void anglepidPitch(float setpoint);

#endif