#include "shapedatabase.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <stdexcept>

ShapeDatabase::ShapeDatabase(const QString& filename) {
    db_ = QSqlDatabase::addDatabase("QSQLITE");
    db_.setDatabaseName(filename);
    if (!db_.open()) {
        throw std::runtime_error("не удалось открыть базу: " +
                                 db_.lastError().text().toStdString());
    }

    QSqlQuery query(db_);
    if (!query.exec("CREATE TABLE IF NOT EXISTS figures ("
                    "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
                    "  type TEXT NOT NULL,"
                    "  connections TEXT NOT NULL DEFAULT '',"
                    "  type_count INTEGER NOT NULL DEFAULT 0)")) {
        throw std::runtime_error(query.lastError().text().toStdString());
    }
}

int ShapeDatabase::addFigure(const QString& type) {
    QSqlQuery query(db_);
    query.prepare("INSERT INTO figures (type) VALUES (?)");
    query.addBindValue(type);
    if (!query.exec()) {
        throw std::runtime_error(query.lastError().text().toStdString());
    }
    updateTypeCount(type);
    return query.lastInsertId().toInt();
}

void ShapeDatabase::removeFigure(int id) {
    // узнаём тип заранее, чтобы потом пересчитать количество
    QSqlQuery query(db_);
    query.prepare("SELECT type FROM figures WHERE id = ?");
    query.addBindValue(id);
    if (!query.exec() || !query.next()) return;
    QString type = query.value(0).toString();

    // вычищаем id удаляемой фигуры из связей всех остальных
    QSqlQuery all(db_);
    all.exec("SELECT id, connections FROM figures");
    while (all.next()) {
        QList<int> connections = parseConnections(all.value(1).toString());
        if (!connections.removeAll(id)) continue;

        QSqlQuery update(db_);
        update.prepare("UPDATE figures SET connections = ? WHERE id = ?");
        update.addBindValue(connectionsToText(connections));
        update.addBindValue(all.value(0).toInt());
        update.exec();
    }

    query.prepare("DELETE FROM figures WHERE id = ?");
    query.addBindValue(id);
    if (!query.exec()) {
        throw std::runtime_error(query.lastError().text().toStdString());
    }
    updateTypeCount(type);
}

void ShapeDatabase::link(int firstId, int secondId) {
    // связь двусторонняя: записываем обеим фигурам
    for (auto pair : {qMakePair(firstId, secondId), qMakePair(secondId, firstId)}) {
        QSqlQuery query(db_);
        query.prepare("SELECT connections FROM figures WHERE id = ?");
        query.addBindValue(pair.first);
        if (!query.exec() || !query.next()) continue;

        QList<int> connections = parseConnections(query.value(0).toString());
        if (connections.contains(pair.second)) continue;  // уже связаны

        connections.append(pair.second);
        QSqlQuery update(db_);
        update.prepare("UPDATE figures SET connections = ? WHERE id = ?");
        update.addBindValue(connectionsToText(connections));
        update.addBindValue(pair.first);
        update.exec();
    }
}

QList<FigureRow> ShapeDatabase::loadAll() {
    QList<FigureRow> result;
    QSqlQuery query(db_);
    if (!query.exec("SELECT id, type, connections FROM figures ORDER BY id")) {
        throw std::runtime_error(query.lastError().text().toStdString());
    }
    while (query.next()) {
        result.append({query.value(0).toInt(), query.value(1).toString(),
                       parseConnections(query.value(2).toString())});
    }
    return result;
}

void ShapeDatabase::updateTypeCount(const QString& type) {
    QSqlQuery query(db_);
    query.prepare("UPDATE figures SET type_count ="
                  " (SELECT COUNT(*) FROM figures f WHERE f.type = ?)"
                  " WHERE type = ?");
    query.addBindValue(type);
    query.addBindValue(type);
    if (!query.exec()) {
        throw std::runtime_error(query.lastError().text().toStdString());
    }
}

QList<int> ShapeDatabase::parseConnections(const QString& text) {
    QList<int> result;
    const QStringList parts = text.split(',', Qt::SkipEmptyParts);
    for (const QString& part : parts) result.append(part.toInt());
    return result;
}

QString ShapeDatabase::connectionsToText(const QList<int>& ids) {
    QStringList parts;
    for (int id : ids) parts.append(QString::number(id));
    return parts.join(',');
}
