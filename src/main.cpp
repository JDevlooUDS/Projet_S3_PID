#include <pontH.h>
#include <sepic.h>

bool overheat = false;

void updateOutputVoltage() {
    int dutyCycle = readEncoder() / 4;
    updateDutyCycle(dutyCycle);
}

void updateRotationSide() {
    int side = readSwitch();
    if (side != currentSide) changeSide(side);
}

void verifyTemp() {
    if (readTemp > 0) {
        overheat = true;
        ALI_REG = 0;
        AHI_REG = 0;
        BLI_REG = 0;
        BHI_REG = 0;
        MOSFET_REG = 0;
    }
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
    {verifyTemp, 100, 0}
};

int getArraySize(task array[]) {
    return sizeof(array)/sizeof(array[0]);
}

void setup() {
    setupPontH();
    setupSepic();
}

void loop() {
    if (overheat) return;
    uint32_t now = millis();
    for (int i = 0; i < getArraySize(tasks); i++) {
        if (now - tasks[i].last_ms >= tasks[i].interval_ms) {
            tasks[i].last_ms = now;
            tasks[i].run();
        }
    }
    updateCharger();
}