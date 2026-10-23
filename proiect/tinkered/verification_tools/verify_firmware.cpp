#include <Arduino.h>
#include <Wire.h>
#include <EEPROM.h>
#include <limits>
uint32_t testTime=100;int rawPins[32],levels[32],modes[32],pwms[32];
SerialMock Serial;WireMock Wire;EepromMock EEPROM;
void delay(unsigned long n){testTime+=n;}
#include "../src/main.cpp"
int passed=0,total=0;
void check(bool value,const char* label){++total;passed+=value;printf("%s %s\n",value?"PASS":"FAIL",label);}
void reset(){testTime=100;for(int i=0;i<32;i++){rawPins[i]=51;levels[i]=HIGH;modes[i]=INPUT;pwms[i]=0;}loadDefaults(cfg);phase=PHASE_IDLE;errorCode=ERR_NONE;controlValid=monitorValid=false;loopStallLatched=i2cFaultLatched=lcdAvailable=lcdAddrAck=false;heaterPwm=0;pidI=0;lastInput=25;lastSensorMs=lastPidMs=lastControlValidMs=lastMonitorValidMs=0;Serial.log.clear();Wire.ack[LCD_I2C_ADDR]=true;}
int main(){
 puts("Host mocked-IO checks of actual source; delay advances test clock. Not hardware/native simulation.");
 reset();setup();loop();check(phase==PHASE_IDLE&&!loopStallLatched,"Healthy LCD startup must not trip its own stall limit");
 reset();setup();check(sensorFreshForStart(),"Sensor freshness is armed after the diagnostic page");
 reset();setup();testTime+=2000;loop();check(phase==PHASE_ERROR&&errorCode==ERR_LOOP_STALL&&heaterPwm==0,"A genuine post-startup loop stall remains fail-off");
 reset();Wire.ack[LCD_I2C_ADDR]=false;setup();startRun();check(i2cFaultLatched&&phase==PHASE_ERROR&&errorCode==ERR_I2C_LCD&&heaterPwm==0,"Absent LCD ACK locks Start off");
 reset();setup();testTime+=200;updateSensor();startRun();rawPins[A0]=0;testTime+=200;updateSensor();check(phase==PHASE_ERROR&&heaterPwm==0,"Invalid A0 faults while A1 remains valid");
 reset();rawPins[A1]=0;setup();startRun();check(phase==PHASE_ERROR&&heaterPwm==0,"Missing A1 blocks Start");
 reset();setup();testTime+=200;updateSensor();cfg.kp=18;cfg.ki=1;cfg.kd=0;lastPidMs=0;pidI=0;uint8_t out=computePid(40,25,COOL_HEAT_MAX_PWM);check(out<=COOL_HEAT_MAX_PWM&&pidI==0,"COOL cap participates in anti-windup");
 reset();levels[10]=HIGH;modes[10]=OUTPUT;shuntRelease();check(levels[10]==LOW&&modes[10]==INPUT,"D10 release disables pull-up latch");
 printf("%d/%d checks passed\n",passed,total);return passed==total?0:1;
}
