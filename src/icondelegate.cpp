#include "icondelegate.h"
#include "shapetypes.h"

#include <QPainter>

void IconDelegate::paint(QPainter* painter,
                         const QStyleOptionViewItem& option,
                         const QModelIndex& index) const {
    QStyledItemDelegate::paint(painter, option, index);

    int count = index.data().toInt();
    if (count <= 0) return;

    int iconsCount = count <= 3 ? 1 : count <= 10 ? 2 : 3;
    ShapeType type =
        shapeTypeFromString(index.siblingAtColumn(1).data().toString());

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(Qt::black);
    painter->setBrush(QColor(90, 140, 220));

    const int iconSize = 14;
    const int spacing = 4;
    int x = option.rect.left() + 6;
    int y = option.rect.top() + (option.rect.height() - iconSize) / 2;

    for (int i = 0; i < iconsCount; ++i) {
        QRect rect(x, y, iconSize, iconSize);
        switch (type) {
            case ShapeType::Rectangle:
                painter->drawRect(rect);
                break;
            case ShapeType::Ellipse:
                painter->drawEllipse(rect);
                break;
            case ShapeType::Polygon: {
                QPolygonF triangle;
                triangle << QPointF(rect.center().x(), rect.top())
                         << QPointF(rect.right(), rect.bottom())
                         << QPointF(rect.left(), rect.bottom());
                painter->drawPolygon(triangle);
                break;
            }
        }
        x += iconSize + spacing;
    }
    painter->restore();
}
