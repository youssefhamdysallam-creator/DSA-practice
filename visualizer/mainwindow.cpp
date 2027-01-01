#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QRegularExpression>
#include <QGraphicsScene>
#include <QGraphicsTextItem>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    scene = new QGraphicsScene(this);
    ui->graphicsViewList->setScene(scene);
    ui->stackedWidgetPages->setCurrentIndex(0);   // always start on page 1
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButtonCreate_clicked()
{
    // split on any mix of spaces and commas
    const QStringList parts = ui->lineEditValues->text().split(
        QRegularExpression("[\\s,]+"), Qt::SkipEmptyParts);

    // check everything before touching the list
    QVector<int> values;
    for (const QString& part : parts) {
        bool ok = false;
        int value = part.toInt(&ok);
        if (!ok) {
            QMessageBox::warning(this, "Invalid value",
                                 "\"" + part + "\" is not a whole number.");
            return;
        }
        values.append(value);
    }

    list.clear();               // pressing Create again starts fresh
    for (int value : values)
        list.insertBack(value);

    ui->stackedWidgetPages->setCurrentIndex(1);   // show the linked list page
    draw();
}

void MainWindow::draw()
{
    scene->clear();

    for (int i = 0; i < list.size(); i++) {
        int value = 0;
        list.get(i, value);

        int x = i * 100;                      // each box sits further right
        scene->addRect(x, 0, 60, 40);         // x, y, width, height

        QGraphicsTextItem *text = scene->addText(QString::number(value));
        text->setPos(x + 18, 8);
    }
}

