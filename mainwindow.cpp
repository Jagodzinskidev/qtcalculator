#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <cmath>

#define M_PI 3.14159265358979323846

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->Button1, &QPushButton::clicked, this, &MainWindow::numberClicked);
    connect(ui->Button2, &QPushButton::clicked, this, &MainWindow::numberClicked);
    connect(ui->Button3, &QPushButton::clicked, this, &MainWindow::numberClicked);
    connect(ui->Button4, &QPushButton::clicked, this, &MainWindow::numberClicked);
    connect(ui->Button5, &QPushButton::clicked, this, &MainWindow::numberClicked);
    connect(ui->Button6, &QPushButton::clicked, this, &MainWindow::numberClicked);
    connect(ui->Button7, &QPushButton::clicked, this, &MainWindow::numberClicked);
    connect(ui->Button8, &QPushButton::clicked, this, &MainWindow::numberClicked);
    connect(ui->Button9, &QPushButton::clicked, this, &MainWindow::numberClicked);
    connect(ui->Button0, &QPushButton::clicked, this, &MainWindow::numberClicked);
    connect(ui->Sum, &QPushButton::clicked, this, &MainWindow::operationClicked);
    connect(ui->Subtract, &QPushButton::clicked, this, &MainWindow::operationClicked);
    connect(ui->Multiply, &QPushButton::clicked, this, &MainWindow::operationClicked);
    connect(ui->Divide, &QPushButton::clicked, this, &MainWindow::operationClicked);
    connect(ui->Modulo, &QPushButton::clicked, this, &MainWindow::operationClicked);
    connect(ui->Power, &QPushButton::clicked, this, &MainWindow::operationClicked);
    connect(ui->Root, &QPushButton::clicked, this, &MainWindow::operationClicked);
    connect(ui->Sin, &QPushButton::clicked, this, &MainWindow::operationClicked);
    connect(ui->Cos, &QPushButton::clicked, this, &MainWindow::operationClicked);
    connect(ui->Equal, &QPushButton::clicked, this, &MainWindow::equalClicked);
    connect(ui->Clear, &QPushButton::clicked, this, &MainWindow::clearClicked);
    connect(ui->Comma, &QPushButton::clicked, this, &MainWindow::commaClicked);
    connect(ui->Remove, &QPushButton::clicked, this, &MainWindow::removeClicked);
    connect(ui->Negate, &QPushButton::clicked, this, &MainWindow::negateClicked);
    connect(ui->MemoryClear, &QPushButton::clicked, this, &MainWindow::clearMemory);
    connect(ui->MemoryRead, &QPushButton::clicked, this, &MainWindow::readMemory);
    connect(ui->MemorySave, &QPushButton::clicked, this, &MainWindow::saveMemory);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::numberClicked()
{
    QString digit = qobject_cast<QPushButton*>(sender())->text();
    numberOnScreen += digit;
    ui->Screen->display(numberOnScreen.toDouble());
}

void MainWindow::commaClicked()
{
    if (!numberOnScreen.contains('.')) {
        if (numberOnScreen.isEmpty())
            numberOnScreen = "0";
        numberOnScreen += '.';
        ui->Screen->display(numberOnScreen.toDouble());
    }
}

void MainWindow::negateClicked()
{
    if (numberOnScreen.startsWith('-'))
        numberOnScreen.remove(0, 1);
    else
        numberOnScreen = "-" + numberOnScreen;

    ui->Screen->display(numberOnScreen.toDouble());
}

void MainWindow::removeClicked()
{
    if (numberOnScreen.length() > 1) {
        numberOnScreen.chop(1);
    } else {
        numberOnScreen = "0";
    }
    ui->Screen->display(numberOnScreen.toDouble());
}


void MainWindow::clearClicked()
{
    Number1 = 0;
    currentInput = 0;
    operation = 0;
    numberOnScreen = "0";
    ui->Screen->display(0);
}

void MainWindow::operationClicked()
{
    QString opText = qobject_cast<QPushButton*>(sender())->text();
    char op = opText[0].toLatin1();
    double val = numberOnScreen.toDouble();

    if (op == 'S') { //sin
        val = sin(val * M_PI / 180);
        numberOnScreen = QString::number(val, 'f', 4);
        ui->Screen->display(numberOnScreen);
        ui->History2->setText(ui->History1->text());
        ui->History1->setText(numberOnScreen);
        operation = 0;
        return;
    }
    if (op == 'C') { //cos
        val = cos(val * M_PI / 180);
        numberOnScreen = QString::number(val, 'f', 4);
        ui->Screen->display(numberOnScreen);

        ui->History2->setText(ui->History1->text());
        ui->History1->setText(numberOnScreen);

        operation = 0;
        return;
    }
    if (op == '^') { // ^2
        val = pow(val, 2);
        numberOnScreen = QString::number(val, 'f', 4);
        ui->Screen->display(numberOnScreen);
        ui->History2->setText(ui->History1->text());
        ui->History1->setText(numberOnScreen);
        operation = 0;
        return;
    }
    if (op == 's') { // sqrt()
        if (val < 0) val = 0;
        else val = sqrt(val);
        numberOnScreen = QString::number(val, 'f', 4);
        ui->Screen->display(numberOnScreen);
        ui->History2->setText(ui->History1->text());
        ui->History1->setText(numberOnScreen);
        operation = 0;
        return;
    }

    Number1 = val;
    numberOnScreen = "0";
    operation = op;
    ui->Screen->display(0);
}


void MainWindow::equalClicked()
{
    currentInput = numberOnScreen.toDouble();
    double result = 0;

    switch (operation)
    {
    case '+': result = Number1 + currentInput; break;
    case '-': result = Number1 - currentInput; break;
    case 'x': result = Number1 * currentInput; break;
    case '/': result = (currentInput != 0) ? Number1 / currentInput : 0; break;
    case '%': {
        int a = static_cast<int>(Number1);
        int b = static_cast<int>(currentInput);
        result = (b != 0) ? (a % b) : 0;
        break;
    }
    default:
        result = currentInput;
        break;
    }
    ui->History2->setText(ui->History1->text());
    ui->History1->setText(QString::number(result));
    numberOnScreen = QString::number(result);
    Number1 = result;
    currentInput = 0;
    operation = 0;
    ui->Screen->display(result);
}

void MainWindow::saveMemory()
{
    Memory = numberOnScreen.toDouble();
}


void MainWindow::readMemory()
{
    numberOnScreen = QString::number(Memory);
    currentInput = Memory;
    ui->Screen->display(numberOnScreen);
}

void MainWindow::clearMemory()
{
    Memory = 0;
}
