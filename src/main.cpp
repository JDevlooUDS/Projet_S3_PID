#include <pontH.h>
#include <sepic.h>

void updateOutputVoltage() {
    int dutyCycle = readPot() / 4;
    updateDutyCycle(dutyCycle);
}

void updateRotationSide() {
    int side = readSwitch();
    if (side != currentSide) changeSide(side);
}

typedef struct task {
    void (*run)(void);
    uint32_t interval_ms;
    uint32_t last_ms;
} task;

static task tasks[] = {
    {updateOutputVoltage, 500, 0},
    {updateRotationSide, 500, 0}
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