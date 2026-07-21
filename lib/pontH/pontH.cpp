#include "pontH.h"

int currentSide = LOW;

void setupPontH() {
    pinMode(ALI_PIN, OUTPUT);
    pinMode(AHI_PIN, OUTPUT);
    pinMode(BLI_PIN, OUTPUT);
    pinMode(BHI_PIN, OUTPUT);

    pinMode(POT_PIN, INPUT);
    pinMode(SW_PIN, INPUT);

    currentSide = readSwitch();
}

int readPot() {
    return analogRead(POT_PIN);
}

int readSwitch() {
    return digitalRead(SW_PIN);
}

void updateDutyCycle(int dutyCycle) {
    //A side
    if (currentSide == LOW) {
        analogWrite(ALI_PIN, dutyCycle);
        analogWrite(AHI_PIN, dutyCycle);
    }
    //B side
    else {
        analogWrite(BLI_PIN, dutyCycle);
        analogWrite(BHI_PIN, dutyCycle);
    }
}

void changeSide(int side) {
    stopALL();
    currentSide = side;
    delay(10);
}

void stopALL() {
    analogWrite(ALI_PIN, 0);
    analogWrite(AHI_PIN, 0);
    analogWrite(BLI_PIN, 0);
    analogWrite(BHI_PIN, 0);
}