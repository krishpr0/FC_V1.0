//For now it can only manage MPU6050, BMP280, NEO-6M
// Reminder : Add magnetometer and add a lot more support

#include "flight_controller.h"


void initialize I2C() {
    Wire.begin();

}

void intializeSensors() {
    if(!mpu.begin()) {
        Serial.println("Failed to find MPU6050");
        while(1);
    }

    mpu.setAccelerometerRange(MPU6050_RANGE_6_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandWidth(MPU6050_BAND_21_HZ);

    if(!bmp.begin())    {
        Serial.println("Failed to find BMP280"); //reminder - fix the output
        while (1);   
    }
    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL, Adafruit_BMP280::SAMPLING_X2, Adafruit_BMP280::SAMPLING_X16, Adafruit_BMP280::FILTER_X16, Adafruit_BMP280::STANDBY_MS_500);

    GPSSerial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);
}

void readSensors()  {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);
  
    filter.updateIMU(g.gyro.x, g.gyro.y, g.gyro.z, a.acceleration.x, a.acceleration.y, a.acceleration.z);
    rollInput = filter.getRoll();
    pitchInput = filter.getPitch(); //not sure wether this is gonna be stable for not, reminder :- IF not stable try adding mag 
    yawInput = filter.getYAW();

    altInput = bmp.readAltitude(1013.25);
}

void readGPS(){
    while (GPSSerial.avaiable() > 0) {
        gps.encode(GPSSerial.read());
    }
    if (gps.location.isVaild()) {
        latInput = gps.location.lat();
        lonInput = gps.location.lon();
    }
}

void initializeFilter() {
    filter.begin(100); //This is not the excat sample rate, adjust it accordingly, for now its 100Hz
}