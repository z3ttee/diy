#include <Arduino.h>
#include "BluetoothManager.h"
#include "I2SManager.h"

/* Pin definitions */
const int BT_TOGGLE_BUTTON_PIN = GPIO_NUM_4;

/* Class Instances */
I2SPins i2sPins = {GPIO_NUM_27, GPIO_NUM_26, GPIO_NUM_25};
I2SManager i2sManager(i2sPins);
BluetoothManager bluetoothManager(BT_TOGGLE_BUTTON_PIN);

/* Code performed at startup */
void setup()
{
  Serial.begin(115200);

  i2sManager.begin();
  bluetoothManager.begin(i2sManager);
}

/* Main loop executed repeatedly */
void loop()
{
  bluetoothManager.update();
  delay(5);
}
