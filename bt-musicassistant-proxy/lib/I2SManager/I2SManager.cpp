#include "I2SManager.h"

I2SManager::I2SManager(I2SPins pins)
{
    this->_pins = pins;
    this->_i2s.setPins(pins.sck, pins.ws, pins.sdout);
}

void I2SManager::begin()
{
    if (!this->_i2s.begin(I2S_MODE_STD, 44100, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO, I2S_STD_SLOT_BOTH, I2S_ROLE_MASTER))
    {
        Serial.println("Failed to initialize I2S!");
        while (1)
            delay(1000);
    }
}

I2SClass &I2SManager::getI2S()
{
    return this->_i2s;
}
