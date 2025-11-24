#ifndef CELL_H
#define CELL_H

#include <QGraphicsItem>
#include <QPainter>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QObject>
#include <QTimer>
const int numCell = 40;//кол- во клеток 40


class cell : public QGraphicsRectItem
{
public:
    QColor col;
    double cell_x, cell_y, cell_size;
    cell(qreal size, qreal x, qreal y);

    void setColor(QColor color) {
        col = color;
        setBrush(QBrush(col));
        if (col == Qt::black) {
            setPen(QPen(Qt::white));
        } else {
            setPen(QPen(Qt::black));
        }
        update(); // Важно: принудительное обновление
    }


protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            changeColor();
        }
        QGraphicsRectItem::mousePressEvent(event);
    }

    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override {
        // Если зажата ЛКМ и курсор перемещается над элементом
        if (event->buttons() & Qt::LeftButton) {
            changeColor(); // Меняем цвет при движении с зажатой кнопкой
        }
        QGraphicsRectItem::mouseMoveEvent(event);
    }



private:
    void changeColor();

};


class gameLife : public QObject
{
    Q_OBJECT
public:
    cell *** cells;
    QTimer* m_timer;
    bool flag = false;
    int num;
    gameLife();
    ~gameLife();

private slots:
    void updateCells(); // Слот для обновления всех клеток
};




#endif // CELL_H
