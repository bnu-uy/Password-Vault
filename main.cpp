// ===================== main.cpp (Qt interface) =====================
#include <QApplication>
#include <QWidget>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QSpinBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QDialog>
#include <QDialogButtonBox>
#include <QClipboard>
#include <cstdlib>
#include <ctime>
#include "types.h"
#include "vault.h"
#include "storage.h"
#include "analyzer.h"
#include "generator.h"

// [M1] GLOBAL variables (shared by all functions below)
Vault g_vault;                 // current user's passwords
std::string g_user;            // logged-in username
QStackedWidget* g_stack;       // page 0 = login, page 1 = dashboard
QLineEdit* g_loginUser;
QLineEdit* g_loginPass;
QLabel* g_welcome;
QLabel* g_stats;               // dashboard numbers in one line
QLineEdit* g_search;
QCheckBox* g_showPass;
QTableWidget* g_table;

// [M2] SMALL HELPERS
void showWarning(const QString& message) {
    QMessageBox::warning(nullptr, "Password Vault", message);
}

bool saveNow() {
    if (!saveVault(g_vault, g_user)) {
        showWarning("Could not save to the database (passwords.db).");
        return false;
    }
    return true;
}

int selectedIndex() {              // vault index of selected table row, -1 if none
    int row = g_table->currentRow();
    if (row < 0) return -1;
    return g_table->item(row, 0)->data(Qt::UserRole).toInt();
}

// [M3] REFRESH: dashboard numbers
void refreshDashboard() {
    int total, strong, weak, dup;
    dashboardStats(g_vault, total, strong, weak, dup);
    g_stats->setText("Total: "       + QString::number(total)  +
                     "    Strong: "  + QString::number(strong) +
                     "    Weak: "    + QString::number(weak)   +
                     "    Duplicate: " + QString::number(dup));
}

// [M4] REFRESH: table (applies the search box text)
void refreshTable() {
    std::string query = g_search->text().trimmed().toStdString();

    int* shown = new int[g_vault.count + 1];       // vault indexes to display
    int n = 0;
    if (query.empty()) {
        for (int i = 0; i < g_vault.count; i++) shown[i] = i;
        n = g_vault.count;
    } else {
        n = searchVault(g_vault, query, shown);
    }

    g_table->setRowCount(n);
    for (int r = 0; r < n; r++) {
        Entry& e = g_vault.items[shown[r]];
        Strength s = checkStrength(e.password);

        QTableWidgetItem* itemPlat = new QTableWidgetItem(QString::fromStdString(e.platform));
        itemPlat->setData(Qt::UserRole, shown[r]);         // remember vault index
        QTableWidgetItem* itemUser = new QTableWidgetItem(QString::fromStdString(e.username));
        QString shownPass = g_showPass->isChecked() ? QString::fromStdString(e.password) : QString("********");
        QTableWidgetItem* itemPass = new QTableWidgetItem(shownPass);
        QTableWidgetItem* itemStr  = new QTableWidgetItem(strengthName(s));

        g_table->setItem(r, 0, itemPlat);
        g_table->setItem(r, 1, itemUser);
        g_table->setItem(r, 2, itemPass);
        g_table->setItem(r, 3, itemStr);
    }
    delete[] shown;
}

