#include "LoginDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>

LoginDialog::LoginDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Smart Hospital Login");
    setFixedSize(360, 220);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QHBoxLayout* roleLayout = new QHBoxLayout();
    QLabel* roleLabel = new QLabel("Role:");
    roleCombo = new QComboBox();
    roleCombo->addItems({"Admin", "Doctor", "Receptionist"});
    roleLayout->addWidget(roleLabel);
    roleLayout->addWidget(roleCombo);
    mainLayout->addLayout(roleLayout);

    QHBoxLayout* userLayout = new QHBoxLayout();
    QLabel* userLabel = new QLabel("Username:");
    userEdit = new QLineEdit();
    userLayout->addWidget(userLabel);
    userLayout->addWidget(userEdit);
    mainLayout->addLayout(userLayout);

    QHBoxLayout* passLayout = new QHBoxLayout();
    QLabel* passLabel = new QLabel("Password:");
    passwordEdit = new QLineEdit();
    passwordEdit->setEchoMode(QLineEdit::Password);
    passLayout->addWidget(passLabel);
    passLayout->addWidget(passwordEdit);
    mainLayout->addLayout(passLayout);

    QPushButton* loginBtn = new QPushButton("Login");
    QPushButton* cancelBtn = new QPushButton("Cancel");
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(loginBtn);
    buttonLayout->addWidget(cancelBtn);
    mainLayout->addLayout(buttonLayout);

    connect(loginBtn, &QPushButton::clicked, [this](){
        if (userEdit->text().isEmpty() || passwordEdit->text().isEmpty()) {
            return;
        }
        accept();
    });
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
}

QString LoginDialog::selectedRole() const {
    return roleCombo->currentText();
}

QString LoginDialog::selectedUser() const {
    return userEdit->text();
}
