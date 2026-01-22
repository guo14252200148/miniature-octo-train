//
// Created by HW on 2026/1/21.
//

#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QtWidgets/QToolBar>
#include <QtWidgets/qaction.h>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QInputDialog>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QMessageBox>
#include <QtGui/QMouseEvent>
#include <QtCore/QPointF>

#include <fstream>  // 添加fstream头文件

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    // 创建图形场景
    scene = new QGraphicsScene(this);
    ui->graphicsView->setScene(scene);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);
    ui->graphicsView->viewport()->installEventFilter(this);

    // 创建工具栏
    QToolBar* toolbar = addToolBar("Tools");
    QAction* addAction = toolbar->addAction("Add Gate");
    QAction* exportAction = toolbar->addAction("Export TriChain");

    connect(addAction, &QAction::triggered, this, &MainWindow::addGate);
    connect(exportAction, &QAction::triggered, this, &MainWindow::exportTri);

    statusBar()->showMessage("Ready");
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::addGate() {
    QStringList gateTypes = {"AND", "OR", "NOR", "NAND", "NOT", "XOR", "XNOR"};
    bool ok;
    QString selected = QInputDialog::getItem(this, "Select Gate", "Gate Type:",
                                            gateTypes, 0, false, &ok);
    if(!ok) return;

    LogicGate gate = LogicGate::AND;
    if(selected == "OR") gate = LogicGate::OR;
    else if(selected == "NOR") gate = LogicGate::NOR;
    else if(selected == "NAND") gate = LogicGate::NAND;
    else if(selected == "NOT") gate = LogicGate::NOT;
    else if(selected == "XOR") gate = LogicGate::XOR;
    else if(selected == "XNOR") gate = LogicGate::XNOR;

    auto* gateItem = new GateItem(gate);
    int x = QRandomGenerator::global()->bounded(600);
    int y = QRandomGenerator::global()->bounded(400);
    gateItem->setPos(x, y);
    scene->addItem(gateItem);
    gates.append(gateItem);

    showGateInfo(gateItem);
}

bool MainWindow::eventFilter(QObject* obj, QEvent* event) {
    if(obj == ui->graphicsView->viewport()) {
        if(event->type() == QEvent::MouseButtonPress) {
            auto* mouseEvent = static_cast<QMouseEvent*>(event);
            QPointF scenePos = ui->graphicsView->mapToScene(mouseEvent->pos());
            auto* item = scene->itemAt(scenePos, QTransform());
            auto* gate = dynamic_cast<GateItem*>(item);

            if(gate) {
                showGateInfo(gate);
                if(!startGate) {
                    startGate = gate;
                    gate->setSelected(true);
                    tempConn = new Connection();
                    tempConn->setStart(gate->pos());
                    tempConn->setEnd(gate->pos());
                    scene->addItem(tempConn);
                    return true;
                } else if(gate != startGate) {
                    gate->setSelected(true);
                    tempConn->setEnd(gate->pos());
                    links.append(tempConn);
                    tempConn = nullptr;
                    startGate->setSelected(false);
                    startGate = nullptr;
                    return true;
                }
            } else if(tempConn) {
                scene->removeItem(tempConn);
                delete tempConn;
                tempConn = nullptr;
                if(startGate) startGate->setSelected(false);
                startGate = nullptr;
            }
        } else if(event->type() == QEvent::MouseMove && tempConn) {
            auto* mouseEvent = static_cast<QMouseEvent*>(event);
            QPointF pos = ui->graphicsView->mapToScene(mouseEvent->pos());
            tempConn->setEnd(pos);
            return true;
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

// 更新所有调用 gate->gateType() 的地方为 gate->getLogicGate()

void MainWindow::showGateInfo(GateItem* gate) {
    int inputs = gate->requiredInputs();
    QString gateName;

    // 使用 getLogicGate() 而不是 gateType()
    switch(gate->getLogicGate()) {
        case LogicGate::AND: gateName = "AND"; break;
        case LogicGate::OR: gateName = "OR"; break;
        case LogicGate::NOR: gateName = "NOR"; break;
        case LogicGate::NAND: gateName = "NAND"; break;
        case LogicGate::NOT: gateName = "NOT"; break;
        case LogicGate::XOR: gateName = "XOR"; break;
        case LogicGate::XNOR: gateName = "XNOR"; break;
        default: gateName = "UNKNOWN";
    }

    QString info = QString("Selected Gate: %1 | Required Inputs: %2")
                   .arg(gateName).arg(inputs);
    statusBar()->showMessage(info);
}

void MainWindow::exportTri() {
    TriChain tri;
    tri.addCodons("AAA", "TGC", "CLK");

    for(auto* gate : gates) {
        // 使用 getLogicGate() 而不是 gateType()
        switch(gate->getLogicGate()) {
            case LogicGate::AND: tri.addCodons("CCC", "ATA", "TAC"); break;
            case LogicGate::OR: tri.addCodons("CCC", "TGT", "TAC"); break;
            case LogicGate::NOR: tri.addCodons("CCC", "AAT", "TAC"); break;
            case LogicGate::NAND: tri.addCodons("CCC", "TTA", "TAC"); break;
            case LogicGate::NOT: tri.addCodons("CCC", "AAC", "TAC"); break;
            case LogicGate::XOR: tri.addCodons("CCC", "TTG", "TAC"); break;
            case LogicGate::XNOR: tri.addCodons("CCC", "AAG", "TAC"); break;
            default: break;
        }
    }

    tri.addCodons("TTT", "TGC", "PUB");

    QString path = QFileDialog::getSaveFileName(this, "Save TriChain", "", "*.tri");
    if(path.isEmpty()) return;

    std::ofstream file(path.toStdString());
    file << tri.toString();
    file.close();

    compiler.compile(tri);
    compiler.exportVerilog("tri_auto.v");
    QMessageBox::information(this, "Success", "TriChain exported and compiled!");
}