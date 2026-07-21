#include "sepic.h"

void setupSepic() {
    pinMode(SEPIC_MOSFET,OUTPUT);
    pinMode(V_BATT,INPUT);
    pinMode(I_BATT,INPUT);
    pinMode(T_BATT,INPUT);
}

int readBatteryVoltage() {
    return analogRead(V_BATT);
}

int readBatteryCurrent() {
    return analogRead(I_BATT);
}

int readBatteryTemp() {
    return analogRead(T_BATT);
}

void updateSepicDuty(int dutyCycle) {
    analogWrite(SEPIC_MOSFET, dutyCycle);
}