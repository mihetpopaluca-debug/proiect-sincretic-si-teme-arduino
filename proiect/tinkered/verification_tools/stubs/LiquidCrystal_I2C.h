#pragma once
#include <string>
class LiquidCrystal_I2C{public:
 std::string rows[2];int row=0,col=0;bool initialized=false;
 LiquidCrystal_I2C(int,int,int){}
 void begin(int,int){initialized=true;} void init(){initialized=true;} void backlight(){}
 void setCursor(int c,int r){col=c;row=r;if(c==0)rows[r].clear();}
 void print(const char* s){rows[row]+=s;}void print(char c){rows[row]+=c;}
};
