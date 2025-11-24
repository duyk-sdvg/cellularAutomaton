#include "cell.h"
#include "mainwindow.h"


cell::cell(qreal size, qreal x, qreal y) : QGraphicsRectItem() {
    // Устанавливаем размеры и позицию квадрата
    setRect(x, y, size, size);
    cell_x = x;
    cell_y = y;
    cell_size = size;
    col = Qt::white;
    // Настраиваем внешний вид (опционально)
    setBrush(QBrush(col));    // Заливка цветом
    setPen(QPen(Qt::black));       // Граница черным цветом

    setAcceptHoverEvents(true);
}

void cell::changeColor(){
    if (col == Qt::white) {
        col = Qt::black;
        setBrush(QBrush(col));
        setPen(QPen(Qt::white));
    } else if (col == Qt::black) {
        col = Qt::white;
        setBrush(QBrush(col));
        setPen(QPen(Qt::black));
    }
}


gameLife::gameLife() {
    num = numCell;
    cells = new cell**[num];
    for(int i = 0; i < num; i++){
        cells[i] = new cell*[num];
        for(int j = 0; j < num; j++){
            cells[i][j] = new cell(20, -400 + i*20, -400 + j*20);//20, -400 + i*20, -400 + j*20
        }
    }

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &gameLife::updateCells);
    //m_timer->start(1000); // Обновление каждую секунду //ВОЗМОЖНО ПЕРЕНСИТИ В КНОКУ ЗАПУСК А ОТСЮДА УБРАТЬ!!!!!!!!!!!!!!

}

gameLife::~gameLife(){
    for (int i = 0; i < num; ++i)
        delete[] cells[i];
    delete[] cells;
}

void gameLife::updateCells()
{
    QColor** newColors = new QColor*[num];
    for(int i = 0; i < num; i++){
        newColors[i] = new QColor[num];
        for(int j = 0; j < num; j++){
            newColors[i][j] = cells[i][j]->col; // По умолчанию оставляем старый цвет
        }
    }
    for(int i = 0; i < num; i++){
        for(int j = 0; j < num; j++){
            int live_count = 0;
            if(i != 0 && j != 0 && i != num-1 && j != num-1){
                //int live_count = 0;

                // Считаем живых соседей
                if(cells[i][j-1]->col == Qt::black) live_count++;
                if(cells[i][j+1]->col == Qt::black) live_count++;
                if(cells[i+1][j]->col == Qt::black) live_count++;
                if(cells[i+1][j-1]->col == Qt::black) live_count++;
                if(cells[i+1][j+1]->col == Qt::black) live_count++;
                if(cells[i-1][j]->col == Qt::black) live_count++;
                if(cells[i-1][j+1]->col == Qt::black) live_count++;
                if(cells[i-1][j-1]->col == Qt::black) live_count++;
            }
            else if(i == 0 && (j != 0 && j != num -1)){
                //int live_count = 0;
                if(cells[i][j-1]->col == Qt::black) live_count++;
                if(cells[i][j+1]->col == Qt::black) live_count++;
                if(cells[i+1][j]->col == Qt::black) live_count++;
                if(cells[i+1][j-1]->col == Qt::black) live_count++;
                if(cells[i+1][j+1]->col == Qt::black) live_count++;
            }
            else if(i == num-1 && (j != 0 && j != num -1)){
                //int live_count = 0;
                if(cells[i][j-1]->col == Qt::black) live_count++;
                if(cells[i][j+1]->col == Qt::black) live_count++;
                if(cells[i-1][j]->col == Qt::black) live_count++;
                if(cells[i-1][j+1]->col == Qt::black) live_count++;
                if(cells[i-1][j-1]->col == Qt::black) live_count++;
            }
            else if(j == 0 && (i != 0 && i != num -1)){
                //int live_count = 0;
                if(cells[i][j+1]->col == Qt::black) live_count++;
                if(cells[i+1][j]->col == Qt::black) live_count++;
                if(cells[i+1][j+1]->col == Qt::black) live_count++;
                if(cells[i-1][j]->col == Qt::black) live_count++;
                if(cells[i-1][j+1]->col == Qt::black) live_count++;
            }
            else if(j == num-1 && (i != 0 && i != num -1)){
                //int live_count = 0;
                if(cells[i][j-1]->col == Qt::black) live_count++;
                if(cells[i+1][j]->col == Qt::black) live_count++;
                if(cells[i+1][j-1]->col == Qt::black) live_count++;
                if(cells[i-1][j]->col == Qt::black) live_count++;
                if(cells[i-1][j-1]->col == Qt::black) live_count++;
            }
            else if(j == 0 && i == 0){
                //int live_count = 0;
                if(cells[i][j+1]->col == Qt::black) live_count++;
                if(cells[i+1][j]->col == Qt::black) live_count++;
                if(cells[i+1][j+1]->col == Qt::black) live_count++;
            }
            else if(j == num-1 && i == 0){
                //int live_count = 0;
                if(cells[i][j-1]->col == Qt::black) live_count++;
                if(cells[i+1][j]->col == Qt::black) live_count++;
                if(cells[i+1][j-1]->col == Qt::black) live_count++;
            }
            else if(j == 0 && i == num-1){
                //int live_count = 0;
                if(cells[i][j+1]->col == Qt::black) live_count++;
                if(cells[i-1][j]->col == Qt::black) live_count++;
                if(cells[i-1][j+1]->col == Qt::black) live_count++;
            }
            else if(j == num-1 && i == num-1){
                //int live_count = 0;
                if(cells[i][j-1]->col == Qt::black) live_count++;
                if(cells[i-1][j]->col == Qt::black) live_count++;
                if(cells[i-1][j-1]->col == Qt::black) live_count++;
            }

            // Применяем правила игры "Жизнь"
            if(cells[i][j]->col == Qt::black) {
                // Клетка жива
                if(live_count < 2 || live_count > 3) {
                    newColors[i][j] = Qt::white; // Умирает от одиночества или перенаселения
                }
            } else {
                // Клетка мертва
                if(live_count == 3) {
                    newColors[i][j] = Qt::black; // Рождается
                }
            }
        }
    }
    for(int i = 0; i < num; i++){
        for(int j = 0; j < num; j++){
            cells[i][j]->setColor(newColors[i][j]);
        }
    }

    // Очищаем временный массив
    for(int i = 0; i < num; i++){
        delete[] newColors[i];
    }
    delete[] newColors;

}
