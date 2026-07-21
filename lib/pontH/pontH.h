
#ifndef PONTH_H
#define PONTH_H

#define ALI_PIN 2
#define AHI_PIN 3
#define BLI_PIN 4
#define BHI_PIN 5

#define POT_PIN A0
#define SW_PIN 22

#include <Arduino.h>

extern int currentSide;

void setupPontH();

int readPot();

int readSwitch();

void updateDutyCycle(int dutyCycle);

void changeSide(int side);

void stopALL();

#endif