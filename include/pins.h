#ifndef pins_h
#define pins_h

#include <Arduino.h>

// ---------------- Output ---------------- //
// clang-format off
#define ACCENT_DATA_PIN                   18
#define OPTIONS_BUTTONS_DATA_PIN          17
#define VOLUME_RING_LED_PIN               16

#define PLAYER1_BUTTONS_DATA_PIN          28
#define PLAYER1_JOY_DATA_PIN              27

#define P1_LS_MODE_PIN                    21
#define P1_DP_MODE_PIN                    19
#define P1_RS_MODE_PIN                    20

#define PLAYER2_BUTTONS_DATA_PIN          26
#define PLAYER2_JOY_DATA_PIN              22     

#define REC_BUTTON_LED_PIN                7
#define P2_LS_MODE_PIN                    8
#define P2_DP_MODE_PIN                    9
#define P2_RS_MODE_PIN                    10

// ---------------- Input ---------------- //

#define P1_UART_RX_PIN                    1
#define P2_UART_RX_PIN                    5

#define DISPLAY_SCK_PIN                   2
#define DISPLAY_MOSI_PIN                  3
#define DISPLAY_CS_PIN                    0
#define DISPLAY_DC_PIN                    4
#define DISPLAY_RST_PIN                   6

#define ROTARY_SW_PIN                     12
#define ROTARY_DT_PIN                     13
#define ROTARY_CLK_PIN                    14

#define PWR_LED_SIGNAL                    15
// clang-format on
// ---------------- Groups ---------------- //

class Pins {
  public:
    static void initPins() {
        // Options
        pinMode(OPTIONS_BUTTONS_DATA_PIN, OUTPUT);
        pinMode(REC_BUTTON_LED_PIN, OUTPUT);

        // Player 1
        pinMode(PLAYER1_BUTTONS_DATA_PIN, OUTPUT);
        pinMode(PLAYER1_JOY_DATA_PIN, OUTPUT);

        // Player 2
        pinMode(PLAYER2_BUTTONS_DATA_PIN, OUTPUT);
        pinMode(PLAYER2_JOY_DATA_PIN, OUTPUT);

        // Volume knob
        pinMode(VOLUME_RING_LED_PIN, OUTPUT);

        // Joystick Modes
        pinMode(P1_LS_MODE_PIN, OUTPUT);
        pinMode(P1_DP_MODE_PIN, OUTPUT);
        pinMode(P1_RS_MODE_PIN, OUTPUT);
        pinMode(P2_LS_MODE_PIN, OUTPUT);
        pinMode(P2_DP_MODE_PIN, OUTPUT);
        pinMode(P2_RS_MODE_PIN, OUTPUT);

        // Accent Lighting
        pinMode(ACCENT_DATA_PIN, OUTPUT);

        // Display Output
        pinMode(DISPLAY_SCK_PIN, OUTPUT);
        pinMode(DISPLAY_MOSI_PIN, OUTPUT);
        pinMode(DISPLAY_CS_PIN, OUTPUT);
        pinMode(DISPLAY_DC_PIN, OUTPUT);
        pinMode(DISPLAY_RST_PIN, OUTPUT);

        // Rotary Input
        pinMode(ROTARY_SW_PIN, INPUT_PULLUP);
        pinMode(ROTARY_DT_PIN, INPUT_PULLUP);
        pinMode(ROTARY_CLK_PIN, INPUT_PULLUP);
        pinMode(PWR_LED_SIGNAL, INPUT_PULLUP);
    }
};

#endif