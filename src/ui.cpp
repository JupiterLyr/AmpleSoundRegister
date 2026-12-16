#include "ui.h"

#include <QtCore/qnamespace.h>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFont>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QMessageBox>
#include <QLineEdit>
#include <QPixmap>
#include <QPushButton>
#include <QRadioButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QWidget>

namespace Ui {
    void MainWindow::setupUi(QMainWindow* mainWindow) {
        mainWindow->setWindowFlags(Qt::FramelessWindowHint | Qt::Window);

        QWidget* centralWidget = new QWidget(mainWindow);
        centralWidget->setObjectName("centralWidget");
        mainWindow->setCentralWidget(centralWidget);

        QFile styleFile(":/resource/styles.qss");
        if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text))
            mainWindow->setStyleSheet(QString::fromUtf8(styleFile.readAll()));

        mainWindow->setWindowTitle("Ample Sound Register");
        QString iconPath = QDir(QCoreApplication::applicationDirPath()).filePath("resource/icon.png");
        if (QFileInfo::exists(iconPath))
            mainWindow->setWindowIcon(QIcon(iconPath));
        else {
            QMessageBox messageBox(mainWindow);
            messageBox.setIcon(QMessageBox::Warning);
            messageBox.setText("Icon file does not exist!");
            messageBox.setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
            messageBox.exec();
        }

        QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
        mainLayout->setContentsMargins(24, 18, 24, 24);
        mainLayout->setSpacing(12);
        mainLayout->setSizeConstraint(QLayout::SetFixedSize);

        titleBar = new QWidget(centralWidget);
        titleBar->setObjectName("titleBar");
        titleBar->setMinimumWidth(560);
        QHBoxLayout* headerLayout = new QHBoxLayout(titleBar);
        headerLayout->setContentsMargins(0, 0, 0, 8);

        dragIcon = new QLabel(titleBar);
        dragIcon->setObjectName("dragIcon");
        dragIcon->setPixmap(QPixmap(":/resource/drag-dots.svg"));
        dragIcon->setScaledContents(true);
        dragIcon->setFixedSize(22, 22);
        dragIcon->setCursor(Qt::OpenHandCursor);

        QLabel* titleLabel = new QLabel("Ample Sound Register", titleBar);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setAlignment(Qt::AlignCenter);
        titleLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
        QFont titleFont = titleLabel->font();
        titleFont.setPointSize(titleFont.pointSize() + 2);
        titleFont.setBold(true);
        titleLabel->setFont(titleFont);
        closeButton = new QPushButton(QStringLiteral("×"), centralWidget);
        closeButton->setObjectName("closeButton");
        closeButton->setFixedSize(34, 34);
        closeButton->setFocusPolicy(Qt::NoFocus);
        closeButton->setToolTip("Close");
        closeButton->setCursor(Qt::PointingHandCursor);
        headerLayout->addWidget(dragIcon, 0, Qt::AlignVCenter);
        headerLayout->addWidget(titleLabel, 1);
        headerLayout->addWidget(closeButton, 0, Qt::AlignTop | Qt::AlignRight);
        mainLayout->addWidget(titleBar);

        QFormLayout* inputLayout = new QFormLayout();
        softwareInput = new QLineEdit(centralWidget);
        softwareInput->setPlaceholderText("Refer to the abbr. in Activator");
        uidInput = new QLineEdit(centralWidget);
        uidInput->setPlaceholderText("Composed of lowercase letters and numbers");
        QWidget* saltWidget = new QWidget(centralWidget);
        QHBoxLayout* saltLayout = new QHBoxLayout(saltWidget);
        saltLayout->setContentsMargins(0, 6, 0, 6);
        saltLayout->setSpacing(12);
        salt1Radio = new QRadioButton("Salt 1# (Default)", saltWidget);
        salt2Radio = new QRadioButton("Salt 2#", saltWidget);
        salt1Radio->setChecked(true);
        salt1Radio->setFocusPolicy(Qt::NoFocus);
        salt2Radio->setFocusPolicy(Qt::NoFocus);
        saltLayout->addWidget(salt1Radio, 1);
        saltLayout->addWidget(salt2Radio, 1);

        challengeCodeInput = new QTextEdit(centralWidget);
        challengeCodeInput->setPlaceholderText("Copy from the Offline page");
        challengeCodeInput->setFixedHeight(3 * challengeCodeInput->fontMetrics().lineSpacing() + 28);

        inputLayout->addRow("Software Abbreviation", softwareInput);
        inputLayout->addRow("User ID", uidInput);
        inputLayout->addRow("Salt", saltWidget);
        inputLayout->addRow("Challenge Code", challengeCodeInput);
        mainLayout->addLayout(inputLayout);

        QHBoxLayout* actionLayout = new QHBoxLayout();
        generateButton = new QPushButton("Generate Key", centralWidget);
        copyButton = new QPushButton("Copy Key", centralWidget);
        generateButton->setFocusPolicy(Qt::NoFocus);
        generateButton->setCursor(Qt::PointingHandCursor);
        copyButton->setFocusPolicy(Qt::NoFocus);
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
        keyOutput->setFixedHeight(3 * keyOutput->fontMetrics().lineSpacing() + 28);
        mainLayout->addWidget(keyOutput);

        mainWindow->adjustSize();
        mainWindow->setFixedSize(mainWindow->sizeHint());
    }
}; // namespace Ui
