#include <volume_indicator.h>

VolumeIndicator::VolumeIndicator(int brightness)
    : _currentBrightness(brightness) {}

// void VolumeIndicator::setup() {
//      FastLED.addLeds<VOLUME_RING_LED_TYPE, VOLUME_RING_LED_PIN, VOLUME_LED_COLOR_ORDER>(_leds, VOLUME_RING_LED_COUNT);

//      FastLED.setBrightness(_currentBrightness);
// }

void VolumeIndicator::setup() {

    FastLED.addLeds<WS2812, VOLUME_RING_LED_PIN, GRB>(
        _leds,
        VOLUME_RING_LED_COUNT
    ).setRgbw(RgbwDefault());

    FastLED.setBrightness(100);

    fill_solid(
        _leds,
        VOLUME_RING_LED_COUNT,
        CRGB::Red
    );

    FastLED.show();
}

void VolumeIndicator::setAllLEDs(const RGB_t &color) {
    Serial.println("Setting volume LEDs to " + color.name);
    setAllLEDs(color.r, color.g, color.b);
}

void VolumeIndicator::setAllLEDs(uint8_t rValue, uint8_t gValue, uint8_t bValue) {
    for (int i = 0; i < VOLUME_RING_LED_COUNT; i++) {
        _leds[i].setRGB(rValue, gValue, bValue);
    }
    FastLED.show();
}

void VolumeIndicator::update() {
    // FastLED.show();
    Serial.print("Current brightness: ");
    Serial.println(FastLED.getBrightness());
}