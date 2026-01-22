//
// Created by HW on 2026/1/21.
//

#include "gateitem.h"
#include <QtGui/QPainter>

GateItem::GateItem(LogicGate type, QGraphicsItem* parent)
    : QGraphicsEllipseItem(parent), logicGate(type) {
    setRect(-20, -20, 40, 40);
    setBrush(Qt::cyan);
    setFlag(ItemIsMovable);
    setFlag(ItemIsSelectable);
}

int GateItem::requiredInputs() const {
    switch(logicGate) {
        case LogicGate::NOT: return 1;
        case LogicGate::AND:
        case LogicGate::OR:
        case LogicGate::XOR:
        case LogicGate::NAND:
        case LogicGate::NOR:
        case LogicGate::XNOR: return 2;
        default: return 0;
    }
}

void GateItem::setSelected(bool selected) {
    QPen pen(selected ? Qt::red : Qt::black, selected ? 3 : 1);
    setPen(pen);
}

void GateItem::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    isMoving = true;
    lastPos = event->scenePos();
    QGraphicsEllipseItem::mousePressEvent(event);
}

void GateItem::mouseMoveEvent(QGraphicsSceneMouseEvent* event) {
    if(isMoving) {
        QPointF delta = event->scenePos() - lastPos;
        moveBy(delta.x(), delta.y());
        lastPos = event->scenePos();
    }
    QGraphicsEllipseItem::mouseMoveEvent(event);
}

void GateItem::mouseReleaseEvent(QGraphicsSceneMouseEvent* event) {
    isMoving = false;
    QGraphicsEllipseItem::mouseReleaseEvent(event);
}