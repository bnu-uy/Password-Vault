// ===================== crypto.cpp =====================
#include "crypto.h"

// [C1] Encrypt: shift printable characters forward (Caesar cipher)
std::string encrypt(const std::string& text, int key) {
    std::string result = text;
    for (int i = 0; i < (int)result.size(); i++) {
        char c = result[i];
        if (c >= 32 && c <= 126) {
            result[i] = (char)(32 + (c - 32 + key) % 95);
        }
    }
    return result;
}

// [C2] Decrypt: shift the same characters backward
std::string decrypt(const std::string& text, int key) {
    std::string result = text;
    for (int i = 0; i < (int)result.size(); i++) {
        char c = result[i];
        if (c >= 32 && c <= 126) {
            result[i] = (char)(32 + (c - 32 - key % 95 + 95) % 95);
        }
    }
    return result;
}

// [C3] Hash for the master password (djb2) - never store the real one
unsigned long long hashText(const std::string& text) {
    unsigned long long hash = 5381;
    for (int i = 0; i < (int)text.size(); i++) {
        hash = hash * 33 + (unsigned char)text[i];
    }
    return hash;
}
