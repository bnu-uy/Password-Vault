// ===================== vault.h =====================
#pragma once
#include "types.h"

std::string toLowerText(const std::string& s);
void   initVault(Vault& v);
void   addEntry(Vault& v, const Entry& e);
bool   deleteEntry(Vault& v, int index);
bool   updateEntry(Vault& v, int index, const std::string& platform,
                   const std::string& username, const std::string& password);
int    searchVault(const Vault& v, const std::string& query, int results[]);
Entry* findEntry(Vault& v, const std::string& platform, const std::string& username);
void   sortByPlatform(Vault& v);
void   freeVault(Vault& v);
