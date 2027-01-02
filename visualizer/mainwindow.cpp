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
    ui->menubar->setVisible(false);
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
    ui->menubar->setVisible(true);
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
    deleting = false;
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
    if (deleting) {
        bool gone = (s.node == 6 || s.node == 4);
        if (gone && list.size() == oldSize) {
            if (deletingBack) list.removeBack();
            else              list.removeFront();
        }
        if (!gone && list.size() < oldSize) {
            if (deletingBack) list.insertBack(removedValue);
            else              list.insertFront(removedValue);
        }
    } else {
        if (s.node == 2 && list.size() == oldSize) {
            if (insertingFront) list.insertFront(newValue);
            else                list.insertBack(newValue);
        }
        if (s.node != 2 && list.size() > oldSize) {
            if (insertingFront) list.removeFront();
            else                list.removeBack();
        }
    }
    ui->backButton->setEnabled(stepIndex > 0);
    draw();
    if (s.node == 5) {                       // temp marks the first node
        scene->addRect(0, 0, 60, 40, QPen(Qt::red, 4));
        scene->addText("temp")->setPos(12, 42);
    }
    if (s.node == 6 && !deletingBack) {                       // unlinked, not deleted yet
        scene->addRect(0, 80, 60, 40, QPen(Qt::red, 3));
        scene->addText(QString::number(removedValue))->setPos(18, 88);
        scene->addText("temp")->setPos(12, 122);

        // temp->next still points to the second node (or NULL)
        int top = (list.size() == 0) ? 46 : 42;
        QPen linkPen(Qt::red, 2);
        scene->addLine(30, 80, 30, top, linkPen);
        scene->addLine(25, top + 8, 30, top, linkPen);
        scene->addLine(35, top + 8, 30, top, linkPen);
    }
    if (s.node == 6 && deletingBack) {       // unlinked last node
        int x = (oldSize - 1) * 100;
        scene->addRect(x, 80, 60, 40, QPen(Qt::red, 3));
        scene->addText(QString::number(removedValue))->setPos(x + 18, 88);
        scene->addText("current")->setPos(x + 5, 122);

        // current->next is still nullptr
        scene->addLine(x + 60, 100, x + 100, 100);
        scene->addLine(x + 90, 95, x + 100, 100);
        scene->addLine(x + 90, 105, x + 100, 100);
        scene->addEllipse(x + 100, 75, 50, 50, QPen(Qt::red, 2, Qt::DashLine));
        scene->addText("NULL")->setPos(x + 106, 88);
    }

    QColor green(0, 140, 70);

    if (s.prev >= 0) {                  // green box around prev's node
        int x = s.prev * 100;
        scene->addRect(x - 5, -5, 70, 50, QPen(green, 4));
        QGraphicsTextItem *p = scene->addText("prev", QFont("Arial", 14, QFont::Bold));
        p->setDefaultTextColor(green);
        p->setPos(x + 5, -38);
    }

    if (s.prev == -2) {                 // prev points to a NULL circle
        QPen pen(green, 3);
        scene->addEllipse(-100, -95, 50, 50, QPen(green, 3, Qt::DashLine));
        scene->addText("NULL")->setPos(-94, -82);

        QGraphicsTextItem *p = scene->addText("prev", QFont("Arial", 14, QFont::Bold));
        p->setDefaultTextColor(green);
        p->setPos(5, -85);

        scene->addLine(2, -70, -47, -70, pen);
        scene->addLine(-37, -76, -47, -70, pen);
        scene->addLine(-37, -64, -47, -70, pen);
    }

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
    deleting = false;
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

void MainWindow::startSearch(int value)
{
    deleting = false;
    ui->codeList->clear();
    ui->codeList->addItems({
        "bool contains(int value) const {",   // 0
        "    Node* current = head;",          // 1
        "    while (current != nullptr) {",   // 2
        "        if (current->data == value)", // 3
        "            return true;",           // 4
        "        current = current->next;",   // 5
        "    }",                              // 6
        "    return false;",                  // 7
        "}"});

    oldSize = list.size();                    // the size stays the same
    steps.clear();
    steps << Step{1, "current starts at head", oldSize > 0 ? 0 : -1, 0};

    bool found = false;
    for (int i = 0; i < oldSize && !found; i++) {
        int data = 0;
        list.get(i, data);
        steps << Step{2, "current is a node, so keep going", i, 0}
              << Step{3, QString("Is %1 equal to %2?").arg(data).arg(value), i, 0};

        if (data == value) {
            found = true;
            steps << Step{4, "Yes! Return true", i, 0};
        } else {
            int next = (i + 1 < oldSize) ? i + 1 : -1;   // -1 = nullptr
            steps << Step{5, "No. Move to the next node", next, 0};
        }
    }

    if (!found) {
        steps << Step{2, "current is nullptr, so the loop ends", -1, 0}
              << Step{7, "Not found. Return false", -1, 0};
    }

    stepIndex = 0;
    showExplanation(true);
    showStep();
}


