#line 1 "/home/runner/work/aether/aether/aether.ino"
#include <Arduino.h>
#include <EEPROM.h>
#include "Config.h"
#include "ResetHandler.h"
#include "SystemController.h"

// --- Global Instances ---
PMSensor pmSensor(PM_SENSOR_RX_PIN, PM_SENSOR_SET_PIN);
DHTSensor dhtSensor(DHT_PIN);
OLEDDisplay oled(OLED_SDA_PIN, OLED_SCL_PIN);
RGBLEDHandler led(WS2812_PIN); 
WiFiHandler wifi;
BlynkHandler blynk;
ButtonHandler button(BUTTON_PIN);
ResetHandler resetHandler(wifi);

SystemController controller(pmSensor, dhtSensor, oled, led, wifi, blynk, button);

#line 19 "/home/runner/work/aether/aether/aether.ino"
void setup();
#line 32 "/home/runner/work/aether/aether/aether.ino"
void loop();
#line 19 "/home/runner/work/aether/aether/aether.ino"
void setup() {
    Serial.begin(115200);
    EEPROM.begin(512);

    // Hold the button during boot to clear Wi-Fi credentials.
    button.setup();
    resetHandler.checkFactoryResetButton();

    controller.setup();
    
    Serial.println(F("--- System Initialized ---"));
}

void loop() {
    controller.update();
    delay(20); 
}

