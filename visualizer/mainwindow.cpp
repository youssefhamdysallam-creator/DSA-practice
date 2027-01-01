#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QRegularExpression>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QPolygonF>
#include <QPen>
#include <QBrush>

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
        int tip = x + 100;
        scene->addLine(x + 60, 20, tip - 12, 20);          // shaft

        QPolygonF head;
        head << QPointF(tip-2, 20)                           // point
             << QPointF(tip - 12, 13)                      // top corner
             << QPointF(tip - 12, 27);                     // bottom corner
        scene->addPolygon(head, QPen(Qt::blue), QBrush(Qt::blue));
    }
    QPen dashed(Qt::green);
    dashed.setWidth(3);
    dashed.setDashPattern({4, 3});
    int endX = list.size() * 100;                    // where the next node would be
    scene->addEllipse(endX, -5, 50, 50, dashed);             // 50 x 50 circle, centred on y = 20

    QGraphicsTextItem *end = scene->addText("NULL");
    end->setDefaultTextColor(Qt::red);
    end->setPos(endX + 6, 8);                        // inside the circle
}

