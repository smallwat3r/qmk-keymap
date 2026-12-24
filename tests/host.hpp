#pragma once

#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>

extern "C" {
#include "keycode_string.h"
#include "report.h"
}

// The computer: turns USB reports back into the text and shortcuts it receives.
// Shortcuts and keys without a character read as {Cmd+c}, {Alt+LEFT} or
// {ESC}. Unicode characters go through the macOS Unicode Hex Input (Option
// held, 4 digits) or the Linux one (Ctrl+Shift+U, digits, Space).
class Host {
   public:
    void receive(const report_keyboard_t &report) {
        const uint8_t mods = (report.mods | report.mods >> 4) & 0x0F;
        if (!(mods & ALT)) {
            end_option_digits();
        }
        std::vector<uint8_t> keys;
        for (const uint8_t key : report.keys) {
            if (key == KC_NO) continue;
            keys.push_back(key);
            if (std::find(m_keys.begin(), m_keys.end(), key) == m_keys.end()) {
                press(key, mods);
            }
        }
        m_keys = keys;
        m_mods = mods;
    }

    std::string text() const {
        std::string text;
        for (const std::string &character : m_text)
            text += character;
        return text;
    }

    void clear() {
        m_text.clear();
    }

    bool all_released() const {
        return m_keys.empty() && m_mods == 0;
    }

   private:
    enum { CTRL = 1, SHIFT = 2, ALT = 4, GUI = 8 };

    static constexpr const char *HEX_DIGITS = "0123456789abcdef";

    std::vector<std::string> m_text; // one entry per character, for Backspace
    std::vector<uint8_t>     m_keys;
    uint8_t                  m_mods = 0;
    std::string              m_option_digits;
    std::string              m_linux_digits;
    bool                     m_linux_input = false;

    void press(uint8_t key, uint8_t mods) {
        const std::string character = to_character(key, mods & SHIFT);
        if (m_linux_input) {
            if (key == KC_SPACE) {
                m_text.push_back(to_utf8(m_linux_digits));
                m_linux_input = false;
            } else {
                m_linux_digits += character;
            }
        } else if (mods == (CTRL | SHIFT) && key == KC_U) {
            m_linux_input = true;
            m_linux_digits.clear();
        } else if (mods == ALT && is_hex_digit(character)) {
            m_option_digits += character;
        } else if (mods & ~SHIFT) {
            m_text.push_back("{" + mod_names(mods) + name(key) + "}");
        } else if (key == KC_BACKSPACE) {
            if (!m_text.empty()) m_text.pop_back();
        } else {
            m_text.push_back(character.empty() ? "{" + name(key) + "}" : character);
        }
    }

    void end_option_digits() {
        if (!m_option_digits.empty()) {
            m_text.push_back(to_utf8(m_option_digits));
            m_option_digits.clear();
        }
    }

    static std::string to_character(uint8_t key, bool shift) {
        static const std::string plain   = "1234567890\n\x1b\b\t -=[]\\#;'`,./";
        static const std::string shifted = "!@#$%^&*()\n\x1b\b\t _+{}|~:\"~<>?";
        if (key >= KC_A && key <= KC_Z) {
            return std::string(1, (shift ? 'A' : 'a') + (key - KC_A));
        }
        if (key >= KC_1 && key <= KC_SLASH && key != KC_ESCAPE) {
            return std::string(1, (shift ? shifted : plain)[key - KC_1]);
        }
        return "";
    }

    static std::string name(uint8_t key) {
        const std::string character = to_character(key, false);
        if (!character.empty() && character[0] > ' ') return character;
        const std::string keycode = get_keycode_string(key);
        return keycode.rfind("KC_", 0) == 0 ? keycode.substr(3) : keycode;
    }

    static std::string mod_names(uint8_t mods) {
        std::string names;
        if (mods & CTRL) names += "Ctrl+";
        if (mods & ALT) names += "Alt+";
        if (mods & SHIFT) names += "Shift+";
        if (mods & GUI) names += "Cmd+";
        return names;
    }

    static bool is_hex_digit(const std::string &character) {
        return character.size() == 1 && character.find_first_of(HEX_DIGITS) == 0;
    }

    // Anything but 4 lowercase digits would not type the character.
    static std::string to_utf8(const std::string &digits) {
        if (digits.size() != 4 || digits.find_first_not_of(HEX_DIGITS) != std::string::npos) {
            return "{bad unicode " + digits + "}";
        }
        const unsigned code = std::strtoul(digits.c_str(), nullptr, 16);
        if (code < 0x80) return std::string(1, static_cast<char>(code));
        if (code < 0x800) return {static_cast<char>(0xC0 | code >> 6), utf8_tail(code)};
        return {static_cast<char>(0xE0 | code >> 12), utf8_tail(code >> 6), utf8_tail(code)};
    }

    static char utf8_tail(unsigned bits) {
        return static_cast<char>(0x80 | (bits & 0x3F));
    }
};
