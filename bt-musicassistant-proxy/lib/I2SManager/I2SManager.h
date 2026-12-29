#include "ESP_I2S.h"
#pragma once

struct I2SPins
{
    int sck;
    int ws;
    int sdout;
};

class I2SManager
{
public:
    I2SClass &getI2S();
    I2SManager(I2SPins pins);
    void begin();

private:
    I2SClass _i2s;
    I2SPins _pins;
};