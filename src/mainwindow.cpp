#include "mainwindow.h"

#include <QApplication>
#include <QClipboard>
#include <QCryptographicHash>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTextEdit>

#include "ui.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    ui = new Ui::MainWindow();
    ui->setupUi(this);

    connect(ui->generateButton, &QPushButton::clicked, this, &MainWindow::generateKey);
    connect(ui->copyButton, &QPushButton::clicked, this, [this]() {
        QApplication::clipboard()->setText(ui->keyOutput->toPlainText());
    });
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::generateKey() {
    const QString challengeCodeInput = ui->challengeCodeInput->text();
    if (challengeCodeInput.isEmpty()) {
        ui->keyOutput->clear();
        ui->copyButton->setEnabled(false);
        QMessageBox::warning(this, "Invalid challenge code", "Please enter a challenge code.");
        return;
    }

    const QString uid = ui->uidInput->text();
    const QString software = ui->softwareInput->text();
    const QString challengeCode = challengeCodeInput.left(challengeCodeInput.size() - 1)
                                      .split('#').last();
    const QString source = QStringLiteral("AmpleSoundUser")
                           + uid
                           + challengeCode
                           + QStringLiteral("App")
                           + software
                           + salt[salt_num]
                           + QStringLiteral("WindowsIsStable");
    const QString key = QString::fromLatin1(
        QCryptographicHash::hash(source.toUtf8(), QCryptographicHash::Md5).toHex().toUpper());
    ui->keyOutput->setPlainText(key);
    ui->copyButton->setEnabled(true);
}
