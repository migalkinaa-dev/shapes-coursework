#include "mainwindow.h"
#include "icondelegate.h"
#include "shapetypes.h"

#include <QComboBox>
#include <QGraphicsView>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableView>
#include <QVBoxLayout>

MainWindow::MainWindow(ShapeDatabase& db) : db_(db) {
    setupUi();
    setupModel();
    restoreScene();
}

void MainWindow::setupUi() {
    auto* central = new QWidget(this);
    auto* mainLayout = new QHBoxLayout(central);

    // левая панель — добавление примитивов
    auto* leftPanel = new QVBoxLayout;
    auto* rectButton = new QPushButton("Прямоугольник");
    auto* ellipseButton = new QPushButton("Эллипс");
    auto* polygonButton = new QPushButton("Многоугольник");
    leftPanel->addWidget(rectButton);
    leftPanel->addWidget(ellipseButton);
    leftPanel->addWidget(polygonButton);
    leftPanel->addStretch();

    // правая часть — сцена, фильтры, таблица
    scene_ = new QGraphicsScene(this);
    view_ = new QGraphicsView(scene_);
    view_->setRenderHint(QPainter::Antialiasing);

    auto* filterLayout = new QHBoxLayout;
    typeFilter_ = new QComboBox;
    typeFilter_->addItem("Все типы");
    typeFilter_->addItems(allShapeTypes());
    idFilter_ = new QLineEdit;
    idFilter_->setPlaceholderText("Номер фигуры...");
    countFilter_ = new QSpinBox;
    countFilter_->setRange(0, 1000);
    countFilter_->setPrefix("Кол-во >= ");
    filterLayout->addWidget(new QLabel("Фильтры:"));
    filterLayout->addWidget(typeFilter_);
    filterLayout->addWidget(idFilter_);
    filterLayout->addWidget(countFilter_);

    tableView_ = new QTableView;
    tableView_->horizontalHeader()->setStretchLastSection(true);
    tableView_->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableView_->setSelectionMode(QAbstractItemView::ExtendedSelection);
    tableView_->setEditTriggers(QAbstractItemView::NoEditTriggers);

    auto* linkButton = new QPushButton("Связать выбранные");
    auto* deleteButton = new QPushButton("Удалить выбранное");
    auto* buttonsLayout = new QHBoxLayout;
    buttonsLayout->addWidget(linkButton);
    buttonsLayout->addWidget(deleteButton);
    buttonsLayout->addStretch();

    auto* rightPanel = new QVBoxLayout;
    rightPanel->addWidget(view_, 3);
    rightPanel->addLayout(filterLayout);
    rightPanel->addWidget(tableView_, 2);
    rightPanel->addLayout(buttonsLayout);

    mainLayout->addLayout(leftPanel, 1);
    mainLayout->addLayout(rightPanel, 4);
    setCentralWidget(central);

    setWindowTitle("Фигуры и связи");
    resize(1000, 700);

    connect(rectButton, &QPushButton::clicked, this, &MainWindow::addRectangle);
    connect(ellipseButton, &QPushButton::clicked, this, &MainWindow::addEllipse);
    connect(polygonButton, &QPushButton::clicked, this, &MainWindow::addPolygon);
    connect(typeFilter_, &QComboBox::currentTextChanged,
            this, &MainWindow::applyFilter);
    connect(idFilter_, &QLineEdit::textChanged, this, &MainWindow::applyFilter);
    connect(countFilter_, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &MainWindow::applyFilter);
    connect(linkButton, &QPushButton::clicked, this, &MainWindow::linkSelected);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteSelected);
}

void MainWindow::setupModel() {
    model_ = new QSqlTableModel(this, db_.database());
    model_->setTable("figures");
    model_->select();

    model_->setHeaderData(0, Qt::Horizontal, "Номер");
    model_->setHeaderData(1, Qt::Horizontal, "Тип");
    model_->setHeaderData(2, Qt::Horizontal, "Связи");
    model_->setHeaderData(3, Qt::Horizontal, "Количество");

    tableView_->setModel(model_);
    tableView_->setItemDelegateForColumn(3, new IconDelegate(this));
    tableView_->setColumnWidth(0, 60);
    tableView_->setColumnWidth(2, 120);
}

void MainWindow::restoreScene() {
    // при старте воссоздаём сцену по содержимому базы
    const QList<FigureRow> rows = db_.loadAll();
    for (int i = 0; i < rows.size(); ++i) {
        QGraphicsItem* item = createSceneItem(rows[i].type, rows[i].id, i);
        scene_->addItem(item);
        items_.insert(rows[i].id, item);
    }
    // связи восстанавливаем вторым проходом, когда все фигуры на месте
    for (const FigureRow& row : rows) {
        for (int otherId : row.connections) {
            if (otherId <= row.id || !items_.contains(otherId)) continue;
            addConnectionLine(items_[row.id], items_[otherId]);
        }
    }
}

