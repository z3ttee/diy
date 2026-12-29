#pragma once
#include <Arduino.h>
#include "BluetoothA2DPSink.h"
#include "I2SManager.h"

class BluetoothManager
{
public:
    BluetoothManager(int toggle_button_pin);
    void begin(I2SManager &i2s_manager);
    bool isDiscoverable();
    void update();

private:
    BluetoothA2DPSink _a2dp;

    const int _toggle_button_pin;
    bool _is_discoverable = false;
    unsigned long _discoverable_since_ms = 0;
    static const unsigned long DISCOVERABLE_DURATION_MS = 30000;

    int _curr_button_state = HIGH;
    int _prev_button_state = HIGH;
    unsigned long _last_debounce_ms = 0;

    void setDiscoverable(bool discoverable);
};
