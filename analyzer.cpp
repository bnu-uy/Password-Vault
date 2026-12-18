// ===================== analyzer.cpp =====================
#include "analyzer.h"
#include "vault.h"
#include <cctype>

// [A1] RECURSION: count characters of one type (upper, digit, ...)
static int countType(const std::string& s, int i, int (*test)(int)) {
    if (i == (int)s.size()) return 0;
    int here = test((unsigned char)s[i]) ? 1 : 0;
    return here + countType(s, i + 1, test);
}

// [A2] Strength checker (score out of 6)
Strength checkStrength(const std::string& password) {
    // very common passwords are always weak
    const char* common[] = { "password", "123456", "12345678", "qwerty",
                             "admin", "letmein", "abc123", "iloveyou" };
    for (int i = 0; i < 8; i++) {
        if (toLowerText(password) == common[i]) return STRENGTH_WEAK;
    }

    int score = 0;
    if (password.size() >= 8)  score++;
    if (password.size() >= 12) score++;
    if (countType(password, 0, isupper) > 0) score++;
    if (countType(password, 0, islower) > 0) score++;
    if (countType(password, 0, isdigit) > 0) score++;
    if (countType(password, 0, ispunct) > 0) score++;

    if (score <= 3) return STRENGTH_WEAK;
    if (score <= 5) return STRENGTH_MEDIUM;
    return STRENGTH_STRONG;
}

// [A3] Enum -> text using switch
const char* strengthName(Strength s) {
    switch (s) {
        case STRENGTH_WEAK:   return "Weak";
        case STRENGTH_MEDIUM: return "Medium";
        case STRENGTH_STRONG: return "Strong";
    }
    return "Unknown";
}

// [A4] Count passwords that are used more than once (nested loops)
int countDuplicates(const Vault& v) {
    int duplicates = 0;
    for (int i = 0; i < v.count; i++) {
        for (int j = 0; j < v.count; j++) {
            if (i == j) continue;
            if (v.items[i].password == v.items[j].password) {
                duplicates++;
                break;
            }
        }
    }
    return duplicates;
}

// [A5] Dashboard numbers - results returned BY REFERENCE
void dashboardStats(const Vault& v, int& total, int& strong, int& weak, int& duplicates) {
    total = v.count;
    strong = 0;
    weak = 0;
    // POINTER ARITHMETIC: p walks through the array
    for (const Entry* p = v.items; p != v.items + v.count; p++) {
        Strength s = checkStrength(p->password);
        if (s == STRENGTH_STRONG) strong++;
        if (s == STRENGTH_WEAK)   weak++;
    }
    duplicates = countDuplicates(v);
}
