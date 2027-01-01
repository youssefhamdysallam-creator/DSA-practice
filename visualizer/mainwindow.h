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

private:
    Ui::MainWindow *ui;
    LinkedList list;                     // new: the list the window shows
    QGraphicsScene *scene;
    void draw();
};
#endif // MAINWINDOW_H