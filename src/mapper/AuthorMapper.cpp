#include "mapper/AuthorMapper.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

std::vector<Author> AuthorMapper::findAll()
{
    std::vector<Author> result;
    QSqlQuery q("SELECT id, name FROM authors ORDER BY name");
    while (q.next()) {
        Author a;
        a.id = q.value(0).toInt();
        a.name = q.value(1).toString().toStdString();
        result.push_back(a);
    }
    return result;
}

Author AuthorMapper::findById(int id)
{
    QSqlQuery q;
    q.prepare("SELECT id, name FROM authors WHERE id = ?");
    q.addBindValue(id);
    q.exec();
    Author a;
    if (q.next()) {
        a.id = q.value(0).toInt();
        a.name = q.value(1).toString().toStdString();
    }
    return a;
}

void AuthorMapper::insert(Author &author)
{
    QSqlQuery q;
    q.prepare("INSERT INTO authors (name) VALUES (?)");
    q.addBindValue(QString::fromStdString(author.name));
    q.exec();
    author.id = q.lastInsertId().toInt();
}

void AuthorMapper::update(const Author &author)
{
    QSqlQuery q;
    q.prepare("UPDATE authors SET name = ? WHERE id = ?");
    q.addBindValue(QString::fromStdString(author.name));
    q.addBindValue(author.id);
    q.exec();
}

void AuthorMapper::remove(int id)
{
    QSqlQuery q;
    q.prepare("DELETE FROM book_authors WHERE author_id = ?");
    q.addBindValue(id);
    q.exec();

    q.prepare("DELETE FROM authors WHERE id = ?");
    q.addBindValue(id);
    q.exec();
}
