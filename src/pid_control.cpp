#include "flight_controller.h"

void intializePIDs() {
    rollPID.SetMode(AUTOMATIC);
    pitchPID.SetMode(AUTOMATIC);
    yawPID.SetMode(AUTOMATIC);
    altPID.SetMode(AUTOMATIC);
    posLatPID.SetMode(AUTOMATIC);
    posLonPID.SetMode(AUTOMATIC);
}
    void computePIDs() {
    rollPID.Compute();
    pitchPID.Compute();
    yawPID.Compute();
    if(currentMode != NORMAL) {
        altPID.Compute();
        if(currentMode == HOVER || currentMode == RTH) {
            posLatPID.Compute();
            posLonPID.Compute();
        }
    }
}

void applyDFiltering() {
    rollOutput = prevRollOutput * D_FILTER_ALPHA + rollOutput * (1 - D_fILTER_ALPHA);
    prevRollOutput = rollOutput;

    pitchOutput = prevPitchOutput * D_FILTER_ALPHA + pitchOutput * (1 - D_fILTER_ALPHA);
    prevPitchOutput = pitchOutput;

    yawOutput = prevYawOutput * D_FILTER_ALPHA + yawOutput * (1 - D_fILTER_ALPHA);
    prevYawOutput = yawOutput;

    if (currentMode != NORMAL) {
        altOutput = prevAltOutput * D_FILTER_ALPHA + altOutput * (1 - D_fILTER_ALPHA);
        prevAltOutput = altOutput;

        if (currentMode == HOVER || currentMode == RTH) {
            posLatOutput = prevPosLatOutput * D_FILTER_ALPHA + posLatOutput * (1 - D_fILTER_ALPHA);
            prevPosLatOutput = posLatOutput;

            posLonOutput = prevPosLonOutput * D_FILTER_ALPHA + posLonOutput * (1 - D_fILTER_ALPHA);
            prevPosLonOutput = posLonOutput;
        }
    }
}   