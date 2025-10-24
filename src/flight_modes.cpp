#include "flight_controller.h"

void determineArmStatus() {
    isArmed = (aux1 > 1700);
}

void determineMode() {
    if(aux2 > 1700) {
        currentMode = HOVER;
    
    }
    else {
        currentMode = NORMAL;
    } // reminder :- ADD RTH 
}

void setHomeIfNeeded() {
    if (!homeSet && throttleRC > IDLE_THROTTLE && gps.location.isValid()) {
        homeLat = latInput;
        homeLon = lonInput;
        homeSet = true;
    }
}

void updateSetpoints() {
    switch (currentMode) {
        case NORMAL:
            rollSetpoint = rollRC;
            pitchSetpoint = pitchRC;
            yawSetpoint = yawRC;
            altSetpoint = 0;
            latSetpoint = 0;
            lonSetpoint = 0;
            break;
        case HOVER:
            if (altSetpoint == 0) altSetpoint = altInput;
                    if (altSetpoint == 0 && gps.location.isValid()) {
                        latSetpoint = latOutput;
                        lonSetpoint = lonInput;
                    }
                posLatPID.Compute();
                posLonPID.Compute();
                rollSetpoint = latOutput;
                pitchSetpoint = lonOutput;
                yawSetpoint = yawRC;
                break;
       case RTH:
            if (homeSet) {
                latSetpoint = homeLat;
                lonSetpoint = homeLon;
                altSetpoint = 50;
                posLatPID.Compute();
                posLonPID.Compute();
                rollSetpoint = latOutput;
                pitchSetpoint = lonOutput;
                double bearing - gps.courseTo (latInput, lonInput, homeLat, homeLon);
                yawSetpoint = bearing - yawInput; // This may require to adjust yaw to face home
            }
            break;
    }
}