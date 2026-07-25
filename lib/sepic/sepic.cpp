#include "sepic.h"

float Kp_v = 10.0f, Ki_v = 0.3f, Kd_v = 0.0f;
float Kp_i = 12.0f, ki_i = 0.6f, Kd_i = 0.0f;

float errSumV = 0.0f, lastErrV = 0.0f;
float errSumI = 0.0f, lastErrI = 0.0f;

unsigned long lastTime = 0;

void setupSepic() {
    pinMode(SEPIC_MOSFET,OUTPUT);
    pinMode(V_BATT,INPUT);
    pinMode(I_BATT,INPUT);
    pinMode(T_BATT,INPUT);

    MOSFET_REG = 0;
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

void updatePID() {
    unsigned long now = millis();
    float dt = (now - lastTime) / 1000.0f;
    lastTime = now;

    int voltage = readBatteryVoltage();
    int current = readBatteryCurrent();

    //Calcul PID CV
    float err_v = TARGET_VOLTAGE - voltage;
    errSumV += err_v * dt;
    float i_term_v = Ki_v * errSumV;
    i_term_v = constrain(i_term_v, 0.0, PWM_MAX);

    if (Ki_v > 0) {
        errSumV = i_term_v / Ki_v;
    }

    float d_err_v = (err_v - lastErrV) / dt;
    lastErrV = err_v;
    float pwm_cv = (Kp_v * err_v) + i_term_v + (Kd_v * d_err_v);


    //Calcul PID CC
    float err_i = TARGET_CURRENT - current;
    errSumI += err_i * dt;

    float i_term_i = Ki_i * errSumI;
    i_term_v = constrain(i_term_i, 0.0, PWM_MAX);

    if (Ki_i > 0) {
        errSumI = i_term_i / Ki_i;
    }

    float d_err_i = (err_i - lastErrI) / dt;
    lastErrI = err_i;
    float pwm_cc = (Kp_i * err_i) + i_term_i + (Kd_i * d_err_i);

    
    float dutyTarget = min(pwm_cc, pwm_cv);
    dutyTarget = constrain(dutyTarget, PWM_MIN, PWM_MAX);

    MOSFET_REG = (uint16_t)dutyTarget;
    
}
