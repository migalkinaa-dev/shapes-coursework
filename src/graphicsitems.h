#pragma once

#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsPolygonItem>
#include <QGraphicsRectItem>
#include <QList>

// Линия связи между двумя фигурами.
// Хранит оба элемента сцены и умеет пересчитывать свои концы,
// поэтому связь не «отрывается», когда фигуру двигают мышью.
class ConnectionLine : public QGraphicsLineItem {
public:
    ConnectionLine(QGraphicsItem* first, QGraphicsItem* second);

    void updateEnds();

    QGraphicsItem* firstItem() const { return first_; }
    QGraphicsItem* secondItem() const { return second_; }

private:
    QGraphicsItem* first_;
    QGraphicsItem* second_;
};

// Общий интерфейс доступа к связям фигуры — чтобы окну не нужно было
// знать, какого именно типа элемент сцены (прямоугольник/эллипс/...)
class LinkHolder {
public:
    virtual ~LinkHolder() = default;
    virtual void addLink(ConnectionLine* line) = 0;
    virtual void removeLink(ConnectionLine* line) = 0;
    virtual const QList<ConnectionLine*>& links() const = 0;
};

// Фигура на сцене: стандартный элемент Qt + id из базы + список
// подключённых линий. Шаблон, чтобы не писать один код для каждого
// из трёх типов фигур.
template <typename Base>
class ShapeItem : public Base, public LinkHolder {
public:
    ShapeItem() {
        this->setFlags(QGraphicsItem::ItemIsMovable |
                       QGraphicsItem::ItemIsSelectable);
    }

    int id() const { return id_; }
    void setId(int id) { id_ = id; }

    void addLink(ConnectionLine* line) override { links_.append(line); }
    void removeLink(ConnectionLine* line) override { links_.removeAll(line); }
    const QList<ConnectionLine*>& links() const override { return links_; }

protected:
    // фигуру передвинули — обновляем все линии связей
    QVariant itemChange(QGraphicsItem::GraphicsItemChange change,
                        const QVariant& value) override {
        if (change == QGraphicsItem::ItemPositionHasChanged) {
            for (ConnectionLine* line : links_) line->updateEnds();
        }
        return Base::itemChange(change, value);
    }

private:
    int id_ = 0;
    QList<ConnectionLine*> links_;
};

using RectShapeItem = ShapeItem<QGraphicsRectItem>;
using EllipseShapeItem = ShapeItem<QGraphicsEllipseItem>;
using PolygonShapeItem = ShapeItem<QGraphicsPolygonItem>;
