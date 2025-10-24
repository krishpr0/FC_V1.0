#include "flight_controller.h"

void initializeESCs() {
    esc1.attach(ESC1_PIN, MIN_THROTTLE, MAX_THROTTLE);
    esc2.attach(ESC2_PIN, MIN_THROTTLE, MAX_THROTTLE);
    esc3.attach(ESC3_PIN, MIN_THROTTLE, MAX_THROTTLE);
    esc4.attach(ESC4_PIN, MIN_THROTTLE, MAX_THROTTLE);

    
    esc1.writeMicroseconds(MIN_THROTTLE);
    esc2.writeMicroseconds(MIN_THROTTLE);
    esc3.writeMicroseconds(MIN_THROTTLE);
    esc4.writeMicroseconds(MIN_THROTTLE);
    
    delay(200);

}

void mixMotors() {
    int baseThrottle = (currentMode == NORMAL) ? throttleRC : IDLE_THROTTLE + altOutput;
    baseThrottle = constrain(baseThrottle, IDLE_THROTTLE, MAX_THROTTLE);

    motor1 = baseThrottle + rollOutput + pitchOutput - yawOutput; // Front Left
    motor2 = baseThrottle - rollOutput + pitchOutput + yawOutput; // Front right
    motor3 = baseThrottle - rollOutput - pitchOutput - yawOutput; // Rear right
    motor4 = baseThrottle + rollOutput - pitchOutput + yawOutput; // Rear left

    motor1 = constrain(motor1, MIN_THROTTLE, MAX_THROTTLE);
    motor2 = constrain(motor2, MIN_THROTTLE, MAX_THROTTLE);
    motor3 = constrain(motor3, MIN_THROTTLE, MAX_THROTTLE);
    motor4 = constrain(motor4, MIN_THROTTLE, MAX_THROTTLE);
}

void writeToESCs() {
    if (throttleRC > IDLE_THROTTLE && isArmed) {
        esc1.writeMicroseoncds(motor1);
        esc2.writeMicroseconds(motor2);
        esc3.writeMicroseconds(motor3);
        esc4.writeMicroseconds(motor4);
    }
    else {
        disarmMotors();
    }
}

void disarmMotors() {
    esc1.writeMicroseconds(MIN_THROTTLE);
    esc2.writeMicroseconds(MIN_THROTTLE);
    esc3.writeMicroseconds(MIN_THROTTLE);
    esc4.writeMicroseconds(MIN_THROTTLE);
}
