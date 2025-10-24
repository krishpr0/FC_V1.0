// This File consists of all the configuration that are used in this project

#ifndef CONFIG_H
#define CONFIG_H

#include <Adafruit_MPU6050.h>
#include <Adafruit_BMP280.h>


//uncomment one
#define RC_PROTOCOL PPM_PIN
//#define RC_PROTOCOL SBUS  
//#define RC_PROTOCOL CRSF

//Pin Config

#define PPM_PIN 4
#define ESC1_PIN 5 // Front Left 
#define ESC2_PIN 18 // Front Right
#define ESC3_PIN 19  //Rear right
#define ESC4_PIN 23 // Rear Left
#define GPS_RX 16
#define GPS_TX 17
#define I2C_SDA 21 // Default ESP32 I2C
#define I2C_SCL 22

//Receivers Pin Config

#define ROLL_CH 1
#define PITCH_CH 2
#define THROTTLE_CH 3
#define YAW_CH 4
#define AUX1_CH 5 // Arm Switch >1700 to arm <1300 to disarm
#define AUX2_CH 6 // Flight Mode Switch >1700 for Hover (alt + pos hold) mode <1300 for Manual mode

//This is already define in the main header
enum FlightMode { MANUAL, HOVER, RTH };

#define ARM_THRESHOLD 1700
#define DISARM_THRESHOLD 1300
#define MODE_HOVER_THRESHOLD 1700
#define IDLE_THROTTLE_THRESHOLD 1100

#define MPU_ACCEL_RANGE MPU6050_RANGE_8_G
#define MPU_GYRO_RANGE MPU6050_RANGE_500_DEG
#define MPU_BANDWIDTH MPU6050_BAND_21_HZ

#define BMP_MODE Adafruit_BMP280::MODE_NORMAL
#define BMP_TEMP_OVERSAMPLING Adafruit_BMP280::SAMPLING_X2
#define BMP_FILTER Adafruit_BMP280::FILTER_X16
#define BMP_STANDBYTIME Adafruit_BMP280::STANDBY_MS_500
#define SEA_LEVEL_PRESSURE 1013.25 // hPa, adjust to your location I aint got ur location

#define GPS_BAUD 9600
#define GPS_PROTOCOL SERIAL_8N1

#define FILTER_SMAPLE_RATE 100.0 // Hz

extern double KP_ROLL, KI_ROLL, KD_ROLL;
extern double KP_PITCH, KI_PITCH, KD_PITCH;
extern double KP_YAW, KI_YAW, KD_YAW;
extern double KP_ALT, KI_ALT, KD_ALT;
extern double KP_POS, KI_POS, KD_POS;

extern double D_FILTER_ALPHA;

extern double RTH_ALTITUDE; // in meters
extern double RTH_YAW_GAIN;


#define RC_MIN 1000
#define RC_MAX 2000
#define RC_NEUTRAL 1500
#define ROLL_PITCH_SCALE_DEG -45.0, 45.0 // degrees, This values depend upon your 
#define YAW_SCALE_DEG_S -135.0, 135.0 // degrees,


#define LOOP_DELAY_MS 10

#define GPS_VALID_FIXES_MIN 6
#define ALT_HOLD_TOLERANCE 1.0
#define POS_HOLD_TOLERANCE 5.0

#endif