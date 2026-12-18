// ===================== analyzer.h =====================
#pragma once
#include "types.h"

Strength    checkStrength(const std::string& password);
const char* strengthName(Strength s);
int         countDuplicates(const Vault& v);
void        dashboardStats(const Vault& v, int& total, int& strong, int& weak, int& duplicates);
