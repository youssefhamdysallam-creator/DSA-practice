#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "LinkedList.h"                  // new
class QGraphicsScene;
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_pushButtonCreate_clicked();

    void on_actionBack_triggered();

    void on_nextButton_clicked();

    void on_actionFront_triggered();

    void on_backButton_clicked();

    void on_actionFind_triggered();

    void on_actionDeleteFront_triggered();

    void on_actionDeleteBack_triggered();

private:
    Ui::MainWindow *ui;
    LinkedList list;                     // new: the list the window shows
    QGraphicsScene *scene;
    void draw();
    struct Step { int line; QString text; int current; int node;int prev = -1; };
    QVector<Step> steps;
    int stepIndex = 0;
    int newValue = 0;
    int oldSize = 0;
    void startInsertBack(int value);
    void showStep();
    void showExplanation(bool visible);
    bool insertingFront = false;
    void startInsertFront(int value);
    void startSearch(int value);
    bool deleting = false;
    int removedValue = 0;
    void startDeleteFront();
    bool deletingBack = false;
    void startDeleteBack();
};
#endif // MAINWINDOW_H