// [M5] ENTRY DIALOG (used by Add and Update) - values pass BY REFERENCE
bool askEntry(const QString& title, std::string& platform, std::string& username, std::string& password) {
    QDialog dlg;
    dlg.setWindowTitle(title);
    dlg.setMinimumWidth(380);
    QFormLayout* form = new QFormLayout(&dlg);

    QLineEdit* editPlat = new QLineEdit(QString::fromStdString(platform));
    QLineEdit* editUser = new QLineEdit(QString::fromStdString(username));
    QLineEdit* editPass = new QLineEdit(QString::fromStdString(password));
    QPushButton* btnGen = new QPushButton("Generate");
    QLabel* lblStrength = new QLabel("-");

    QHBoxLayout* passRow = new QHBoxLayout;
    passRow->addWidget(editPass);
    passRow->addWidget(btnGen);

    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

    form->addRow("Platform:", editPlat);
    form->addRow("Username:", editUser);
    form->addRow("Password:", passRow);
    form->addRow("Strength:", lblStrength);
    form->addRow(buttons);

    QObject::connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    // live strength label
    auto showStrength = [&]() {
        std::string p = editPass->text().toStdString();
        lblStrength->setText(p.empty() ? QString("-") : QString(strengthName(checkStrength(p))));
    };
    QObject::connect(editPass, &QLineEdit::textChanged, showStrength);
    QObject::connect(btnGen, &QPushButton::clicked, [&]() {
        editPass->setText(QString::fromStdString(generatePassword(14)));
    });
    showStrength();

    // [M6] INPUT VALIDATION (do-while: reopen until valid or cancelled)
    std::string p, u, w;
    bool valid = false;
    do {
        if (dlg.exec() != QDialog::Accepted) return false;
        p = editPlat->text().trimmed().toStdString();
        u = editUser->text().trimmed().toStdString();
        w = editPass->text().toStdString();
        valid = false;
        if (p.empty() || u.empty() || w.empty())
            showWarning("Platform, username and password cannot be empty.");
        else if (p.size() > 50 || u.size() > 50 || w.size() > 64)
            showWarning("Too long: platform and username up to 50 characters, password up to 64.");
        else
            valid = true;
    } while (!valid);

    platform = p;
    username = u;
    password = w;
    return true;
}

// [M7] ADD
void doAdd() {
    std::string plat, user, pass;
    if (!askEntry("Add Password", plat, user, pass)) return;

    if (findEntry(g_vault, plat, user) != nullptr) {
        showWarning("This platform and username are already saved. Use Update instead.");
        return;
    }
    Entry e;
    e.owner = g_user;
    e.platform = plat;
    e.username = user;
    e.password = pass;
    addEntry(g_vault, e);

    if (saveNow()) {
        refreshTable();
        refreshDashboard();
    }
}

// [M8] UPDATE
void doUpdate() {
    int idx = selectedIndex();
    if (idx < 0) {
        showWarning("Please select a row first.");
        return;
    }
    Entry& current = g_vault.items[idx];
    std::string plat = current.platform;
    std::string user = current.username;
    std::string pass = current.password;
    if (!askEntry("Update Password", plat, user, pass)) return;

    Entry* clash = findEntry(g_vault, plat, user);
    if (clash != nullptr && clash != &current) {
        showWarning("Another saved entry already has this platform and username.");
        return;
    }
    updateEntry(g_vault, idx, plat, user, pass);
    if (saveNow()) {
        refreshTable();
        refreshDashboard();
    }
}

// [M9] DELETE
void doDelete() {
    int idx = selectedIndex();
    if (idx < 0) {
        showWarning("Please select a row first.");
        return;
    }
    QString name = QString::fromStdString(g_vault.items[idx].platform);
    if (QMessageBox::question(nullptr, "Delete", "Delete the password for " + name + "?") != QMessageBox::Yes) return;

    deleteEntry(g_vault, idx);
    if (saveNow()) {
        refreshTable();
        refreshDashboard();
    }
}

// [M10] COPY PASSWORD
void doCopy() {
    int idx = selectedIndex();
    if (idx < 0) {
        showWarning("Please select a row first.");
        return;
    }
    QApplication::clipboard()->setText(QString::fromStdString(g_vault.items[idx].password));
    QMessageBox::information(nullptr, "Password Vault", "Password copied to clipboard.");
}

// [M11] SORT A-Z
void doSort() {
    sortByPlatform(g_vault);
    if (saveNow()) refreshTable();
}

