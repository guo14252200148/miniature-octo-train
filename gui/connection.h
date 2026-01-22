//
// Created by HW on 2026/1/21.
//

#ifndef PROJECT_CONNECTION_H
#define PROJECT_CONNECTION_H

#pragma once

#include <QtWidgets/QGraphicsLineItem>
#include <QtCore/QPointF>
#include <QtGui/QPen>
#include <QtCore/QLineF>

class Connection : public QGraphicsLineItem {
public:
    explicit Connection(QGraphicsItem* parent = nullptr);
    void setStart(const QPointF& pos);
    void setEnd(const QPointF& pos);
};
#endif //PROJECT_CONNECTION_H