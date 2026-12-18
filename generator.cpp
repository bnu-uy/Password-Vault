// ===================== generator.cpp =====================
#include "generator.h"
#include <cstdlib>

// [G1] 2-D ARRAY: 4 character sets (lower, upper, digits, symbols)
static const char SETS[4][27] = {
    "abcdefghijklmnopqrstuvwxyz",
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
    "0123456789",
    "!@#$%^&*()_+-=?"
};
static const int SIZES[4] = { 26, 26, 10, 15 };

// [G2] Generate random password (length kept between 8 and 32)
std::string generatePassword(int length) {
    if (length < 8)  length = 8;
    if (length > 32) length = 32;

    char pass[33];                       // CHARACTER ARRAY
    for (int i = 0; i < length; i++) {
        int set = (i < 4) ? i : rand() % 4;   // first 4 = one of each type
        pass[i] = SETS[set][rand() % SIZES[set]];
    }

    // [G3] Shuffle so the types are not in a fixed order
    for (int i = length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = pass[i];
        pass[i] = pass[j];
        pass[j] = temp;
    }
    pass[length] = '\0';
    return std::string(pass);
}