// [M12] PASSWORD GENERATOR WINDOW
void doGenerate() {
    QDialog dlg;
    dlg.setWindowTitle("Password Generator");
    dlg.setMinimumWidth(340);
    QVBoxLayout* layout = new QVBoxLayout(&dlg);

    QSpinBox* spinLength = new QSpinBox;
    spinLength->setRange(8, 32);
    spinLength->setValue(14);
    QLineEdit* output = new QLineEdit;
    output->setReadOnly(true);
    QLabel* lblStrength = new QLabel;
    QPushButton* btnNew = new QPushButton("Generate");
    QPushButton* btnCopy = new QPushButton("Copy");
    QPushButton* btnClose = new QPushButton("Close");

    layout->addWidget(new QLabel("Length (8 - 32):"));
    layout->addWidget(spinLength);
    layout->addWidget(output);
    layout->addWidget(lblStrength);
    QHBoxLayout* row = new QHBoxLayout;
    row->addWidget(btnNew);
    row->addWidget(btnCopy);
    row->addWidget(btnClose);
    layout->addLayout(row);

    auto makeNew = [&]() {
        std::string p = generatePassword(spinLength->value());
        output->setText(QString::fromStdString(p));
        lblStrength->setText(QString("Strength: ") + strengthName(checkStrength(p)));
    };
    QObject::connect(btnNew, &QPushButton::clicked, makeNew);
    QObject::connect(btnCopy, &QPushButton::clicked, [&]() {
        QApplication::clipboard()->setText(output->text());
    });
    QObject::connect(btnClose, &QPushButton::clicked, &dlg, &QDialog::accept);

    makeNew();
    dlg.exec();
}

// [M13] LOGIN
void doLogin() {
    std::string u = g_loginUser->text().trimmed().toStdString();
    std::string p = g_loginPass->text().toStdString();
    if (u.empty() || p.empty()) {
        showWarning("Enter your username and master password.");
        return;
    }
    if (!loginUser(u, p)) {
        showWarning("Wrong username or password.");
        return;
    }
    g_user = u;
    freeVault(g_vault);
    initVault(g_vault);
    if (!loadVault(g_vault, g_user)) {
        showWarning("Could not open the database file (passwords.db).");
        return;
    }

    g_loginPass->clear();
    g_welcome->setText("Logged in as: " + QString::fromStdString(g_user));
    g_search->clear();
    refreshTable();
    refreshDashboard();
    g_stack->setCurrentIndex(1);
}

// [M14] CREATE ACCOUNT
void doRegister() {
    std::string u = g_loginUser->text().trimmed().toStdString();
    std::string p = g_loginPass->text().toStdString();
    if (u.size() < 3 || u.find(' ') != std::string::npos) {
        showWarning("Username must be at least 3 characters with no spaces.");
        return;
    }
    if (p.size() < 6) {
        showWarning("Master password must be at least 6 characters.");
        return;
    }
    QString again = QInputDialog::getText(nullptr, "Confirm Password",
                        "Re-enter your master password:", QLineEdit::Password);
    if (again.toStdString() != p) {
        showWarning("Passwords did not match. Account not created.");
        return;
    }
    if (!registerUser(u, p)) {
        showWarning("That username is already taken.");
        return;
    }
    QMessageBox::information(nullptr, "Password Vault", "Account created! You can log in now.");
}

// [M15] LOGOUT
void doLogout() {
    saveNow();
    freeVault(g_vault);
    initVault(g_vault);
    g_user.clear();
    g_search->clear();
    g_stack->setCurrentIndex(0);
}

// [M16] BUILD LOGIN PAGE
QWidget* buildLoginPage() {
    QWidget* page = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(page);

    QLabel* title = new QLabel("Password Vault");
    title->setAlignment(Qt::AlignCenter);
    g_loginUser = new QLineEdit;
    g_loginUser->setPlaceholderText("Username");
    g_loginUser->setMaximumWidth(320);
    g_loginPass = new QLineEdit;
    g_loginPass->setPlaceholderText("Master password");
    g_loginPass->setEchoMode(QLineEdit::Password);
    g_loginPass->setMaximumWidth(320);
    QPushButton* btnLogin = new QPushButton("Log In");
    btnLogin->setMaximumWidth(320);
    QPushButton* btnRegister = new QPushButton("Create Account");
    btnRegister->setMaximumWidth(320);

    layout->addStretch();
    layout->addWidget(title);
    layout->addWidget(g_loginUser, 0, Qt::AlignHCenter);
    layout->addWidget(g_loginPass, 0, Qt::AlignHCenter);
    layout->addWidget(btnLogin, 0, Qt::AlignHCenter);
    layout->addWidget(btnRegister, 0, Qt::AlignHCenter);
    layout->addStretch();

    QObject::connect(btnLogin, &QPushButton::clicked, doLogin);
    QObject::connect(g_loginPass, &QLineEdit::returnPressed, doLogin);
    QObject::connect(btnRegister, &QPushButton::clicked, doRegister);
    return page;
}

