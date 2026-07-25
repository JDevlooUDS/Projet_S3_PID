
#ifndef PONTH_H
#define PONTH_H

#define ALI_PIN 2
#define AHI_PIN 3
#define BLI_PIN 5
#define BHI_PIN 6

#define ALI_REG OCR3B
#define AHI_REG OCR3A
#define BLI_REG OCR3C
#define BHI_REG OCR4A 

#define CLK 23
#define DT 24
#define SW_PIN 22

#include <Arduino.h>

extern int currentSide;
extern int counter;
extern int currentStateCLK;
extern int lastStateCLK;

const int MAX_ENCODER_VALUE = 1000;

void setupPontH();

int readEncoder();

int readSwitch();

void updateDutyCycle(int dutyCycle);

void changeSide(int side);

void stopALL();

#endif