//
// Created by HW on 2026/1/21.
//

#ifndef PROJECT_MAINWINDOW_H
#define PROJECT_MAINWINDOW_H
#pragma once
#pragma once

// 使用完整的Qt包含路径
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QGraphicsScene>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QApplication>
#include <QtWidgets/QToolBar>
#include <QtWidgets/qaction.h>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QInputDialog>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QMessageBox>
#include <QtCore/QRandomGenerator>
#include <QtGui/QPainter>
#include <QtCore/QList>

#include "gateitem.h"
#include "connection.h"
#include "../include/CompilerEngine.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void addGate();
    void exportTri();

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

private:
    Ui::MainWindow* ui;
    QGraphicsScene* scene;
    QList<GateItem*> gates;
    QList<Connection*> links;
    CompilerEngine compiler;

    GateItem* startGate = nullptr;
    Connection* tempConn = nullptr;

    void showGateInfo(GateItem* gate);
};
#endif //PROJECT_MAINWINDOW_H