#include <Arduino.h>

unsigned long now = 0.0;
unsigned long elapsedTime = 0.0;
unsigned long prevTime = 0.0;

double computePID(double input) {
    now = millis();
    elapsedTime = (double)(now - prevTime);
    double output = 0.0;
    return output;
}


void setup() {
    Serial.begin(9600);
}

void loop() {
    Serial.write("UwU");
}