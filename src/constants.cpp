#include "flight_controller.h"

double KP_ROLL = 4.0, KI_ROLL = 0.1, KD_ROLL = 18.0;
double KP_PITCH = 4.0, KI_PITCH = 0.1, KD_PITCH = 18.0;
double KP_YAW = 4.0, KI_YAW = 0.1, KD_YAW = 18.0;
double KP_ALTITUDE = 2.0, KI_ALTITUDE = 0.05, KD_ALTITUDE = 10.0;
double KP_POSITION = 1.0, KI_POSITION = 0.01, KD_POSITION = 5.0;
    
double D_FILTER_ALPHA = 0.95;

const int MAX_THROTTLE = 2000;
const int MIN_THROTTLE = 1000;
const int HOVER_THROTTLE = 1500;
const int ARMING_THROTTLE = 1700;
