#include "flight_controller.h"

//Objects
Adafruit_MPU6050 mpu;
Adafruit_BMP280 bmp;
TinyGPSPlus gps;
PPMReader ppm(PPM_PIN, 6);
Servo esc1, esc2, esc3, esc4;
Madgwick filter;
HardwareSerial GPSSerial(2);


//PID Controlling 
double rollInput, pitchInput, yawInput;
double rollSetpoint, pitchSetpoint, yawSetpoint;
double rollOutput, pitchOutput, yawOutput;
double altInput, altSetpoint, altOutput;
double latInput, lonInput, latSetpoint, lonSetpoint, latOutput, lonOutput;

PID rollPID(&rollInput, &rollOutput, &rollSetpoint, KP_ROLL, KI_ROLL, KD_ROLL, DIRECT);
PID pitchPID(&pitchInput, &pitchOutput, &pitchSetpoint, KP_PITCH, KI_PITCH, KD_PITCH, DIRECT);
PID yawPID(&yawInput, &yawOutput, &yawSetpoint, KP_YAW, KI_YAW, KD_YAW, DIRECT);
PID altPID(&altInput, &altOutput, &altSetpoint, KP_ALT, KI_ALT, KD_ALT, DIRECT);
PID posLatPID(&latInput, &latOutput, &latSetpoint, KP_POS, KI_POS, KD_POS, DIRECT);
PID posLonPID(&lonInput, &lonOutput, &lonSetpoint, KP_POS, KI_POS, KD_POS, DIRECT);


//Variabls for Pos and Flight
double homeLat, homeLon;
bool homeSet = false;
bool isArmed = false;
FlightMode currentMode  = NORMAL;

//Filtered outputs
double prevRollOutput = 0, prevPitchOutput = 0, prevYawOutput = 0;
double prevAltOutput = 0, prevlatOutput = 0, prevLonOutput = 0;

//Motor
int motor1, motor2, motor3, motor4;
int throttleRC;


//Recevier values
int rollRC, pitchRC, yawRC, aux1, aux2;
