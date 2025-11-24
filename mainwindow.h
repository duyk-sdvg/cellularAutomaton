#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QVector>
#include <QTimer>

#include "cell.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    QTimer *system_time;
    int systemTtime;

private slots:
    void on_start_Button_clicked();

    void on_load_pushButton_clicked();

    void on_save_pushButton_clicked();
    void TimerSlot();

private:

    Ui::MainWindow *ui;
    bool m_drawing; // Флаг для отслеживания рисования
    QVector<double> x = {0}, y = {0};// для хранения точек
    cell* getCellAtPosition(const QPointF &scenePos);
    QGraphicsScene *scene;
    QGraphicsView *view;
};
#endif // MAINWINDOW_H
