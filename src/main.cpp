#include <pontH.h>
#include <sepic.h>

void updateOutputVoltage() {
    int dutyCycle = readEncoder() / 4;
    updateDutyCycle(dutyCycle);
}

void updateRotationSide() {
    int side = readSwitch();
    if (side != currentSide) changeSide(side);
}

void updateCharger() {
    updatePID();
}

typedef struct task {
    void (*run)(void);
    uint32_t interval_ms;
    uint32_t last_ms;
} task;

static task tasks[] = {
    {updateOutputVoltage, 100, 0},
    {updateRotationSide, 100, 0},
    {updateCharger, 10, 0}
};

int getArraySize(task array[]) {
    return sizeof(array)/sizeof(array[0]);
}

void setup() {
    setupPontH();
    setupSepic();
}

void loop() {
    uint32_t now = millis();
    for (int i = 0; i < getArraySize(tasks); i++) {
        if (now - tasks[i].last_ms >= tasks[i].interval_ms) {
            tasks[i].last_ms = now;
            tasks[i].run();
        }
    }
}