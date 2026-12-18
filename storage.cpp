// ===================== storage.cpp =====================
#include "storage.h"
#include "crypto.h"
#include <fstream>
#include "sqlite3.h"

// [S1] GLOBAL constants: file names and encryption key
const char* USERS_FILE = "users.txt";       // accounts (name + hash)
const char* DB_FILE    = "passwords.db";    // the single SQLite database
const int   KEY = 7;

// [S2] Does this username already exist?
bool userExists(const std::string& username) {
    std::ifstream file(USERS_FILE);
    std::string name;
    unsigned long long hash;
    while (file >> name >> hash) {
        if (name == username) return true;
    }
    return false;
}

// [S3] Create account (store username + HASH of password)
bool registerUser(const std::string& username, const std::string& password) {
    if (userExists(username)) return false;
    std::ofstream file(USERS_FILE, std::ios::app);
    if (!file) return false;
    file << username << " " << hashText(password) << "\n";
    return true;
}

// [S4] Login check
bool loginUser(const std::string& username, const std::string& password) {
    std::ifstream file(USERS_FILE);
    std::string name;
    unsigned long long hash;
    while (file >> name >> hash) {
        if (name == username && hash == hashText(password)) return true;
    }
    return false;
}

// [S5] Open the SQLite database (creates the file and table the first time)
static sqlite3* openDatabase() {
    sqlite3* db = nullptr;
    if (sqlite3_open(DB_FILE, &db) != SQLITE_OK) {
        sqlite3_close(db);
        return nullptr;
    }
    const char* createTable =
        "CREATE TABLE IF NOT EXISTS passwords ("
        "  owner    TEXT NOT NULL,"
        "  platform TEXT NOT NULL,"
        "  username TEXT NOT NULL,"
        "  password TEXT NOT NULL)";
    if (sqlite3_exec(db, createTable, nullptr, nullptr, nullptr) != SQLITE_OK) {
        sqlite3_close(db);
        return nullptr;
    }
    return db;
}

// [S6] Load only this user's entries (decrypt them)
bool loadVault(Vault& v, const std::string& username) {
    sqlite3* db = openDatabase();
    if (db == nullptr) return false;

    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT platform, username, password FROM passwords "
                      "WHERE owner = ? ORDER BY rowid";
    bool ok = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK;
    if (ok) {
        sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
        while (sqlite3_step(stmt) == SQLITE_ROW) {        // one row per loop
            Entry e;
            e.owner    = username;
            e.platform = (const char*)sqlite3_column_text(stmt, 0);
            e.username = (const char*)sqlite3_column_text(stmt, 1);
            e.password = decrypt((const char*)sqlite3_column_text(stmt, 2), KEY);
            addEntry(v, e);
        }
    }
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return ok;
}

// [S7] Save: delete this user's old rows, insert the current ones (encrypted)
bool saveVault(const Vault& v, const std::string& username) {
    sqlite3* db = openDatabase();
    if (db == nullptr) return false;

    bool ok = sqlite3_exec(db, "BEGIN", nullptr, nullptr, nullptr) == SQLITE_OK;

    sqlite3_stmt* del = nullptr;
    if (ok) ok = sqlite3_prepare_v2(db, "DELETE FROM passwords WHERE owner = ?", -1, &del, nullptr) == SQLITE_OK;
    if (ok) {
        sqlite3_bind_text(del, 1, username.c_str(), -1, SQLITE_TRANSIENT);
        ok = sqlite3_step(del) == SQLITE_DONE;
    }
    sqlite3_finalize(del);

    sqlite3_stmt* ins = nullptr;
    if (ok) ok = sqlite3_prepare_v2(db, "INSERT INTO passwords (owner, platform, username, password) "
                                        "VALUES (?, ?, ?, ?)", -1, &ins, nullptr) == SQLITE_OK;
    for (int i = 0; ok && i < v.count; i++) {
        std::string secret = encrypt(v.items[i].password, KEY);
        sqlite3_bind_text(ins, 1, username.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(ins, 2, v.items[i].platform.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(ins, 3, v.items[i].username.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(ins, 4, secret.c_str(), -1, SQLITE_TRANSIENT);
        ok = sqlite3_step(ins) == SQLITE_DONE;
        sqlite3_reset(ins);                                // ready for the next row
    }
    sqlite3_finalize(ins);

    // all rows are written together, or none are
    sqlite3_exec(db, ok ? "COMMIT" : "ROLLBACK", nullptr, nullptr, nullptr);
    sqlite3_close(db);
    return ok;
}
