#pragma once
#include <cstring>
struct EepromMock{unsigned char bytes[1024]{};unsigned writes=0;
 unsigned char read(int a){return bytes[a];}
 template<class T>void get(int a,T& x){std::memcpy(&x,bytes+a,sizeof x);}
 template<class T>void put(int a,const T& x){std::memcpy(bytes+a,&x,sizeof x);++writes;}};
extern EepromMock EEPROM;
