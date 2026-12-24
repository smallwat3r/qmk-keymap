#pragma once

#include <cctype>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include "host.hpp"
#include "test_common.hpp"

extern "C" {
#include "caps_word.h"
#include "features/host_os.h"
#include "keymap_introspection.h"
#include "sentence_case.h"

void erase_wlength_data(void);
void process_wlength(const uint16_t w_length);
}

// Types on the real keymap and reads what the computer receives. Keys are named
// after what they type on BASE:
//
//   abc     tap keys one after the other, a letter without a key by its combo
//   [un]    press keys together
//   P(e)    hold P while typing e
//   <ent>   Enter, also <tab>, <spc> and <bsp>, held as in <ent>(t)
//   ~       pause, long enough for Flow Tap to let the next key be held
class Typist : public TestFixture {
   protected:
    enum Computer { MAC, LINUX };

    void SetUp() override {
        for (uint8_t layer = 0; layer < keymap_layer_count(); ++layer) {
            for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
                for (uint8_t col = 0; col < MATRIX_COLS; ++col) {
                    const uint16_t keycode = keycode_at_keymap_location(layer, row, col);
                    add_key(KeymapKey(layer, col, row, keycode));
                }
            }
        }
        ON_CALL(m_driver, send_keyboard_mock(testing::_))
            .WillByDefault([this](report_keyboard_t &report) { m_host.receive(report); });
        eeconfig_update_user(0);
        host_os_init();
        plug_into(MAC);
    }

    void TearDown() override {
        idle_for(1000);
        EXPECT_TRUE(m_host.all_released()) << "a key is stuck";
        eeconfig_update_user(0);
    }

    // Goes through OS detection, with USB packets QMK recorded for each system.
    void plug_into(Computer computer) {
        static const std::map<Computer, std::vector<uint16_t>> packets = {
            {MAC, {0x02, 0x24, 0x02, 0x28, 0xFF}},
            {LINUX, {0xFF, 0xFF, 0xFF}},
        };
        erase_wlength_data();
        for (const uint16_t length : packets.at(computer)) {
            process_wlength(length);
        }
        os_detection_notify_usb_device_state_change(
            {.configure_state = USB_DEVICE_STATE_CONFIGURED});
        idle_for(1000);
    }

    // Returns the text typed by keys, on a keyboard with nothing typed before.
    std::string type(const std::string &keys) {
        layer_clear();
        clear_oneshot_mods();
        caps_word_off();
        play("<ent>~"); // Autocorrect starts a new word
        sentence_case_clear();
        m_host.clear();
        play(keys);
        idle_for(300);
        return m_host.text();
    }

    void play(const std::string &keys) {
        for (size_t i = 0; i < keys.size(); ++i) {
            char key = keys[i];
            if (key == '~') {
                idle_for(PAUSE_MS);
                continue;
            }
            if (key == '[') {
                const size_t end = closing(keys, i, ']');
                tap(keys.substr(i + 1, end - i - 1));
                i = end;
                continue;
            }
            if (key == ' ') {
                key = '_';
            } else if (key == '<') {
                const size_t end = closing(keys, i, '>');
                key              = thumb(keys.substr(i + 1, end - i - 1));
                i                = end;
            }
            if (i + 1 < keys.size() && keys[i + 1] == '(') {
                const size_t end  = closing(keys, i + 1, ')');
                const char   held = static_cast<char>(std::tolower(key));
                press(held);
                idle_for(HOLD_MS);
                play(keys.substr(i + 2, end - i - 2));
                release(held);
                idle_for(GAP_MS);
                i = end;
                continue;
            }
            const std::string combo = combo_for(key);
            tap(combo.empty() ? std::string(1, key) : combo);
        }
    }

    void press(char name) {
        const keypos_t key = position(name);
        press_key(key.col, key.row);
        run_one_scan_loop();
    }

    void release(char name) {
        const keypos_t key = position(name);
        release_key(key.col, key.row);
        run_one_scan_loop();
    }

    const Host &host() const {
        return m_host;
    }

   private:
    static constexpr unsigned TAP_MS   = 40;
    static constexpr unsigned GAP_MS   = 70;
    static constexpr unsigned HOLD_MS  = TAPPING_TERM + 30;
    static constexpr unsigned PAUSE_MS = 300;

    testing::NiceMock<TestDriver> m_driver;
    Host                          m_host;

    // A mistake in the test itself, QMK builds its tests without exceptions.
    [[noreturn]] static void fail_on(const std::string &mistake) {
        std::cerr << "bad test: " << mistake << std::endl;
        std::abort();
    }

    static keypos_t position(char name) {
        static const std::string rows[MATRIX_ROWS] = {
            " ldp  fou ",
            "wrtsgynaei",
            " kmc  h,. ",
            "\t_   \b\n   ",
        };
        for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
            const size_t col = rows[row].find(name);
            if (name != ' ' && col != std::string::npos) {
                return {.col = static_cast<uint8_t>(col), .row = row};
            }
        }
        fail_on(std::string("no key named ") + name);
    }

    // Letters and symbols of BASE that only a combo types.
    static std::string combo_for(char character) {
        static const std::map<char, std::string> combos = {
            {'z', "ldp"}, {'q', "dp"}, {'b', "rt"},  {'x', "km"},
            {'v', "tc"},  {'j', "mc"}, {'\'', "ne"}, {'-', "h,"},
        };
        const auto combo = combos.find(character);
        return combo == combos.end() ? "" : combo->second;
    }

    void tap(const std::string &names) {
        for (const char name : names)
            press(name);
        idle_for(TAP_MS);
        for (const char name : names)
            release(name);
        idle_for(GAP_MS);
    }

    static size_t closing(const std::string &keys, size_t open, char close) {
        int depth = 0;
        for (size_t i = open; i < keys.size(); ++i) {
            if (keys[i] == keys[open]) ++depth;
            if (keys[i] == close && --depth == 0) return i;
        }
        fail_on("unbalanced " + keys);
    }

    static char thumb(const std::string &name) {
        static const std::map<std::string, char> thumbs = {
            {"tab", '\t'}, {"spc", '_'}, {"bsp", '\b'}, {"ent", '\n'}};
        return thumbs.at(name);
    }
};
