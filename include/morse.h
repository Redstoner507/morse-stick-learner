#pragma once

#include <cstddef>
#include <string_view>

// Donnees Morse partagees par tous les modes de l'application.
struct MorseEntry {
    char character;
    const char* morseCode;
};

extern const MorseEntry MORSE_ENTRIES[];
extern const size_t MORSE_ENTRY_COUNT;

char morseToChar(std::string_view morseCode);
