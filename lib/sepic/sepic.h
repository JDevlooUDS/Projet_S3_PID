#ifndef SEPIC_H
#define SEPIC_H

#define SEPIC_MOSFET 6

#define V_BATT A1
#define I_BATT A2
#define T_BATT A3

#include <Arduino.h>

void setupSepic();

int readBatteryVoltage();
int readBatteryCurrent();
int readBatteryTemp();

void updateSepicDuty(int dutyCycle);

#endif