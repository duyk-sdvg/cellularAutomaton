#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMouseEvent>
#include <fstream>
#include <QDebug>
#include <QFile>
#include <QTextStream>

gameLife *gameLifeMain = new gameLife;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    scene =new QGraphicsScene();

    view = new QGraphicsView(scene);

    ui->graphicsView->setScene(scene);
    view->setMouseTracking(true);

    //scene->setSceneRect(-400, -400, 800, 800); // Размер сцены
    //график
    ui->widget->clearGraphs();
    ui->widget->clearPlottables();
    ui->widget->clearItems();
    ui->widget->xAxis->setLabel("Время");
    ui->widget->yAxis->setLabel("Кол-во объектов");

    for(int i = 0; i < gameLifeMain->num; i++){
        for(int j = 0; j < gameLifeMain->num; j++){
            scene->addItem(gameLifeMain->cells[i][j]);
        }
    }
    //cell *cell1 = new cell(20, -400, 400);

    systemTtime = 0;
    system_time = new QTimer(this);
    connect(system_time, SIGNAL(timeout()), this, SLOT(TimerSlot()));


}

MainWindow::~MainWindow()
{
    delete ui;
}



void MainWindow::TimerSlot(){
    systemTtime++;

    //график
    //ui->widget->clearGraphs();
    //ui->widget->clearPlottables();
    //ui->widget->clearItems();
    //x.clear();


    int count = 0;
    for(int i = 0; i < gameLifeMain->num; i++){
        for(int j = 0; j < gameLifeMain->num; j++){
            if(gameLifeMain->cells[i][j]->col == Qt::black){
                count++;
            }
        }
    }

    x.push_back(x.back() + 1);//x.back()++
    y.push_back(count);
    ui->widget->addGraph();
    ui->widget->graph(0)->addData(x,y);
    ui->widget->replot();

    ui->widget->setInteraction(QCP::iRangeZoom, true);
    ui->widget->setInteraction(QCP::iRangeDrag, true);
}


void MainWindow::on_start_Button_clicked()
{
    gameLifeMain->flag = !(gameLifeMain->flag);

    if(gameLifeMain->flag ){
        ui->start_Button->setText("Stop");
        gameLifeMain->m_timer->start(1000);
        system_time->start(1000);
    }
    else{
        ui->start_Button->setText("Start");
        gameLifeMain->m_timer->stop();
        system_time->stop();
    }
    ui->graphicsView->viewport()->update();

}


void MainWindow::on_load_pushButton_clicked()
{
    std::ifstream file;
    file.open("C:\\Users\\galeh\\OneDrive\\Desktop\\proga\\cellularAutomaton\\build\\5_15_17_mingw64_static-Debug\\test.txt");
    int row = 0;
    while( row < gameLifeMain->num){
        std::string line;
        std::getline(file, line);
        for (int col = 0; col < gameLifeMain->num && col < line.length(); col++) {
            QChar ch = line[col];
            if (ch == '1') {
                gameLifeMain->cells[row][col]->setColor(Qt::black);
            } else {
                gameLifeMain->cells[row][col]->setColor(Qt::white);
            }
        }
        row++;
    }

    file.close();
    ui->graphicsView->viewport()->update();
}


void MainWindow::on_save_pushButton_clicked()
{
    std::ofstream fout;
    fout.open("test.txt");
    for(int i = 0; i < gameLifeMain->num; i++){
        for(int j = 0; j < gameLifeMain->num; j++){
            if(gameLifeMain->cells[i][j]->col == Qt::black){
                fout << 1;
            }
            else{
                fout << 0;
            }
        }
        fout << '\n';
    }
    fout.close();
}

