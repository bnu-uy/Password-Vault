# Password Vault

CS110 semester project by Hadia Mahmood, Fatima Arshad and Ayesha Salyana.

Password Vault is a desktop password manager written in C++17 with a Qt Widgets interface.
A user creates an account protected by one master password. After logging in, they can save
the password of each platform they use (with the username and platform name), then update,
delete, search, sort and copy those passwords. Passwords are encrypted before they are written
to the database. A dashboard shows the total number of saved passwords and how many are strong,
weak or duplicated. A generator creates strong random passwords.

## Features

- Create an account and log in with a master password. Only a hash of the master password is stored.
- Add, update and delete passwords, each saved with its platform and username.
- Search by platform or username (partial and case-insensitive).
- Sort A to Z by platform, and copy a password to the clipboard.
- Passwords are encrypted with a shift (Caesar) cipher before they are saved.
- All users' passwords live in a single SQLite database, `passwords.db`.
- A password strength checker, a password generator, and a dashboard with total, strong, weak and duplicate counts.

## Files

| File | Purpose |
|------|---------|
| `types.h` | The data types: `Entry`, `Vault` and the `Strength` enum |
| `crypto.h/.cpp` | Encrypt and decrypt (Caesar cipher), plus the master-password hash |
| `vault.h/.cpp` | The dynamic array of entries: add, delete, update, search, find, sort, free |
| `analyzer.h/.cpp` | Strength checker, duplicate counter and dashboard numbers |
| `generator.h/.cpp` | Random password generator |
| `storage.h/.cpp` | Accounts in `users.txt` (file handling) and passwords in `passwords.db` (SQLite) |
| `main.cpp` | The Qt interface |
| `sqlite3.c/.h` | The SQLite library (public domain), included so nothing else has to be installed |
| `PasswordVault.pro` | Project file for Qt Creator (qmake) |
| `CMakeLists.txt` | The same project for CMake |

The program creates two data files in the folder it runs from:

- `users.txt` has one line per account: the username and the hash of the master password.
- `passwords.db` is the SQLite database. It has one table, `passwords(owner, platform, username, password)`, where `password` is stored encrypted.

## How to compile and run

### Option 1: Qt Creator (Windows, macOS or Linux)

1. Install Qt from https://www.qt.io/download-qt-installer (the free open-source version). In the installer, choose a Qt 6 version with the **MinGW** kit (on Windows) and **Qt Creator**.
2. Open Qt Creator, choose **File > Open File or Project**, and select `PasswordVault.pro`.
3. Pick the kit when asked, then press the green **Run** button.

### Option 2: Command line with CMake

You need Qt 6 (or Qt 5), CMake 3.16 or newer and a C/C++ compiler.

```
cmake -S . -B build
cmake --build build
./build/PasswordVault        (on Windows: build\PasswordVault.exe)
```

On Ubuntu, install the requirements with `sudo apt install qt6-base-dev cmake g++`.

## Limitations and future work

- The Caesar cipher keeps casual readers from seeing the passwords, but it is not secure against an expert. A real product would use AES.
- The master password hash (djb2) is simple. A real product would use a slow password hash such as bcrypt or Argon2.

## Acknowledgements

- Qt (https://www.qt.io) for the user interface, used under the LGPL.
- SQLite (https://www.sqlite.org) for the database, which is in the public domain.