QGraphicsItem* MainWindow::createSceneItem(const QString& type, int id, int index) {
    // смещаем каждую следующую фигуру, чтобы не лежали друг на друге
    const int offset = (index % 8) * 30;

    ShapeType shapeType = shapeTypeFromString(type);
    if (shapeType == ShapeType::Rectangle) {
        auto* item = new RectShapeItem;
        item->setRect(0, 0, 120, 70);
        item->setBrush(QColor(100, 180, 240));
        item->setPos(60 + offset, 60 + offset);
        item->setId(id);
        return item;
    }
    if (shapeType == ShapeType::Ellipse) {
        auto* item = new EllipseShapeItem;
        item->setRect(0, 0, 90, 90);
        item->setBrush(QColor(240, 210, 90));
        item->setPos(220 + offset, 90 + offset);
        item->setId(id);
        return item;
    }
    auto* item = new PolygonShapeItem;
    QPolygonF triangle;
    triangle << QPointF(0, -45) << QPointF(50, 35) << QPointF(-50, 35);
    item->setPolygon(triangle);
    item->setBrush(QColor(200, 120, 220));
    item->setPos(400 + offset, 130 + offset);
    item->setId(id);
    return item;
}

void MainWindow::addShape(const QString& type) {
    try {
        int id = db_.addFigure(type);
        QGraphicsItem* item = createSceneItem(type, id, scene_->items().size());
        scene_->addItem(item);
        items_.insert(id, item);
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка базы", e.what());
        return;
    }
    model_->select();
}

void MainWindow::addRectangle() { addShape("Прямоугольник"); }
void MainWindow::addEllipse() { addShape("Эллипс"); }
void MainWindow::addPolygon() { addShape("Многоугольник"); }

void MainWindow::applyFilter() {
    // фильтруем только представление — данные в базе не трогаем
    QStringList conditions;

    QString type = typeFilter_->currentText();
    if (type != "Все типы") conditions << QString("type = '%1'").arg(type);

    QString idText = idFilter_->text().trimmed();
    if (!idText.isEmpty()) conditions << QString("id = %1").arg(idText.toInt());

    int minCount = countFilter_->value();
    if (minCount > 0) conditions << QString("type_count >= %1").arg(minCount);

    model_->setFilter(conditions.join(" AND "));
    model_->select();
}

QList<int> MainWindow::selectedIds() const {
    QList<int> ids;
    const QModelIndexList rows = tableView_->selectionModel()->selectedRows();
    for (const QModelIndex& row : rows) {
        ids.append(model_->data(model_->index(row.row(), 0)).toInt());
    }
    return ids;
}

void MainWindow::linkSelected() {
    QList<int> ids = selectedIds();
    if (ids.size() != 2) {
        QMessageBox::information(this, "Связь",
                                 "Выделите в таблице ровно две фигуры.");
        return;
    }

    QGraphicsItem* first = items_.value(ids[0]);
    QGraphicsItem* second = items_.value(ids[1]);
    if (!first || !second) return;

    db_.link(ids[0], ids[1]);
    addConnectionLine(first, second);
    model_->select();
}

void MainWindow::addConnectionLine(QGraphicsItem* first, QGraphicsItem* second) {
    auto* line = new ConnectionLine(first, second);
    scene_->addItem(line);
    // регистрируем линию в обеих фигурах, чтобы она следовала за ними
    dynamic_cast<LinkHolder*>(first)->addLink(line);
    dynamic_cast<LinkHolder*>(second)->addLink(line);
}

void MainWindow::deleteSelected() {
    QList<int> ids = selectedIds();
    if (ids.isEmpty()) {
        QMessageBox::information(this, "Удаление",
                                 "Сначала выберите фигуру в таблице.");
        return;
    }

    try {
        for (int id : ids) {
            QGraphicsItem* item = items_.take(id);
            if (item) {
                // сначала убираем линии связей, потом саму фигуру
                auto* holder = dynamic_cast<LinkHolder*>(item);
                if (holder) {
                    const auto links = holder->links();
                    for (ConnectionLine* line : links) {
                        // отцепляем линию от второй фигуры, чтобы
                        // она не ссылалась на удалённую
                        QGraphicsItem* other = line->firstItem() == item
                            ? line->secondItem() : line->firstItem();
                        if (auto* otherHolder = dynamic_cast<LinkHolder*>(other))
                            otherHolder->removeLink(line);
                        scene_->removeItem(line);
                        delete line;
                    }
                }
                scene_->removeItem(item);
                delete item;
            }
            db_.removeFigure(id);
        }
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка базы", e.what());
    }
    model_->select();
}
