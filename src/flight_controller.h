#ifndef FLIGHT_CONTROLLER_H
#define FLIGHT_CONTROLLER_H

#include <config.h>
#include <Wire.h>
#include <ESP32Servo.h>
#include <PID_v1.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_BMP280.h>
#include <TinyGPS++.h>
#include <PPMReader.h>
#include <MadgwickAHRS.h>
#if RC_PROTOCOL == SBUS
#include <SBUS.h>
#elif RC_PROTOCOL == CRSF
#include <CRSFforArduino.h>
#endif


/* these are already defined in the config.h 
idk why i coded it again i was sleepy and now i am too lazy and dont wanna remove it
#define PPM_PIN 4
#define ESC_PIN_1 5
#define ESC_PIN_2 18
#define ESC_PIN_3 19
#define ESC_PIN_4 23
#define GPS_RX 16
#define GPS_TX 17

#define ROLL_CH 1
#define PITCH_CH 2
#define YAW_CH 4
#define THROTTLE_CH 3
#define AUX1_CH 5 // ARM SWITCH
#define AUX2_CH 6 //MODE SWITCH BETWEEN NORMAL AND HOVER

enum FlightMode { NORMAL, HOVER, RTH };
*/

extern double KP_ROLL, KI_ROLL, KD_ROLL;
extern double KP_PITCH, KI_PITCH, KD_PITCH;
extern double KP_YAW, KI_YAW, KD_YAW;
extern double KP_ALT, KI_ALT, KD_ALT;
extern double KP_POS, KI_POS, KD_POS;

extern double D_FILTER_ALPHA;

extern const int MIN_THROTTLE;
extern const int MAX_THROTTLE;
extern const int IDLE_THROTTLE;


//Objects
extern Adafruit_MPU6050 mpu;
extern Adafruit_BMP280 bmp;
extern TinyGPSPlus gps;
extern PPMReader ppm;
extern Madgwick filter;
extern Servo esc1, esc2, esc3, esc4;
extern HardwareSerial GPSSerial;
#if RC_PROTOCOL == PPM
extern PPMReader ppm;
#if RC_PROTOCOL == SBUS
extern SBUS rcSerial;
#if RC_PROTOCOL == CRSF
extern CRSF rcSerial;
#endif

extern double rollInput, pitchInput, yawInput;
extern double rollSetpoint, pitchSetpoint, yawSetpoint;
extern double rollOutput, pitchOutput, yawOutput;
extern double altInput, altSetpoint, altOutput;
exter double latInput, latSetpoint, latOutput, lonInput, lonSetpoint, lonOutput;

extern PID rollPID, pitchPID, yawPID, altPID, posLatPID, posLonPID;

extern double homeLat, homeLon;
extern bool homeSet;
extern bool isArmed;
extern FlightMode currentMode;

extern double prevRollOutput, prevPitchOutput, prevYawOutput;
extern double prevAltOutput, prevLatOutput, prevLonOutput;

extern int motor1, motor2, motor3, motor4;
extern int throttleRC;

extern  int rollRC, pitchRC, yawRC, throttleRC;
extern int aux1, aux2;

void initializeSystem();
void readRCInputs();
void determineArmStatus();
void disarmMotors();
void determineMode();
void readSensors();
void readGPS();
void setHomeIfNeeded();
void updateSetpoints();
void computePIDs();
void applyDFilering();
void mixMotors();
void writeToESCs();
void intiializeI2C();
void initializeSensors();
void initializePPM();
void initialzieESCs();
void initializePIDs();
void initializeFilter();

#endif
