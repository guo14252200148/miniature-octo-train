#ifdef Q_OS_WIN
#  ifdef QT_NEEDS_QMAIN
#    undef QT_NEEDS_QMAIN
#  endif
#endif

#include <QApplication>
#include "mainwindow.h"

int main(int argc,char* argv[]){
    QApplication app(argc,argv);
    MainWindow w; w.resize(900,600); w.show();
    return app.exec();
}