//
// Created by HW on 2026/1/21.
//

#ifndef PROJECT_GATEITEM_H
#define PROJECT_GATEITEM_H
#pragma once

// 使用完整的Qt包含路径
#include <QtWidgets/QGraphicsEllipseItem>
#include <QtCore/QPointF>
#include <QtWidgets/QGraphicsSceneMouseEvent>  // 添加这行

#include "../include/CodonTable.h"

/**
 * @brief GateItem - 逻辑门图形节点
 */
class GateItem : public QGraphicsEllipseItem {
public:
    explicit GateItem(LogicGate type, QGraphicsItem* parent = nullptr);

    // 获取逻辑门类型
    LogicGate getLogicGate() const { return logicGate; }

    int requiredInputs() const;
    void setSelected(bool selected);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;

private:
    LogicGate logicGate;
    bool isMoving = false;
    QPointF lastPos;
};
#endif //PROJECT_GATEITEM_H