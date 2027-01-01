#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QRegularExpression>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QPolygonF>
#include <QPen>
#include <QBrush>
#include <QInputDialog>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    scene = new QGraphicsScene(this);
    ui->graphicsViewList->setScene(scene);
    ui->stackedWidgetPages->setCurrentIndex(0);   // always start on page 1
    showExplanation(false);
    connect(ui->stackedWidgetPages, &QStackedWidget::currentChanged,
            this, [this](int index)
            {
                ui->toolBar->setVisible(index == 1);
            });
    ui->toolBar->setVisible(
        ui->stackedWidgetPages->currentIndex() == 1
        );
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
    QGraphicsTextItem *headText = scene->addText("head", QFont("Arial", 16, QFont::Bold));
    headText->setDefaultTextColor(Qt::darkMagenta);
    headText->setPos(-100, 3);

    QPen headPen(Qt::darkMagenta, 3);
    scene->addLine(-36, 20, -3, 20, headPen);
    scene->addLine(-12, 14, -3, 20, headPen);
    scene->addLine(-12, 26, -3, 20, headPen);
}


void MainWindow::on_actionBack_triggered()
{
    bool ok = false;
    int value = QInputDialog::getInt(this, "Insert back", "Value:",
                                     0, -999, 999, 1, &ok);
    if (!ok) return;          // user pressed Cancel

    startInsertBack(value);   // starts the explanation
}

void MainWindow::startInsertBack(int value)
{
    insertingFront = false;
    ui->codeList->clear();          // remove the previous operation's code
    ui->codeList->addItems({
        "void insertBack(int value) {",
        "    Node* n = new Node{value, nullptr};",
        "    count++;",
        "    if (head == nullptr) {",
        "        head = n;",
        "        return;",
        "    }",
        "    Node* current = head;",
        "    while (current->next != nullptr)",
        "        current = current->next;",
        "    current->next = n;",
        "}"});

    newValue = value;
    oldSize = list.size();
    steps.clear();
    steps << Step{1, "Create the new node", -1, 1}
          << Step{2, "The list will be one longer", -1, 1}
          << Step{3, "Is the list empty?", -1, 1};

    if (oldSize == 0) {
        steps << Step{4, "Yes, so head points to the new node", -1, 2};
    } else {
        steps << Step{7, "No. current starts at head", 0, 1};
        for (int i = 0; i < oldSize - 1; i++) {
            steps << Step{8, "Is there a next node? Yes", i, 1}
                  << Step{9, "Move current forward", i + 1, 1};
        }
        steps << Step{8, "Is there a next node? No, stop", oldSize - 1, 1}
              << Step{10, "Link the last node to the new one", oldSize - 1, 2};
    }
    stepIndex = 0;
    showExplanation(true);
    showStep();
}

void MainWindow::showStep()
{
    const Step &s = steps[stepIndex];
    if (s.node == 2 && list.size() == oldSize) {
        if (insertingFront) list.insertFront(newValue);
        else                list.insertBack(newValue);
    }
    // went back to before the insert, so undo it
    if (s.node != 2 && list.size() > oldSize) {
        if (insertingFront) list.removeFront();
        else                list.removeBack();
    }
    ui->backButton->setEnabled(stepIndex > 0);
    draw();

    if (s.current >= 0) {                          // highlight current
        int x = s.current * 100;
        QColor orange(230, 110, 0);
        scene->addRect(x, 0, 60, 40, QPen(orange, 4));

        QGraphicsTextItem *curText =
            scene->addText("current", QFont("Arial", 14, QFont::Bold));
        curText->setDefaultTextColor(orange);
        curText->setPos(x + 30 - curText->boundingRect().width() / 2, 42);  // centred below
    }
    if (s.node == 1 || s.node == 3) {           // new node, not linked yet
        int x = insertingFront ? 0 : oldSize * 100;
        scene->addRect(x, 80, 60, 40, QPen(Qt::darkGreen, 3));
        scene->addText(QString::number(newValue))->setPos(x + 18, 88);
        scene->addText("n")->setPos(x + 22, 122);
    }
    if (s.node == 1) {                  // n->next is still nullptr
        int x = insertingFront ? 0 : oldSize * 100;
        scene->addLine(x + 60, 100, x + 100, 100);
        scene->addLine(x + 90, 95, x + 100, 100);
        scene->addLine(x + 90, 105, x + 100, 100);
        scene->addEllipse(x + 100, 75, 50, 50, QPen(Qt::red, 2, Qt::DashLine));
        scene->addText("NULL")->setPos(x + 106, 88);
    }
    if (s.node == 3) {                          // arrow from n up to head
        scene->addLine(30, 80, 30, 46, QPen(Qt::darkGreen, 2));
        scene->addLine(25, 54, 30, 46, QPen(Qt::darkGreen, 2));
        scene->addLine(35, 54, 30, 46, QPen(Qt::darkGreen, 2));
    }
    ui->codeList->setCurrentRow(s.line);    // highlight the code line
    ui->explanationLabel->setText(s.text);
    ui->nextButton->setText(stepIndex < steps.size() - 1 ? "Next" : "Done");
}

void MainWindow::showExplanation(bool visible)
{
    ui->codeList->setVisible(visible);
    ui->explanationLabel->setVisible(visible);
    ui->nextButton->setVisible(visible);
    ui->menubar->setEnabled(!visible);
    ui->backButton->setVisible(visible);
}


void MainWindow::on_nextButton_clicked()
{
    if (stepIndex < steps.size() - 1) {
        stepIndex++;
        showStep();
    } else {
        showExplanation(false);
        draw();
    }
}


void MainWindow::on_actionFront_triggered()
{
    bool ok = false;
    int value = QInputDialog::getInt(this, "Insert front", "Value:",
                                     0, -999, 999, 1, &ok);
    if (ok) startInsertFront(value);
}

void MainWindow::startInsertFront(int value)
{
    ui->codeList->clear();
    ui->codeList->addItems({
        "void insertFront(int value) {",            // 0
        "    Node* n = new Node{value, nullptr};",  // 1
        "    count++;",                             // 2
        "    n->next = head;",                      // 3
        "    head = n;",                            // 4
        "}"});

    insertingFront = true;
    newValue = value;
    oldSize = list.size();
    steps.clear();
    // last number: 1 = waiting, 3 = points to head, 2 = linked in
    steps << Step{1, "Create the new node", -1, 1}
          << Step{2, "The list will be one longer", -1, 1}
          << Step{3, "Point the new node to the current head", -1, 3}
          << Step{4, "Move head to the new node", -1, 2};

    stepIndex = 0;
    showExplanation(true);
    showStep();
}


void MainWindow::on_backButton_clicked()
{
        if (stepIndex > 0) {
            stepIndex--;
            showStep();
        }

}



