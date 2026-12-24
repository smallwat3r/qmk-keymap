#pragma once

#include <sstream>
#include <string>
#include <vector>
#include "typist.hpp"

extern "C" {
#include "deferred_exec.h"
#include "led.h"
#include "timer.h"

void set_time(uint32_t t);
}

// What the indicator shows now: "on", "off" or a colour. Each indicator's test
// reads it from its own fake hardware.
std::string indicator_shows();

// Types on the real keymap, like Typist, and watches the indicator meanwhile.
class IndicatorTest : public Typist {
   public:
    // Called every millisecond.
    static void tick() {
        clock()                 = timer_read32();
        const std::string shown = indicator_shows();
        if (seen().empty() || seen().back().shown != shown) {
            seen().push_back({shown, 0});
        }
        ++seen().back().ms;
    }

   protected:
    void SetUp() override {
        // QMK's clock restarts with each test, but deferred execution would then
        // wait for the time it last ran at.
        set_time(clock());
        Typist::SetUp();
    }

    // The computer turns Caps Lock on or off. The simulator stops at an empty
    // led_set(), this makes the call that the one of QMK makes.
    void set_caps_lock(bool on) {
        led_t leds     = {};
        leds.caps_lock = on;
        led_update_kb(leds);
    }

    // All that the indicator shows while typing keys and for a second after, with
    // its length in ms, as in "off, on 60, off 60, on 60, off". The first and the
    // last have none, they also last outside of the watch.
    std::string watch(const std::string &keys) {
        seen().clear();
        play(keys);
        idle_for(1000);
        std::ostringstream text;
        for (size_t i = 0; i < seen().size(); ++i) {
            if (i > 0) text << ", ";
            text << seen()[i].shown;
            if (i > 0 && i + 1 < seen().size()) text << " " << seen()[i].ms;
        }
        return text.str();
    }

   private:
    struct Sight {
        std::string shown;
        unsigned    ms;
    };

    static std::vector<Sight> &seen() {
        static std::vector<Sight> seen;
        return seen;
    }

    static uint32_t &clock() {
        static uint32_t clock = 0;
        return clock;
    }
};

// QMK calls this at the end of every loop. Its main loop, which the simulator
// does without, also runs deferred execution.
extern "C" void housekeeping_task_user(void) {
#ifdef DEFERRED_EXEC_ENABLE
    deferred_exec_task();
#endif
    IndicatorTest::tick();
}
