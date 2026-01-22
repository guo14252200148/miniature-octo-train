//
// Created by HW on 2026/1/21.
//

#include "connection.h"

Connection::Connection(QGraphicsItem* parent)
    : QGraphicsLineItem(parent) {
    // 设置线条样式
    setPen(QPen(Qt::darkGray, 2));
}

void Connection::setStart(const QPointF& pos) {
    QLineF currentLine = line();  // 获取当前线条
    currentLine.setP1(pos);       // 设置起点
    setLine(currentLine);         // 更新线条
}

void Connection::setEnd(const QPointF& pos) {
    QLineF currentLine = line();  // 获取当前线条
    currentLine.setP2(pos);       // 设置终点
    setLine(currentLine);         // 更新线条
}