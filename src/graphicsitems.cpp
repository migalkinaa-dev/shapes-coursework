#include "graphicsitems.h"

#include <QPen>

ConnectionLine::ConnectionLine(QGraphicsItem* first, QGraphicsItem* second)
    : first_(first), second_(second) {
    setPen(QPen(Qt::darkRed, 2));
    setZValue(-1);  // линии под фигурами, чтобы не мешали выделять
    updateEnds();
}

void ConnectionLine::updateEnds() {
    // концы линии — центры фигур в координатах сцены
    setLine(QLineF(first_->sceneBoundingRect().center(),
                   second_->sceneBoundingRect().center()));
}
