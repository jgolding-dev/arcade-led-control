#include <Arduino.h>
#include <pins.h>
#include <led_layout.h>
#include <fastled_config.h>
#include <FastLED.h>

class VolumeIndicator {
private:
    CRGB _leds[VOLUME_RING_LED_COUNT];
    uint8_t _volume = 0;
    int _currentBrightness;
    bool _muted = false;

public:
    VolumeIndicator(int brightness);

    void setup();
    void setAllLEDs(const RGB_t &color);
    void setAllLEDs(uint8_t rValue, uint8_t gValue, uint8_t bValue);
    void update();

    void setVolume(uint8_t volume, bool muted) {
        _volume = constrain(volume, 0, 100);
        _muted = muted;

        render();
    }

    void render() {
        if (_muted) {
            fill_solid(
                _leds,
                VOLUME_RING_LED_COUNT,
                CRGB::Black
            );
            return;
        }

        uint8_t litCount =
            (_volume * VOLUME_RING_LED_COUNT + 50) / 100;

        for (uint8_t i = 0; i < VOLUME_RING_LED_COUNT; i++) {
            _leds[i] = (i < litCount)
                ? CRGB(180, 180, 180)
                : CRGB::Black;
        }
    }

    uint8_t getVolume() const {
        return _volume;
    }

    bool isMuted() const {
        return _muted;
    }
};
