#pragma once

#include <QStyledItemDelegate>

// Делегат столбца «Количество»: вместо числа рисует иконки —
// одну, если фигур этого типа от 1 до 3; две, если от 4 до 10;
// три, если больше 10. Вид иконки соответствует типу фигуры
// (берётся из соседнего столбца той же строки).
class IconDelegate : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    void paint(QPainter* painter, const QStyleOptionViewItem& option,
               const QModelIndex& index) const override;
};
