#include <string>
#include "indicator_test.hpp"

static bool pin_is_output = false;
static bool pin_level     = !LED_INDICATOR_ON_STATE;

extern "C" void gpio_set_pin_output(uint8_t pin) {
    if (pin == LED_INDICATOR_PIN) pin_is_output = true;
}

extern "C" void gpio_write_pin(uint8_t pin, bool level) {
    if (pin == LED_INDICATOR_PIN) pin_level = level;
}

std::string indicator_shows() {
    return pin_is_output && pin_level == LED_INDICATOR_ON_STATE ? "on" : "off";
}

using testing::StartsWith;

static const std::string FLASH        = "off, on 60, off";
static const std::string DOUBLE_FLASH = "off, on 60, off 60, on 60, off";
static const std::string SLOW_BLINK   = "off, on 150, off 150, on 150, off 150, on 150";

class LedTest : public IndicatorTest {};

TEST_F(LedTest, BlinksAtPowerUp) {
    keyboard_post_init_user();
    EXPECT_EQ(watch(""), "off, on 150, off 150, on 150, off 150, on 150, off");
}

TEST_F(LedTest, IsOffWhileTyping) {
    EXPECT_EQ(watch("the [ts]e cafP(e) S(y)"), "off");
}

TEST_F(LedTest, IsOnInCapsWord) {
    EXPECT_EQ(watch("[sn]ab"), "off, on");
    EXPECT_EQ(watch(" "), "on, off");
}

TEST_F(LedTest, DoesNotShowCapsLock) {
    set_caps_lock(true);
    EXPECT_EQ(watch("ab"), "off");
    set_caps_lock(false);
}

TEST_F(LedTest, BlinksWhileShiftIsArmed) {
    EXPECT_THAT(watch("[rts]"), StartsWith(SLOW_BLINK));
    play("a");
    EXPECT_EQ(watch(""), "off");
}

TEST_F(LedTest, FlashesTwiceWhenAutocorrectFixesAWord) {
    EXPECT_EQ(watch("afther"), DOUBLE_FLASH);
}

TEST_F(LedTest, FlashesOnToggles) {
    for (const std::string toggle : {"<bsp>([ldp])", "<bsp>([kmc])"}) {
        EXPECT_EQ(watch(toggle), DOUBLE_FLASH) << toggle << " turns it off";
        EXPECT_EQ(watch(toggle), FLASH) << toggle << " turns it on";
    }
    // From the macOS shortcuts to the Linux ones, and back.
    EXPECT_EQ(watch("<bsp>([fou])"), DOUBLE_FLASH);
    EXPECT_EQ(watch("<bsp>([fou])"), FLASH);
}

TEST_F(LedTest, GoesBackToCapsWordAfterAFlash) {
    play("[sn]");
    EXPECT_EQ(watch("afther"), "on, off 60, on 60, off 60, on");
    EXPECT_EQ(watch(" "), "on, off");
}

TEST_F(LedTest, GoesBackToTheBlinkAfterAFlash) {
    play("[rts]");
    idle_for(1000);
    watch("<bsp>([fou])");
    EXPECT_THAT(watch(""), testing::HasSubstr("on 150, off 150, on 150"));
    play("a");
    EXPECT_EQ(watch(""), "off");
}
