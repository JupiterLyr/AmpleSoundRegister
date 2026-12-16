#include "mainwindow.h"

#include <QApplication>
#include <QClipboard>
#include <QCryptographicHash>
#include <QEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QTextEdit>

#include "ui.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    ui = new Ui::MainWindow();
    ui->setupUi(this);
    ui->dragIcon->installEventFilter(this);

    connect(ui->closeButton, &QPushButton::clicked, this, [this]() {
        close();
    });
    connect(ui->generateButton, &QPushButton::clicked, this, &MainWindow::generateKey);
    connect(ui->copyButton, &QPushButton::clicked, this, [this]() {
        QApplication::clipboard()->setText(ui->keyOutput->toPlainText());
    });
    connect(ui->salt1Radio, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked)
            salt_num = 0;
    });
    connect(ui->salt2Radio, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked)
            salt_num = 1;
    });
}

MainWindow::~MainWindow() {
    delete ui;
}

bool MainWindow::eventFilter(QObject* watched, QEvent* event) {
    if (watched == ui->dragIcon) {
        if (event->type() == QEvent::MouseButtonPress) {
            auto* mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                dragging = true;
                dragPosition = mouseEvent->globalPosition().toPoint() - frameGeometry().topLeft();
                ui->dragIcon->setCursor(Qt::ClosedHandCursor);
                return true;
            }
        } else if (event->type() == QEvent::MouseMove && dragging) {
            auto* mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->buttons() & Qt::LeftButton) {
                move(mouseEvent->globalPosition().toPoint() - dragPosition);
                return true;
            }
        } else if (event->type() == QEvent::MouseButtonRelease) {
            auto* mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                dragging = false;
                ui->dragIcon->setCursor(Qt::OpenHandCursor);
                return true;
            }
        }
    }

    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::generateKey() {
    const QString challengeCodeInput = ui->challengeCodeInput->toPlainText();
    if (challengeCodeInput.isEmpty()) {
        ui->keyOutput->clear();
        ui->copyButton->setEnabled(false);
        QMessageBox messageBox(this);
        messageBox.setIcon(QMessageBox::Warning);
        messageBox.setText("Please enter a challenge code.");
        messageBox.setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        messageBox.exec();
        return;
    }

    const QString uid = ui->uidInput->text();
    QRegularExpression re("^[a-z0-9]+$");
    if (!re.match(uid).hasMatch()) {
        QMessageBox messageBox(this);
        messageBox.setIcon(QMessageBox::Critical);
        messageBox.setText("UID can only contain lowercase letters and numbers!");
        messageBox.setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
        messageBox.exec();
        return;
    }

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
    ui->copyButton->setCursor(Qt::PointingHandCursor);
}
