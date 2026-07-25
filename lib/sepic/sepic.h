#ifndef SEPIC_H
#define SEPIC_H

#define SEPIC_MOSFET 7
#define MOSFET_REG OCR4B

#define V_BATT A1
#define I_BATT A2
#define T_BATT A3

#include <Arduino.h>

const float TARGET_VOLTAGE = 14.6;
const float TARGET_CURRENT = 0.3;

const float PWM_MIN = 8;
const float PWM_MAX = 127;

extern float Kp_v, Ki_v, Kd_v;
extern float Kp_i, Ki_i, Kd_i;

extern float errSumV, lastErrV;
extern float errSumI, lastErrI;

extern unsigned long lastTime;

void setupSepic();

int readBatteryVoltage();
int readBatteryCurrent();
int readBatteryTemp();

void updatePID();

#endif