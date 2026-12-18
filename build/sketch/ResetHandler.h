#line 1 "/home/runner/work/aether/aether/ResetHandler.h"
// ResetHandler.h

#ifndef RESET_HANDLER_H
#define RESET_HANDLER_H

#include <Arduino.h>

// Forward declaration to avoid circular dependency.
class WiFiHandler;

class ResetHandler {
public:
    /**
     * @brief Construct a factory reset handler.
     * @param wifiHandler Reference to the WiFiHandler used to clear credentials.
     */
    explicit ResetHandler(WiFiHandler& wifiHandler);

    /**
     * @brief Check for the hold-button-at-boot factory reset gesture.
     *
     * Blocks briefly during startup while the button is held. If the button is
     * held for FACTORY_RESET_HOLD_MS, saved Wi-Fi credentials are cleared and
     * the device restarts into the configuration portal.
     */
    void checkFactoryResetButton();

private:
    WiFiHandler& _wifiHandler;
};

#endif
