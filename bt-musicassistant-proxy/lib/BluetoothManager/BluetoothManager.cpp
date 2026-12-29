#include "BluetoothManager.h"

BluetoothManager::BluetoothManager(int toggle_button_pin)
    : _toggle_button_pin(toggle_button_pin)
{
}

void BluetoothManager::begin(I2SManager &i2s_manager)
{
    pinMode(_toggle_button_pin, INPUT_PULLUP);

    _a2dp.set_output(i2s_manager.getI2S());
    _a2dp.set_discoverability(ESP_BT_NON_DISCOVERABLE);
    _a2dp.start("BT Empfänger Musicassistant");
}

void BluetoothManager::update()
{
    int state = digitalRead(_toggle_button_pin);
    if (state != _curr_button_state)
    {
        _last_debounce_ms = millis();
        _curr_button_state = state;
    }

    if ((millis() - _last_debounce_ms) > 50 && state != _prev_button_state)
    {
        _prev_button_state = state;
        if (state == LOW)
        {
            _discoverable_since_ms = millis();
            if (!_is_discoverable)
            {
                setDiscoverable(true);
            }
        }
    }

    if (_is_discoverable && (millis() - _discoverable_since_ms) >= DISCOVERABLE_DURATION_MS)
    {
        setDiscoverable(false);
    }

    if (_is_discoverable && _a2dp.is_connected())
    {
        Serial.println("Device connected");
        setDiscoverable(false);
    }
}

bool BluetoothManager::isDiscoverable()
{
    return _is_discoverable;
}

void BluetoothManager::setDiscoverable(bool discoverable)
{
    _is_discoverable = discoverable;
    _a2dp.set_discoverability(discoverable ? ESP_BT_GENERAL_DISCOVERABLE : ESP_BT_NON_DISCOVERABLE);
    Serial.println(discoverable ? "Bluetooth discoverable for 30s" : "Bluetooth hidden");
}
