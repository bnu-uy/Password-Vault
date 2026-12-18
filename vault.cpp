// ===================== vault.cpp =====================
#include "vault.h"
#include <cctype>

// [V1] Lowercase helper (used by search, find, sort)
std::string toLowerText(const std::string& s) {
    std::string r = s;
    for (int i = 0; i < (int)r.size(); i++) {
        r[i] = (char)tolower((unsigned char)r[i]);
    }
    return r;
}

// [V2] Create empty vault on the heap
void initVault(Vault& v) {
    v.capacity = 10;
    v.count = 0;
    v.items = new Entry[v.capacity];
}

// [V3] Add entry (array doubles when full)
void addEntry(Vault& v, const Entry& e) {
    if (v.count == v.capacity) {
        Entry* bigger = new Entry[v.capacity * 2];
        for (int i = 0; i < v.count; i++) {
            bigger[i] = v.items[i];
        }
        delete[] v.items;
        v.items = bigger;
        v.capacity = v.capacity * 2;
    }
    v.items[v.count] = e;
    v.count++;
}

// [V4] Delete entry (shift everything after it left)
bool deleteEntry(Vault& v, int index) {
    if (index < 0 || index >= v.count) return false;
    for (int i = index; i < v.count - 1; i++) {
        v.items[i] = v.items[i + 1];
    }
    v.count--;
    return true;
}

// [V5] Update entry
bool updateEntry(Vault& v, int index, const std::string& platform,
                 const std::string& username, const std::string& password) {
    if (index < 0 || index >= v.count) return false;
    v.items[index].platform = platform;
    v.items[index].username = username;
    v.items[index].password = password;
    return true;
}

// [V6] Search by platform OR username (linear search, partial match)
int searchVault(const Vault& v, const std::string& query, int results[]) {
    int found = 0;
    std::string key = toLowerText(query);
    for (int i = 0; i < v.count; i++) {
        bool inPlatform = toLowerText(v.items[i].platform).find(key) != std::string::npos;
        bool inUsername = toLowerText(v.items[i].username).find(key) != std::string::npos;
        if (inPlatform || inUsername) {
            results[found] = i;
            found++;
        }
    }
    return found;
}

// [V7] Find exact platform+username, returns POINTER (or nullptr)
Entry* findEntry(Vault& v, const std::string& platform, const std::string& username) {
    for (int i = 0; i < v.count; i++) {
        if (toLowerText(v.items[i].platform) == toLowerText(platform) &&
            toLowerText(v.items[i].username) == toLowerText(username)) {
            return &v.items[i];
        }
    }
    return nullptr;
}

// [V8] Bubble sort A-Z by platform
void sortByPlatform(Vault& v) {
    for (int i = 0; i < v.count - 1; i++) {
        for (int j = 0; j < v.count - 1 - i; j++) {
            if (toLowerText(v.items[j].platform) > toLowerText(v.items[j + 1].platform)) {
                Entry temp = v.items[j];
                v.items[j] = v.items[j + 1];
                v.items[j + 1] = temp;
            }
        }
    }
}

// [V9] Give heap memory back
void freeVault(Vault& v) {
    delete[] v.items;
    v.items = nullptr;
    v.count = 0;
    v.capacity = 0;
}
