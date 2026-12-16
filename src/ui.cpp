#include "ui.h"

#include <QtCore/qnamespace.h>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QFont>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QMessageBox>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QWidget>

namespace Ui {
    void MainWindow::setupUi(QMainWindow* mainWindow) {
        QWidget* centralWidget = new QWidget(mainWindow);
        mainWindow->setCentralWidget(centralWidget);
        centralWidget->setMinimumSize(640, 420);

        mainWindow->setWindowTitle("Ample Sound Register");
        QString iconPath = QDir(QCoreApplication::applicationDirPath()).filePath("resource/icon.png");
        if (QFileInfo::exists(iconPath))
            mainWindow->setWindowIcon(QIcon(iconPath));
        else
            QMessageBox::warning(nullptr, "Warning", "Icon file does not exist!");

        QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);

        QLabel* titleLabel = new QLabel("Ample Sound Register");
        titleLabel->setAlignment(Qt::AlignCenter);
        QFont titleFont = titleLabel->font();
        titleFont.setPointSize(titleFont.pointSize() + 2);
        titleFont.setBold(true);
        titleLabel->setFont(titleFont);
        mainLayout->addWidget(titleLabel);

        QFormLayout* inputLayout = new QFormLayout();
        softwareInput = new QLineEdit(centralWidget);
        softwareInput->setPlaceholderText("Refer to the abbr. in Activator");
        uidInput = new QLineEdit(centralWidget);
        uidInput->setPlaceholderText("Composed of letters and numbers");
        challengeCodeInput = new QLineEdit(centralWidget);
        challengeCodeInput->setPlaceholderText("Copy from the Offline page");

        inputLayout->addRow("Software Abbreviation", softwareInput);
        inputLayout->addRow("User ID", uidInput);
        inputLayout->addRow("Challenge Code", challengeCodeInput);
        mainLayout->addLayout(inputLayout);

        QHBoxLayout* actionLayout = new QHBoxLayout();
        generateButton = new QPushButton("Generate Key", centralWidget);
        copyButton = new QPushButton("Copy Key", centralWidget);
        copyButton->setEnabled(false);
        actionLayout->addWidget(generateButton);
        actionLayout->addWidget(copyButton);
        mainLayout->addLayout(actionLayout);

        QLabel* outputLabel = new QLabel("Registration Key", centralWidget);
        mainLayout->addWidget(outputLabel);
        keyOutput = new QTextEdit(centralWidget);
        keyOutput->setReadOnly(true);
        keyOutput->setAcceptRichText(false);
        keyOutput->setPlaceholderText("The generated key will appear here");
        keyOutput->setMinimumHeight(90);
        mainLayout->addWidget(keyOutput);
    }
}; // namespace Ui
