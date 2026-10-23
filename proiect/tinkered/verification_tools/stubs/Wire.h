#pragma once
#include <cstdint>
#define WIRE_HAS_TIMEOUT 1
struct WireMock{bool ack[128]{};int address=0;void begin(){} void setClock(uint32_t){} void setWireTimeout(uint32_t,bool){} void beginTransmission(int a){address=a;}int endTransmission(){return ack[address]?0:2;}};
extern WireMock Wire;
