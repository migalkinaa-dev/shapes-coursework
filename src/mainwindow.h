#pragma once

#include "graphicsitems.h"
#include "shapedatabase.h"

#include <QGraphicsScene>
#include <QHash>
#include <QMainWindow>
#include <QSqlTableModel>

class QComboBox;
class QGraphicsView;
class QLineEdit;
class QSpinBox;
class QTableView;

// Главное окно: сцена с фигурами, таблица содержимого базы,
// фильтры и кнопки добавления/связи/удаления.
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(ShapeDatabase& db);

private slots:
    void addRectangle();
    void addEllipse();
    void addPolygon();
    void applyFilter();
    void linkSelected();
    void deleteSelected();

private:
    ShapeDatabase& db_;
    QGraphicsScene* scene_;
    QGraphicsView* view_;
    QTableView* tableView_;
    QSqlTableModel* model_;

    QComboBox* typeFilter_;
    QLineEdit* idFilter_;
    QSpinBox* countFilter_;

    // id фигуры → элемент на сцене
    QHash<int, QGraphicsItem*> items_;

    void setupUi();
    void setupModel();
    void restoreScene();  // воссоздаём сцену по данным из базы

    void addShape(const QString& type);
    // рисует линию связи и регистрирует её в обеих фигурах
    void addConnectionLine(QGraphicsItem* first, QGraphicsItem* second);
    // создаёт элемент сцены нужного типа
    QGraphicsItem* createSceneItem(const QString& type, int id, int index);
    // достаёт id выбранных в таблице фигур
    QList<int> selectedIds() const;
};