// [M17] BUILD DASHBOARD PAGE
QWidget* buildDashboardPage() {
    QWidget* page = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(page);

    // --- top bar: welcome + logout
    g_welcome = new QLabel;
    QPushButton* btnLogout = new QPushButton("Log Out");
    QHBoxLayout* topBar = new QHBoxLayout;
    topBar->addWidget(g_welcome);
    topBar->addStretch();
    topBar->addWidget(btnLogout);

    // --- header dashboard: numbers + generator button
    g_stats = new QLabel;
    QPushButton* btnGenerator = new QPushButton("Password Generator");
    QHBoxLayout* header = new QHBoxLayout;
    header->addWidget(g_stats);
    header->addStretch();
    header->addWidget(btnGenerator);

    // --- search row
    g_search = new QLineEdit;
    g_search->setPlaceholderText("Search by platform or username...");
    g_showPass = new QCheckBox("Show passwords");
    QHBoxLayout* searchRow = new QHBoxLayout;
    searchRow->addWidget(g_search);
    searchRow->addWidget(g_showPass);

    // --- table
    g_table = new QTableWidget;
    g_table->setColumnCount(4);
    g_table->setHorizontalHeaderLabels(QStringList() << "Platform" << "Username" << "Password" << "Strength");
    g_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    g_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    g_table->setSelectionMode(QAbstractItemView::SingleSelection);
    g_table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // --- action buttons
    QPushButton* btnAdd    = new QPushButton("Add");
    QPushButton* btnUpdate = new QPushButton("Update");
    QPushButton* btnDelete = new QPushButton("Delete");
    QPushButton* btnCopy   = new QPushButton("Copy Password");
    QPushButton* btnSort   = new QPushButton("Sort A-Z");
    QHBoxLayout* buttonRow = new QHBoxLayout;
    buttonRow->addWidget(btnAdd);
    buttonRow->addWidget(btnUpdate);
    buttonRow->addWidget(btnDelete);
    buttonRow->addWidget(btnCopy);
    buttonRow->addWidget(btnSort);

    layout->addLayout(topBar);
    layout->addLayout(header);
    layout->addLayout(searchRow);
    layout->addWidget(g_table);
    layout->addLayout(buttonRow);

    // [M18] CONNECT buttons to functions
    QObject::connect(btnAdd, &QPushButton::clicked, doAdd);
    QObject::connect(btnUpdate, &QPushButton::clicked, doUpdate);
    QObject::connect(btnDelete, &QPushButton::clicked, doDelete);
    QObject::connect(btnCopy, &QPushButton::clicked, doCopy);
    QObject::connect(btnSort, &QPushButton::clicked, doSort);
    QObject::connect(btnGenerator, &QPushButton::clicked, doGenerate);
    QObject::connect(btnLogout, &QPushButton::clicked, doLogout);
    QObject::connect(g_search, &QLineEdit::textChanged, refreshTable);
    QObject::connect(g_showPass, &QCheckBox::toggled, refreshTable);
    return page;
}

// [M19] PROGRAM START
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    srand((unsigned)time(nullptr));
    initVault(g_vault);

    QWidget window;
    window.setWindowTitle("Password Vault");
    window.resize(900, 560);

    g_stack = new QStackedWidget;
    g_stack->addWidget(buildLoginPage());       // index 0
    g_stack->addWidget(buildDashboardPage());   // index 1

    QVBoxLayout* root = new QVBoxLayout(&window);
    root->addWidget(g_stack);
    window.show();

    int result = app.exec();
    freeVault(g_vault);
    return result;
}
