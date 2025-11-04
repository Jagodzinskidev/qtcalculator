#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void numberClicked();
    void operationClicked();
    void equalClicked();
    void clearClicked();
    void commaClicked();
    void removeClicked();
    void negateClicked();
    void saveMemory();
    void readMemory();
    void clearMemory();

private:
    Ui::MainWindow *ui;

    QString numberOnScreen;
    double Number1 = 0;
    double currentInput = 0;
    double Memory = 0;
    char operation = 0;
};

#endif // MAINWINDOW_H
