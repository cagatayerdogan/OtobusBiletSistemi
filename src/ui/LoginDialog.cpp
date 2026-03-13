#include "LoginDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

LoginDialog::LoginDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle(QStringLiteral("Kullanıcı Girişi"));
    setFixedSize(300, 150);

    auto* layout = new QVBoxLayout(this);

    auto* userLayout = new QHBoxLayout();
    userLayout->addWidget(new QLabel(QStringLiteral("Kullanıcı Adı:")));
    m_usernameEdit = new QLineEdit();
    userLayout->addWidget(m_usernameEdit);

    auto* passLayout = new QHBoxLayout();
    passLayout->addWidget(new QLabel(QStringLiteral("Şifre:")));
    m_passwordEdit = new QLineEdit();
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    passLayout->addWidget(m_passwordEdit);

    auto* loginBtn = new QPushButton(QStringLiteral("Giriş Yap"));
    connect(loginBtn, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);

    layout->addLayout(userLayout);
    layout->addLayout(passLayout);
    layout->addWidget(loginBtn);
}

bool LoginDialog::isAdmin() const {
    return m_isAdmin;
}

void LoginDialog::onLoginClicked() {
    QString user = m_usernameEdit->text().trimmed();
    QString pass = m_passwordEdit->text().trimmed();

    if (user == "admin" && pass == "admin") {
        m_isAdmin = true;
        accept();
    } else if (user == "user" && pass == "user") {
        m_isAdmin = false;
        accept();
    } else {
        QMessageBox::warning(this, QStringLiteral("Hata"), QStringLiteral("Geçersiz kullanıcı adı veya şifre!"));
    }
}
