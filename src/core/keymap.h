// Raw input to keys, for both ways of typing: HID usage codes from a Bluetooth
// keyboard and bytes from the serial console. What comes out is described in
// keyboard.h.
//
// Pure translation with no Arduino behind it, so the Ghost BASIC suite can
// check on a PC that every character a program needs can actually be typed.
#pragma once

#include <cstdint>

namespace core::keymap {

// One HID usage code. Returns 0 for keys the machine has no use for.
constexpr uint8_t fromHid(uint8_t usage, bool shift) {
    if (usage >= 0x04 && usage <= 0x1D) return uint8_t('A' + (usage - 0x04));
    switch (usage) {
    case 0x1E: return shift ? '!' : '1';
    case 0x1F: return shift ? '"' : '2';
    case 0x20: return shift ? '#' : '3';
    case 0x21: return shift ? '$' : '4';
    case 0x22: return shift ? '%' : '5';
    case 0x23: return shift ? '&' : '6';
    case 0x24: return shift ? '\'' : '7';
    case 0x25: return shift ? '(' : '8';
    case 0x26: return shift ? ')' : '9';
    case 0x27: return '0';
    case 0x28: return 0x0D;               // Enter
    case 0x29: return 0x03;               // Esc -> RUN/STOP
    case 0x2A: return 0x14;               // Backspace -> DELETE
    case 0x2C: return ' ';
    case 0x2D: return shift ? '=' : '-';
    case 0x2E: return shift ? '+' : '=';
    // The two keys right of P are @ and * on a C64. On a German keyboard, the
    // second one has the * printed on it.
    case 0x2F: return shift ? '@' : '[';
    case 0x30: return shift ? '*' : ']';
    case 0x33: return shift ? ':' : ';';
    case 0x34: return shift ? '"' : '\'';
    case 0x35: return '^';                // exponent
    case 0x36: return shift ? '<' : ',';
    case 0x37: return shift ? '>' : '.';
    case 0x38: return shift ? '?' : '/';
    case 0x4A: return shift ? 0x93 : 0x13;   // CLR/HOME: shifted clears the screen
    case 0x4F: return 0x1D;               // Right
    case 0x50: return 0x9D;               // Left
    case 0x51: return 0x11;               // Down
    case 0x52: return 0x91;               // Up
    case 0x55: return '*';                // number pad
    default:   return 0;
    }
}

// Terminals send plain ASCII, plus ANSI escape sequences for the arrows
// (ESC [ A..D). Ctrl+C already *is* 0x03, which is our RUN/STOP code, so it
// needs no translation. Enter is CR, LF or both, depending on the terminal:
// `pio device monitor` sends CR LF, and that has to stay one RETURN.
class SerialKeys {
public:
    // Returns the key this byte completes, or 0 while there is none.
    uint8_t feed(uint8_t byte) {
        if (state_ == State::Esc) {
            state_ = byte == '[' ? State::Bracket : State::Plain;
            return 0;
        }
        if (state_ == State::Bracket) {
            state_ = State::Plain;
            switch (byte) {
            case 'A': return 0x91;   // up
            case 'B': return 0x11;   // down
            case 'C': return 0x1D;   // right
            case 'D': return 0x9D;   // left
            default:  return 0;
            }
        }

        const bool secondHalfOfEnter = byte == '\n' && lastWasCr_;
        lastWasCr_ = byte == '\r';
        if (secondHalfOfEnter) return 0;

        if (byte == 0x1B) { state_ = State::Esc; return 0; }
        if (byte == '\r' || byte == '\n') return 0x0D;
        if (byte == 0x08 || byte == 0x7F) return 0x14;
        if (byte == 0x03) return 0x03;
        return byte >= 0x20 && byte < 0x7F ? byte : 0;
    }

private:
    enum class State : uint8_t { Plain, Esc, Bracket };
    State state_ = State::Plain;
    bool  lastWasCr_ = false;
};

} // namespace core::keymap
