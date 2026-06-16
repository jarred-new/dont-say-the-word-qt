//#include "mainwindow.h"
//#include "ui_mainwindow.h"

//MainWindow::MainWindow(QWidget *parent) :
//    QMainWindow(parent),
//    ui(new Ui::MainWindow)
//{
//    ui->setupUi(this);
//}

//MainWindow::~MainWindow()
//{
//    delete ui;
//}

#include "mainwindow.h"
#include "ui_mainwindow.h"

//#include <QRandomGenerator>

#include <QTime>
#include <cstdlib>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    qsrand(QTime::currentTime().msec());
    timer = new QTimer(this);

    loadWords();

    score = 0;
    secondsLeft = 60;

    connect(ui->startBtn,SIGNAL(clicked()),
            this,SLOT(startGame()));

    connect(ui->correctBtn,SIGNAL(clicked()),
            this,SLOT(correctWord()));

    connect(ui->skipBtn,SIGNAL(clicked()),
            this,SLOT(nextWord()));

    connect(timer,SIGNAL(timeout()),
            this,SLOT(updateTimer()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::loadWords()
{
    words << "Apple"
          << "School"
          << "Computer"
          << "Basketball"
          << "Ocean"
          << "Telephone"
          << "Pizza"
          << "Mountain"
          << "Airplane"
          << "Doctor"
          << "Star"
          << "Sky"
          << "Sunshine"
          << "Dog"
          << "Cat"
          << "Chocolate"
          << "Banana"
          << "Television"
          << "Library"
          << "Bridge";
}

void MainWindow::startGame()
{
    score = 0;
    secondsLeft = 60;

    ui->lblScore->setText("Score: 0");

    timer->start(1000);

    nextWord();
}

void MainWindow::nextWord()
{
    int index = qrand() % words.size();

    ui->label->setText(words[index]);
}

void MainWindow::correctWord()
{
    score++;

    ui->lblScore->setText(
        QString("Score: %1").arg(score));

    nextWord();
}

void MainWindow::updateTimer()
{
    secondsLeft--;

    ui->lblTimer->setText(
        QString("Time: %1").arg(secondsLeft));

    if(secondsLeft <= 0)
    {
        endGame();
    }
}

void MainWindow::endGame()
{
    timer->stop();

    QMessageBox::information(
        this,
        "Game Over",
        QString("Final Score: %1").arg(score));
}
