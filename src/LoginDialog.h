#pragma once
#include <QDialog>

class QComboBox;
class QLineEdit;

class LoginDialog : public QDialog {
    Q_OBJECT
public:
    explicit LoginDialog(QWidget* parent = nullptr);
    QString selectedRole() const;
    QString selectedUser() const;
private:
    QComboBox* roleCombo;
    QLineEdit* userEdit;
    QLineEdit* passwordEdit;
};
