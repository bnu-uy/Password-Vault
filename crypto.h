// ===================== crypto.h =====================
#pragma once
#include <string>

std::string encrypt(const std::string& text, int key);
std::string decrypt(const std::string& text, int key);
unsigned long long hashText(const std::string& text);
