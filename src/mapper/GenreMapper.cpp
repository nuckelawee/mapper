#include "mapper/GenreMapper.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

std::vector<Genre> GenreMapper::findAll()
{
    std::vector<Genre> result;
    QSqlQuery q("SELECT id, name FROM genres ORDER BY name");
    while (q.next()) {
        Genre g;
        g.id = q.value(0).toInt();
        g.name = q.value(1).toString().toStdString();
        result.push_back(g);
    }
    return result;
}

Genre GenreMapper::findById(int id)
{
    QSqlQuery q;
    q.prepare("SELECT id, name FROM genres WHERE id = ?");
    q.addBindValue(id);
    q.exec();
    Genre g;
    if (q.next()) {
        g.id = q.value(0).toInt();
        g.name = q.value(1).toString().toStdString();
    }
    return g;
}

void GenreMapper::insert(Genre &genre)
{
    QSqlQuery q;
    q.prepare("INSERT INTO genres (name) VALUES (?)");
    q.addBindValue(QString::fromStdString(genre.name));
    q.exec();
    genre.id = q.lastInsertId().toInt();
}

void GenreMapper::update(const Genre &genre)
{
    QSqlQuery q;
    q.prepare("UPDATE genres SET name = ? WHERE id = ?");
    q.addBindValue(QString::fromStdString(genre.name));
    q.addBindValue(genre.id);
    q.exec();
}

void GenreMapper::remove(int id)
{
    QSqlQuery q;
    q.prepare("DELETE FROM genres WHERE id = ?");
    q.addBindValue(id);
    q.exec();
}
