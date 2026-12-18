#line 1 "/home/runner/work/aether/aether/tests/test_reset_handler.cpp"
#include <cassert>
#include <iostream>

#include "Arduino.h"
#include "WiFiHandlerMock.h"
#include "../Config.h"

unsigned long mock_millis = 0;
int mock_button_release_at = -1; // Milliseconds; -1 means the button stays held.

unsigned long millis() { return mock_millis; }
void delay(unsigned long ms) { mock_millis += ms; }
void pinMode(int pin, int mode) {}
void digitalWrite(int pin, int val) {}

int digitalRead(int pin) {
    if (mock_button_release_at >= 0 &&
        mock_millis >= static_cast<unsigned long>(mock_button_release_at)) {
        return HIGH;
    }
    return LOW;
}

SerialMock Serial;
WiFiMock WiFi;
ESPClass ESP;

void ESPClass::reset() { resetCount++; }

#include "../ResetHandler.h"

namespace {
void resetMocks() {
    mock_millis = 0;
    mock_button_release_at = -1;
    ESP.resetCount = 0;
}
} // namespace

void test_no_reset_when_button_is_not_held() {
    std::cout << "Running test_no_reset_when_button_is_not_held..." << std::endl;
    resetMocks();
    mock_button_release_at = 0;

    WiFiHandler wifi;
    ResetHandler resetHandler(wifi);
    resetHandler.checkFactoryResetButton();

    assert(wifi.resetSettingsCount == 0);
    assert(ESP.resetCount == 0);
    assert(mock_millis == 0);
}

void test_short_hold_does_not_reset() {
    std::cout << "Running test_short_hold_does_not_reset..." << std::endl;
    resetMocks();
    mock_button_release_at = 100;

    WiFiHandler wifi;
    ResetHandler resetHandler(wifi);
    resetHandler.checkFactoryResetButton();

    assert(wifi.resetSettingsCount == 0);
    assert(ESP.resetCount == 0);
    assert(mock_millis < FACTORY_RESET_HOLD_MS);
}

void test_hold_at_boot_triggers_factory_reset() {
    std::cout << "Running test_hold_at_boot_triggers_factory_reset..." << std::endl;
    resetMocks();

    WiFiHandler wifi;
    ResetHandler resetHandler(wifi);
    resetHandler.checkFactoryResetButton();

    assert(wifi.resetSettingsCount == 1);
    assert(ESP.resetCount == 1);
    assert(mock_millis >= FACTORY_RESET_HOLD_MS);
}

int main() {
    test_no_reset_when_button_is_not_held();
    test_short_hold_does_not_reset();
    test_hold_at_boot_triggers_factory_reset();

    std::cout << "All ResetHandler tests passed!" << std::endl;
    return 0;
}
