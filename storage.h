// ===================== storage.h =====================
#pragma once
#include "vault.h"

bool userExists(const std::string& username);
bool registerUser(const std::string& username, const std::string& password);
bool loginUser(const std::string& username, const std::string& password);
bool loadVault(Vault& v, const std::string& username);
bool saveVault(const Vault& v, const std::string& username);
