#include "morse.h"

char morseToChar(std::string_view morseCode) {
    for (size_t i = 0; i < CARACTERES_COUNT; i++) {
        if (morseCode == morseTable[i].morse) {
            return morseTable[i].letter;
        }
    }

    return 0;
}