#line 1 "/home/runner/work/aether/aether/OTAHandler.cpp"
#include "OTAHandler.h"
#include "Config.h"
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266httpUpdate.h>
#include <WiFiClientSecureBearSSL.h>
#include <ArduinoJson.h>
#include <memory>

OTAHandler::OTAHandler() : _lastCheck(0), _oled(nullptr), _led(nullptr), _active(false) {}

void OTAHandler::setup(OLEDDisplay* oled, RGBLEDHandler* led) {
    _oled = oled;
    _led = led;
}

void OTAHandler::handle() {
    if (WiFi.status() != WL_CONNECTED) {
        // Log periodically even if not connected to show it's alive
        static unsigned long lastWiFiLog = 0;
        if (millis() - lastWiFiLog > 30000) {
            Serial.println(F("OTA: WiFi not connected, skipping check."));
            lastWiFiLog = millis();
        }
        return;
    }

    unsigned long now = millis();
    if (_lastCheck == 0 || (now - _lastCheck >= OTA_CHECK_INTERVAL)) {
        _lastCheck = now;
        checkForUpdates();
    }
}

void OTAHandler::beginUpdateUI(const char* version, const char* builtAt, const char* notes) {
    _active = true;
    if (_led) _led->setColor(0x0000FF); // Blue for update (turns on even if muted)
    if (_oled) _oled->showUpdateScreen(version, builtAt, notes);
}

void OTAHandler::endUpdateUI() {
    _active = false;
}

void OTAHandler::checkForUpdates() {
    Serial.println(F("Checking for updates..."));

    String firmwareUrl;
    String newVersion;
    String builtAt;
    String notes;
    bool updateAvailable = false;

    {
        std::unique_ptr<BearSSL::WiFiClientSecure> client(new BearSSL::WiFiClientSecure);
        client->setInsecure();

        HTTPClient https;
        if (https.begin(*client, OTA_MANIFEST_URL)) {
            https.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
            int httpCode = https.GET();
            if (httpCode == HTTP_CODE_OK) {
                String payload = https.getString();

                StaticJsonDocument<512> doc;
                DeserializationError error = deserializeJson(doc, payload);

                if (!error) {
                    const char* versionValue = doc["version"];
                    const char* url = doc["url"];
                    const char* builtAtValue = doc["built_at"];
                    const char* notesValue = doc["notes"];

                    if (versionValue && strcmp(versionValue, FIRMWARE_VERSION) != 0) {
                        Serial.print(F("New version available: "));
                        Serial.println(versionValue);

                        if (url) {
                            firmwareUrl = String(url);
                            newVersion = String(versionValue);
                            if (builtAtValue) builtAt = String(builtAtValue);
                            if (notesValue) notes = String(notesValue);
                            updateAvailable = true;
                        } else {
                            Serial.println(F("Error: Firmware URL missing in manifest."));
                        }
                    } else {
                        Serial.println(F("Firmware is up to date."));
                    }
                } else {
                    Serial.print(F("JSON parsing failed: "));
                    Serial.println(error.f_str());
                }
            } else {
                Serial.print(F("HTTPS GET failed, error: "));
                Serial.println(https.errorToString(httpCode).c_str());
            }
            https.end();
        } else {
            Serial.println(F("Unable to connect to manifest URL"));
        }
    } // client and https go out of scope here, freeing heap

    if (updateAvailable) {
        beginUpdateUI(newVersion.c_str(), builtAt.c_str(), notes.c_str());
        delay(3000); // Give time to read version/date/notes before blocking download
        performUpdate(firmwareUrl.c_str());
    }
}

void OTAHandler::performUpdate(const char* firmwareUrl) {
    Serial.print(F("Starting OTA update from: "));
    Serial.println(firmwareUrl);

    if (_led) _led->setColor(0x0000FF); // Blue for update
    if (_oled) _oled->printMessage("Updating...", "Downloading...");

    std::unique_ptr<BearSSL::WiFiClientSecure> client(new BearSSL::WiFiClientSecure);
    client->setInsecure();

    // The update process is blocking and will reboot on success
    t_httpUpdate_return ret = ESPhttpUpdate.update(*client, firmwareUrl);

    switch (ret) {
        case HTTP_UPDATE_FAILED:
            Serial.printf("OTA update failed! Error (%d): %s\n", ESPhttpUpdate.getLastError(), ESPhttpUpdate.getLastErrorString().c_str());
            if (_oled) _oled->printMessage("Update failed", "Will retry");
            if (_led) _led->setColor(0xFF0000); // Red on failure
            delay(2000);
            endUpdateUI();
            break;
        case HTTP_UPDATE_NO_UPDATES:
            Serial.println(F("No updates available."));
            endUpdateUI();
            break;
        case HTTP_UPDATE_OK:
            Serial.println(F("OTA update successful! Rebooting..."));
            if (_oled) _oled->printMessage("Update OK", "Rebooting...");
            // Reboot follows; keep _active true so normal UI stays suppressed.
            break;
    }
}
