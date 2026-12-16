#ifndef UI_H
#define UI_H

#include <QMainWindow>

class QLineEdit;
class QLabel;
class QPushButton;
class QRadioButton;
class QTextEdit;
class QWidget;

namespace Ui {
    class MainWindow {
    public:
        void setupUi(QMainWindow* mainWindow);

        QLineEdit* softwareInput = nullptr;
        QLineEdit* uidInput = nullptr;
        QTextEdit* challengeCodeInput = nullptr;
        QTextEdit* keyOutput = nullptr;
        QWidget* titleBar = nullptr;
        QLabel* dragIcon = nullptr;
        QPushButton* generateButton = nullptr;
        QPushButton* copyButton = nullptr;
        QPushButton* closeButton = nullptr;
        QRadioButton* salt1Radio = nullptr;
        QRadioButton* salt2Radio = nullptr;
    };
}

#endif // UI_H
