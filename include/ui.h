#ifndef UI_H
#define UI_H

#include <QMainWindow>

class QLineEdit;
class QPushButton;
class QTextEdit;

namespace Ui {
    class MainWindow {
    public:
        void setupUi(QMainWindow* mainWindow);

        QLineEdit* softwareInput = nullptr;
        QLineEdit* uidInput = nullptr;
        QLineEdit* challengeCodeInput = nullptr;
        QTextEdit* keyOutput = nullptr;
        QPushButton* generateButton = nullptr;
        QPushButton* copyButton = nullptr;
    };
}

#endif // UI_H
