#include <volume_indicator.h>

VolumeIndicator::VolumeIndicator(int brightness)
    : _currentBrightness(brightness) {}

void VolumeIndicator::setup() {
     FastLED.addLeds<VOLUME_RING_LED_TYPE, VOLUME_RING_LED_PIN, VOLUME_LED_COLOR_ORDER>( _leds, VOLUME_RING_LED_COUNT).setRgbw(RgbwDefault::value());

     FastLED.setBrightness(_currentBrightness);
}

void VolumeIndicator::setAllLEDs(const RGB_t &color) {
    setAllLEDs(color.r, color.g, color.b);
}

void VolumeIndicator::setAllLEDs(uint8_t rValue, uint8_t gValue, uint8_t bValue) {
    for (int i = 0; i < VOLUME_RING_LED_COUNT; i++) {
        _leds[i].setRGB(rValue, gValue, bValue);
    }
    // FastLED.show();
}

void VolumeIndicator::update() {
    FastLED.show();
}