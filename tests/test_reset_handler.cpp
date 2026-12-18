#include <cassert>
#include <iostream>

#include "Arduino.h"
#include "EEPROM.h"
#include "WiFiHandlerMock.h"

unsigned long mock_millis = 0;

unsigned long millis() { return mock_millis; }
void delay(unsigned long ms) { mock_millis += ms; }
void pinMode(int pin, int mode) {}
void digitalWrite(int pin, int val) {}

SerialMock Serial;
WiFiMock WiFi;
EEPROMMock EEPROM;
ESPClass ESP;

void ESPClass::reset() { resetCount++; }

#include "../ResetHandler.h"

namespace {
const int BOOT_COUNT_ADDR = 0;
const int LAST_BOOT_TIME_ADDR = 1;

void seedEeprom(byte bootCount, unsigned long lastBootTime) {
    EEPROM.put(BOOT_COUNT_ADDR, bootCount);
    EEPROM.put(LAST_BOOT_TIME_ADDR, lastBootTime);
}
} // namespace

void test_normal_boot_does_not_reset() {
    std::cout << "Running test_normal_boot_does_not_reset..." << std::endl;

    mock_millis = 1000;
    ESP.resetCount = 0;
    seedEeprom(6, 0);

    WiFiHandler wifi;
    ResetHandler resetHandler(wifi);
    resetHandler.checkPowerCycles();

    assert(wifi.resetSettingsCount == 0);
    assert(ESP.resetCount == 0);
}

void test_reset_requires_threshold() {
    std::cout << "Running test_reset_requires_threshold..." << std::endl;

    mock_millis = 1000;
    ESP.resetCount = 0;
    seedEeprom(5, 900);

    WiFiHandler wifi;
    ResetHandler resetHandler(wifi);
    resetHandler.checkPowerCycles();

    assert(wifi.resetSettingsCount == 0);
    assert(ESP.resetCount == 0);
}

void test_rapid_boot_triggers_wifi_reset() {
    std::cout << "Running test_rapid_boot_triggers_wifi_reset..." << std::endl;

    mock_millis = 1000;
    ESP.resetCount = 0;
    seedEeprom(6, 900);

    WiFiHandler wifi;
    ResetHandler resetHandler(wifi);
    resetHandler.checkPowerCycles();

    assert(wifi.resetSettingsCount == 1);
    assert(ESP.resetCount == 1);

    byte bootCount = 255;
    unsigned long lastBootTime = 1;
    EEPROM.get(BOOT_COUNT_ADDR, bootCount);
    EEPROM.get(LAST_BOOT_TIME_ADDR, lastBootTime);
    assert(bootCount == 0);
    assert(lastBootTime == 0);
}

int main() {
    test_normal_boot_does_not_reset();
    test_reset_requires_threshold();
    test_rapid_boot_triggers_wifi_reset();

    std::cout << "All ResetHandler tests passed!" << std::endl;
    return 0;
}
