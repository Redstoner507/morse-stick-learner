#pragma once

#include <cstddef>
#include <string_view>

// Donnees Morse partagees par tous les modes de l'application.
struct MorseEntry {
    char letter;
    const char* morse;
};

extern const MorseEntry morseTable[];
extern const size_t MORSE_ENTRY_COUNT;

char morseToChar(std::string_view morseCode);
