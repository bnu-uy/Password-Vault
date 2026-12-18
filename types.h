// ===================== types.h =====================
#pragma once
#include <string>

// [T1] Enum for password strength levels
enum Strength { STRENGTH_WEAK, STRENGTH_MEDIUM, STRENGTH_STRONG };

// [T2] Struct: one saved password record
struct Entry {
    std::string owner;      // which account owns it
    std::string platform;   // e.g. Instagram
    std::string username;
    std::string password;   // plain in memory, encrypted in file
};

// [T3] Struct: dynamic array of entries
struct Vault {
    Entry* items;   // pointer to heap array
    int count;      // entries used
    int capacity;   // entries allocated
};
