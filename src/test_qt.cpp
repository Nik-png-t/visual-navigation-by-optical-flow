#include <QtCore/QCoreApplication>
#include "/home/nikita/QCustomPlot/qcustomplot.h"
#include "window.h"

#include <QApplication>
#include <QGraphicsView>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QGraphicsScene scene;

    Window *window = new Window;
    scene.addItem(window);
    QGraphicsView view(&scene);
    view.resize(600, 600);
    view.show();

    return app.exec();}
    // view.show();
    // QVector<double> x(100), y(100);
    // for(int i = 0; i < 100; i++)
    // {
    // x[i] = 100*i;
    // y[i] = x[i];
    // }
    // window->customplot->addGraph();
    // customplot->graph(0)->setData(x,y);
    // customplot->xAxis->setRange(0, 10000);
    // customplot->yAxis->setRange(0, 10000);
    // customplot->replot();