void MainWindow::on_actionFind_triggered()
{
    bool ok = false;
    int value = QInputDialog::getInt(this, "Search", "Value:",
                                     0, -999, 999, 1, &ok);
    if (ok) startSearch(value);
}


void MainWindow::on_actionDeleteFront_triggered()
{
    if (ui->stackedWidgetPages->currentIndex() != 1) return;
    startDeleteFront();
}

void MainWindow::startDeleteFront()
{
    deletingBack = false;
    ui->codeList->clear();
    ui->codeList->addItems({
        "bool removeFront() {",                   // 0
        "    if (head == nullptr) return false;", // 1
        "    Node* temp = head;",                 // 2
        "    head = head->next;",                 // 3
        "    delete temp;",                       // 4
        "    count--;",                           // 5
        "    return true;",                       // 6
        "}"});

    deleting = true;
    oldSize = list.size();
    list.get(0, removedValue);        // remember it, so Back can restore it
    steps.clear();

    // picture: 5 = temp marks node, 6 = unlinked, 4 = deleted
    if (oldSize == 0) {
        steps << Step{1, "The list is empty, so return false", -1, 0};
    } else {
        steps << Step{1, "Is the list empty? No", -1, 0}
              << Step{2, "temp remembers the first node", -1, 5}
              << Step{3, "Move head to the second node", -1, 6}
              << Step{4, "Free the old node's memory", -1, 4}
              << Step{5, "The list is one shorter", -1, 4}
              << Step{6, "Done, return true", -1, 4};
    }

    stepIndex = 0;
    showExplanation(true);
    showStep();
}

void MainWindow::startDeleteBack()
{
    ui->codeList->clear();
    ui->codeList->addItems({
        "bool removeBack() {",                    // 0
        "    if (head == nullptr) return false;", // 1
        "    if (head->next == nullptr) {",       // 2
        "        delete head;",                   // 3
        "        head = nullptr;",                // 4
        "        count--;",                       // 5
        "        return true;",                   // 6
        "    }",                                  // 7
        "    Node* prev = nullptr;",              // 8
        "    Node* current = head;",              // 9
        "    while (current->next != nullptr) {", // 10
        "        prev = current;",                // 11
        "        current = current->next;",       // 12
        "    }",                                  // 13
        "    prev->next = nullptr;",              // 14
        "    delete current;",                    // 15
        "    count--;",                           // 16
        "    return true;",                       // 17
        "}"});

    deleting = true;
    deletingBack = true;
    oldSize = list.size();
    list.get(oldSize - 1, removedValue);
    steps.clear();

    if (oldSize == 0) {
        steps << Step{1, "Is the list empty? Yes, so return false", -1, 0};
        stepIndex = 0;
        showExplanation(true);
        showStep();
        return;                  // nothing else happens
    }

    steps << Step{1, "Is the list empty? No, so continue", -1, 0};

    if (oldSize == 1) {
        steps << Step{2, "Is there only one node? Yes", -1, 0}
              << Step{3, "Free the only node", -1, 4}
              << Step{4, "head now points to nullptr", -1, 4}
              << Step{5, "The list is now empty", -1, 4}
              << Step{6, "Done, return true", -1, 4};
    } else {
        steps << Step{2, "Is there only one node? No", -1, 0}
              << Step{8, "prev starts as nullptr", -1, 0, -2}
              << Step{9, "current starts at head", 0, 0, -2};

        for (int i = 0; i < oldSize - 1; i++) {
            int before = (i == 0) ? -2 : i - 1;
            steps << Step{10, "Is there a next node? Yes", i, 0, before}
                  << Step{11, "prev moves to current", i, 0, i}
                  << Step{12, "current moves forward", i + 1, 0, i};
        }

        int last = oldSize - 1;
        steps << Step{10, "Is there a next node? No, stop", last, 0, last - 1}
              << Step{14, "Unlink the last node", -1, 6, last - 1}
              << Step{15, "Free its memory", -1, 4, last - 1}
              << Step{16, "The list is one shorter", -1, 4}
              << Step{17, "Done, return true", -1, 4};
    }

    stepIndex = 0;
    showExplanation(true);
    showStep();
}

void MainWindow::on_actionDeleteBack_triggered()
{
    if (ui->stackedWidgetPages->currentIndex() != 1) return;
    startDeleteBack();
}

