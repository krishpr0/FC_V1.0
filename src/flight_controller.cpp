#include "flight_controller.h"
#include "config.h"

void setup(){
    Serial.begin(115200);
    intializeSystem();
    Serial.println('Setup Complete');

}

void loop(){
    readRCInputs();
    determineArmStatus();
    if(isArmed){
        disarmMotors();
        return;
}

determineMode();
readSensors();
readGPS();
setHomeIfNeeded();
updateSetpoints();
computePIDs();
applyDFilering();
mixMotors();
writeToESCs();

delay(10);
}

void initializeSystem(){
  intiializeI2C();
  initializeSensors();
  initializePPM();
  initialzieESCs();
  initializePIDs();
  initializeFilter();
}