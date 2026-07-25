#include "pontH.h"

int currentSide = LOW;
int counter = 0;
int currentStateCLK;
int lastStateCLK;

void setupPontH() {
    pinMode(ALI_PIN, OUTPUT);
    pinMode(AHI_PIN, OUTPUT);
    pinMode(BLI_PIN, OUTPUT);
    pinMode(BHI_PIN, OUTPUT);

    pinMode(CLK, INPUT);
    pinMode(DT, INPUT);
    pinMode(SW_PIN, INPUT);
    currentSide = readSwitch();
    lastStateCLK = digitalRead(CLK);
    //Timer 3 -- pin 2,3,5
    TCCR3A = 0; TCCR3B = 0;
    TCCR3A = (1 << COM3A1) | (1 << COM3B1) | (1 << COM3C1) | (1 << WGM31);
    TCCR3B = (1 << WGM33) | (1 << WGM32);
    ICR3 = 159;             
    TCCR3B |= (1 << CS30);  

    //timer 4 -- pin 6,7
    TCCR4A = 0; TCCR4B = 0;
    TCCR4A = (1 << COM4A1) | (1 << COM4B1) | (1 << WGM41);
    TCCR4B = (1 << WGM43) | (1 << WGM42);
    ICR4 = 159;             
    TCCR4B |= (1 << CS40);  

    ALI_REG = 0;
    AHI_REG = 0;
    BLI_REG = 0;
    BHI_REG = 0;
}

int readEncoder() {
    currentStateCLK = digitalRead(CLK);

    if (currentStateCLK != lastStateCLK && currentStateCLK == 1) {
        if (digitalRead(DT) != currentStateCLK) {
            if (counter > 0) counter--;
        }
        else if (counter < MAX_ENCODER_VALUE) counter++;
    }
    lastStateCLK = currentStateCLK;
    return counter / 10;
}

int readSwitch() {
    return digitalRead(SW_PIN);
}

void updateDutyCycle(int dutyCycle) {
    //A side
    uint16_t value = (dutyCycle / 100.0) * 159;
    if (currentSide == LOW) {
            ALI_REG = value;
            AHI_REG = value;
    }
    //B side
    else {
        BLI_REG = value;
        BHI_REG = value;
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