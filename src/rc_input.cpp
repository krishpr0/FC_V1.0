#include "flight_controller.h"
#include "config.h"

#if RC_PROTOCOL == SBUS
SBUS rcSerial(Serial1);
#elif RC_PROTOCOL == CRSF
CRSF rcSerial;
#endif


void initializeRC() {

    #if RC_PROTOCOL == SBUS
        rcSerial.begin();
        #elif RC_PROTOCOL == CRSF
        rcSerial.begin(Serial1, RC_RX_PIN, -1, false, false);
#endif
}

void initializePPM() {

#if RC_PROTOCOL == PPM
    ppm.begin();
    #endif
}
//Still left to fill the values
void readRCInput(){
 #if RC_PROTOCOL == PPM
  rollRC = map(ppm.latestValidChannelValue(ROLL_CH, RC_NEUTRAL), RC_MIN, RC_MAX, ROLL_PITCH_MIN_DEG, ROLL_PITCH_MAX_DEG);
  pitchRC = map(ppm.latestValidChannelValue(PITCH_CH, RC_NEUTRAL), RC_MIN, RC_MAX, ROLL_PITCH_MIN_DEG, ROLL_PITCH_MAX_DEG);
  throttleRC = ppm.latestValidChannelValue(THROTTLE_CH, RC_MIN);
  yawRC = map(ppm.latestValidChannelValue(YAW_CH, RC_NEUTRAL), RC_MIN, RC_MAX, YAW_MIN_DEG_S, YAW_MAX_DEG_S);
  aux1 = ppm.latestValidChannelValue(AUX1_CH, RC_MIN);
  aux2 = ppm.latestValidChannelValue(AUX2_CH, RC_MIN);

    #elif RC_PROTOCOL == SBUS
  if (rcSerial.read()) {
    uint16_t* channels = rcSerial.getChannel();
    if (!rcSerial.getFailsafe()) {
      rollRC = map(channels[ROLL_CH-1], RC_MIN, RC_MAX, ROLL_PITCH_MIN_DEG, ROLL_PITCH_MAX_DEG);
      pitchRC = map(channels[PITCH_CH-1], RC_MIN, RC_MAX, ROLL_PITCH_MIN_DEG, ROLL_PITCH_MAX_DEG);
      throttleRC = channels[THROTTLE_CH-1];
      yawRC = map(channels[YAW_CH-1], RC_MIN, RC_MAX, YAW_MIN_DEG_S, YAW_MAX_DEG_S);
      aux1 = channels[AUX1_CH-1];
      aux2 = channels[AUX2_CH-1];
    } else {
      throttleRC = RC_MIN; // Failsafe: disarm
      aux1 = DISARM_THRESHOLD;
    }
  }

    #elif RC_PROTOCOL == CRSF 
        if (rcSerial.update()) {
            rollRC = map(rcSerial.getChannel(ROLL_CH), RC_MIN, RC_MAX, ROLL_PITCH,MIN_DEG, ROLL_PITCH_MAX_DEG);
            pitchRC = map(rcSerial.getChannel(PITCH_CH), RC_MIN, RC_MAX, ROLL_PITCH_MIN_DEG, ROLL_PITCH_MAX_DEG);
            throttleRC = rcSerial.getChannel(THROTTLE_CH);
            yawRC = map(rcSerial.getChannel(YAW_CH), RC_MIN, RC_MAX, Yaw_MIN_DEG_S, YAW_MAX_DEG_S);
            aux1 = rcSerial.getChannel(AUX1_CH);
            aux2 = rcSerial.getChannel(AUX2_CH);
            
            if(!rcSerial.isLinkUp()) {
              throttleRC = RC_MIN;
              aux1 = DISARM_THRESHOLD;
            }
        }
#endif
}
