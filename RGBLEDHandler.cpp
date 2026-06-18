#include "RGBLEDHandler.h"

#ifndef IRAM_ATTR
  #define IRAM_ATTR __attribute__((section(".text")))
#endif

RGBLEDHandler::RGBLEDHandler(int pin) : _strip(1, pin, NEO_GRB + NEO_KHZ800) {}

void RGBLEDHandler::setup() {
    pinMode(15, OUTPUT); // Explicitly set D8/GPIO15
    digitalWrite(15, LOW);
    _strip.begin();
    _strip.setBrightness(50);
    _strip.show();
}

void RGBLEDHandler::setLEDColor(uint32_t hex) {
    _strip.setPixelColor(0, hex);
    _strip.show();
}

void RGBLEDHandler::turnOff() {
    setLEDColor(0);
}

void RGBLEDHandler::setColor(uint32_t hex) {
    setLEDColor(hex);
}

void RGBLEDHandler::startupSequence() {
    uint32_t colors[] = {0xFF0000, 0x00FF00, 0x0000FF, 0xFFFF00, 0x00FFFF, 0xFF00FF};
    for (int i = 0; i < 6; i++) {
        setLEDColor(colors[i]);
        delay(200);
    }

    // Quick white flash to signal ready
    setLEDColor(0xFFFFFF);
    delay(300);
    turnOff();
}

void RGBLEDHandler::updateLED(float pm2_5) {
    uint32_t color = getColorForConcentration(pm2_5);
    setLEDColor(color);
}

uint32_t RGBLEDHandler::getColorForConcentration(float pm2_5) {
    if (pm2_5 < 0) return C_BLUE;
    
    if (pm2_5 <= 30)       return C_GREEN;
    if (pm2_5 <= 60)       return C_YELLOW;
    if (pm2_5 <= 90)       return C_ORANGE;
    if (pm2_5 <= 120)      return C_PINK;
    if (pm2_5 <= 250)      return C_PURPLE;
    
    return C_RED;
}
