#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPoint>
#include <vector>

// 确保 Ui 命名空间的前向声明正确
namespace Ui {
    class MainWindow;
}

class MainWindow : public QMainWindow {
    // Q_OBJECT  // 需要用到信号和槽时要加回来

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void generateKey();
    const std::vector<QString> salt = {
        "AmpleThisIsNewStart!Sound",
        "XSDAmpleThisIsNewStart!SoundCJ",
    };
    int salt_num = 0;
    QPoint dragPosition;
    bool dragging = false;

    Ui::MainWindow* ui;
};

#endif // MAINWINDOW_H
