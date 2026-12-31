#include <zone.h>

Accent::Accent(int brightness) : Zone(brightness) {}

void Accent::setup() {
    animationTypes   = ANIMATION_TYPES;
    currentAnimation = CUSTOM;
    FastLED.addLeds<ACCENT_LED_TYPE, ACCENT_DATA_PIN, ACCENT_LED_COLOR_ORDER>(_leds, ACCENT_LED_ZONE_COUNT);
    FastLED.setBrightness(_currentBrightness);
}

/**
 * Sets the brightness level (%) of all LED channels (R/G/B)
 * @param rValue the brightness value of the red channel
 * @param gValue the brightness value of the green channel
 * @param bValue the brightness value of the blue channel
 */
void Accent::setAllZone(uint8_t rValue, uint8_t gValue, uint8_t bValue) {
    Serial.println("Setting Accent LEDs");
    for (int i = 0; i < ACCENT_LED_ZONE_COUNT; i++) {
        _leds[i].r = rValue;
        _leds[i].g = gValue;
        _leds[i].b = bValue;
    }
    showLEDs();
}

/**
 * Fill the zone with the same hue, saturation, and brightness
 * @param hue the hue value for the color to fill the zone with
 */
void Accent::fillSolid(uint8_t hue) { fill_solid(_leds, ACCENT_LED_ZONE_COUNT, CHSV(hue, 255, 255)); }

/**
 * Fill the zone with a rainbow gradient
 * @param gHueValue the gradient value for the rainbow
 */
void Accent::fillRainbow(uint8_t gHueValue) {
    // The '7' at the end defines the color difference between adjacent LEDs
    fill_rainbow(_leds, ACCENT_LED_ZONE_COUNT, gHueValue, 7);
}