#include <string>
#include "indicator_test.hpp"

extern "C" {
#include "rgblight_drivers.h"
}

struct Colour {
    bool red, green, blue;
};

static Colour next_colour = {};
static Colour colour      = {};

// Stands in for the WS2812 LED, which changes colour when flushed. Its
// brightness is left out, the firmware keeps it at the minimum.
extern "C" const rgblight_driver_t rgblight_driver = {
    .init      = [] {},
    .set_color = [](int, uint8_t r, uint8_t g, uint8_t b) { next_colour = {r > 0, g > 0, b > 0}; },
    .set_color_all = [](uint8_t r, uint8_t g, uint8_t b) { next_colour = {r > 0, g > 0, b > 0}; },
    .flush         = [] { colour = next_colour; },
};

std::string indicator_shows() {
    static const char *const names[] = {"off",  "red",     "green", "yellow",
                                        "blue", "magenta", "cyan",  "white"};
    return names[colour.red + 2 * colour.green + 4 * colour.blue];
}

static const std::string FLASH        = "white, blue 250, white";
static const std::string DOUBLE_FLASH = "white, blue 250, white 250, blue 250, white";

class RgbTest : public IndicatorTest {};

TEST_F(RgbTest, IsWhiteWhileTyping) {
    EXPECT_EQ(watch("the [ts]e cafP(e) S(y)"), "white");
}

TEST_F(RgbTest, IsRedInCapsWord) {
    EXPECT_EQ(watch("[sn]ab"), "white, red");
    EXPECT_EQ(watch(" "), "red, white");
}

TEST_F(RgbTest, IsRedInCapsLock) {
    set_caps_lock(true);
    EXPECT_EQ(watch("ab"), "red");
    // Caps Word ends before Caps Lock does.
    EXPECT_EQ(watch("[sn]ab "), "red");
    set_caps_lock(false);
    EXPECT_EQ(watch(""), "white");
}

TEST_F(RgbTest, IsGreenWhileShiftIsArmed) {
    EXPECT_EQ(watch("[rts]"), "white, green");
    EXPECT_EQ(watch("a"), "green, white");
}

TEST_F(RgbTest, FlashesTwiceWhenAutocorrectFixesAWord) {
    EXPECT_EQ(watch("afther"), DOUBLE_FLASH);
}

TEST_F(RgbTest, FlashesOnToggles) {
    for (const std::string toggle : {"<bsp>([ldp])", "<bsp>([kmc])"}) {
        EXPECT_EQ(watch(toggle), DOUBLE_FLASH) << toggle << " turns it off";
        EXPECT_EQ(watch(toggle), FLASH) << toggle << " turns it on";
    }
    // From the macOS shortcuts to the Linux ones, and back.
    EXPECT_EQ(watch("<bsp>([fou])"), DOUBLE_FLASH);
    EXPECT_EQ(watch("<bsp>([fou])"), FLASH);
}

TEST_F(RgbTest, GoesBackToRedAfterAFlash) {
    play("[sn]");
    EXPECT_EQ(watch("afther"), "red, blue 250, red 250, blue 250, red");
    EXPECT_EQ(watch(" "), "red, white");
}
