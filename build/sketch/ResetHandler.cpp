#line 1 "/home/runner/work/aether/aether/ResetHandler.cpp"
// ResetHandler.cpp

#include "ResetHandler.h"
#include "Config.h"

#ifdef UNIT_TEST
#include "WiFiHandlerMock.h"
#else
#include "WiFiHandler.h"
#endif

ResetHandler::ResetHandler(WiFiHandler& wifiHandler)
    : _wifiHandler(wifiHandler) {}

void ResetHandler::checkFactoryResetButton() {
    if (digitalRead(BUTTON_PIN) != LOW) {
        return;
    }

    Serial.println(F(">> Holding button at boot; keep holding for factory reset..."));
    const unsigned long startTime = millis();

    while (digitalRead(BUTTON_PIN) == LOW &&
           (millis() - startTime) < FACTORY_RESET_HOLD_MS) {
        delay(10);
    }

    if ((millis() - startTime) < FACTORY_RESET_HOLD_MS) {
        Serial.println(F(">> Button released before factory reset threshold."));
        return;
    }

    Serial.println(F("!!! FACTORY RESET: Clearing Wi-Fi credentials !!!"));
    _wifiHandler.resetSettings();

    delay(RESET_DELAY_MS);
    ESP.reset();
    delay(5000); // Safety delay (should not be reached)
    return;      // Do not continue startup if reset is mocked or delayed
}
