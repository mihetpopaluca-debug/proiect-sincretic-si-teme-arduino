#pragma once
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <string>
#include <sstream>
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2
#define A0 14
#define A1 15
#define HEX 16
#define F(x) x
extern uint32_t testTime;
extern int rawPins[32],levels[32],modes[32],pwms[32];
inline uint32_t millis(){return testTime;}
inline int analogRead(int p){return rawPins[p];}
inline int digitalRead(int p){return levels[p];}
inline void pinMode(int p,int m){modes[p]=m;}
inline void digitalWrite(int p,int v){levels[p]=v;}
inline void analogWrite(int p,int v){pwms[p]=v;}
inline char* dtostrf(double v,signed char w,unsigned char p,char* b){std::sprintf(b,"%*.*f",w,p,v);return b;}
struct SerialMock{
 std::string log;void begin(int){}
 void println(){log+='\n';}
 template<class T>void print(T v){std::ostringstream s;s<<v;log+=s.str();}
 void print(uint8_t v){print(unsigned(v));}
 template<class T>void print(T v,int){print(v);}
 template<class T>void println(T v){print(v);log+='\n';}
 template<class T>void println(T v,int radix){if(radix==HEX){std::ostringstream s;s<<std::hex<<unsigned(v);log+=s.str();log+='\n';}else println(v);}
};
extern SerialMock Serial;
