#pragma once

#include <QList>
#include <QSqlDatabase>
#include <QString>

// Одна строка таблицы figures — нужна для восстановления сцены при старте
struct FigureRow {
    int id;
    QString type;
    QList<int> connections;
};

// Вся работа с SQLite собрана в одном классе.
// Таблица figures:
//   id          INTEGER PRIMARY KEY AUTOINCREMENT
//   type        TEXT      — тип фигуры
//   connections TEXT      — id связанных фигур через запятую
//   type_count  INTEGER   — общее количество фигур этого типа
class ShapeDatabase {
public:
    // открывает базу, при отсутствии таблицы — создаёт
    explicit ShapeDatabase(const QString& filename);

    QSqlDatabase database() const { return db_; }

    int addFigure(const QString& type);     // возвращает id новой фигуры
    void removeFigure(int id);              // удаляет фигуру и её связи
    void link(int firstId, int secondId);   // связывает две фигуры

    QList<FigureRow> loadAll();

private:
    QSqlDatabase db_;

    // обновляет type_count у всех фигур данного типа
    void updateTypeCount(const QString& type);
    static QList<int> parseConnections(const QString& text);
    static QString connectionsToText(const QList<int>& ids);
};
