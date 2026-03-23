#include "Database.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QStandardPaths>
#include <QDir>
#include <QDebug>

bool Database::initialize()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");

    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(path);
    db.setDatabaseName(path + "/books.db");

    if (!db.open()) {
        qWarning() << "Cannot open database:" << db.lastError().text();
        return false;
    }

    if (!createTables(db))
        return false;

    QSqlQuery q(db);
    q.exec("SELECT COUNT(*) FROM authors");
    if (q.next() && q.value(0).toInt() == 0) {
        if (!seedData(db))
            return false;
    }

    return true;
}

bool Database::createTables(QSqlDatabase &db)
{
    QSqlQuery q(db);

    const QStringList statements = {
        "CREATE TABLE IF NOT EXISTS authors ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  name TEXT NOT NULL"
        ")",
        "CREATE TABLE IF NOT EXISTS genres ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  name TEXT NOT NULL"
        ")",
        "CREATE TABLE IF NOT EXISTS books ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  title TEXT NOT NULL,"
        "  year INTEGER,"
        "  genre_id INTEGER REFERENCES genres(id)"
        ")",
        "CREATE TABLE IF NOT EXISTS book_authors ("
        "  book_id INTEGER REFERENCES books(id) ON DELETE CASCADE,"
        "  author_id INTEGER REFERENCES authors(id) ON DELETE CASCADE,"
        "  PRIMARY KEY (book_id, author_id)"
        ")",
    };

    for (const auto &sql : statements) {
        if (!q.exec(sql)) {
            qWarning() << "SQL error:" << q.lastError().text();
            return false;
        }
    }

    q.exec("PRAGMA foreign_keys = ON");
    return true;
}

bool Database::seedData(QSqlDatabase &db)
{
    QSqlQuery q(db);

    // Genres
    q.exec("INSERT INTO genres (name) VALUES ('Фантастика')");
    q.exec("INSERT INTO genres (name) VALUES ('Детектив')");
    q.exec("INSERT INTO genres (name) VALUES ('Роман')");
    q.exec("INSERT INTO genres (name) VALUES ('Научная литература')");

    // Authors
    q.exec("INSERT INTO authors (name) VALUES ('Айзек Азимов')");
    q.exec("INSERT INTO authors (name) VALUES ('Артур Кларк')");
    q.exec("INSERT INTO authors (name) VALUES ('Агата Кристи')");
    q.exec("INSERT INTO authors (name) VALUES ('Лев Толстой')");
    q.exec("INSERT INTO authors (name) VALUES ('Стивен Хокинг')");

    // Books
    q.exec("INSERT INTO books (title, year, genre_id) VALUES ('Основание', 1951, 1)");
    q.exec("INSERT INTO books (title, year, genre_id) VALUES ('2001: Космическая одиссея', 1968, 1)");
    q.exec("INSERT INTO books (title, year, genre_id) VALUES ('Убийство в Восточном экспрессе', 1934, 2)");
    q.exec("INSERT INTO books (title, year, genre_id) VALUES ('Война и мир', 1869, 3)");
    q.exec("INSERT INTO books (title, year, genre_id) VALUES ('Краткая история времени', 1988, 4)");
    // Book with two authors
    q.exec("INSERT INTO books (title, year, genre_id) VALUES ('Конец детства (совм.)', 1953, 1)");

    // Book-Author relations
    q.exec("INSERT INTO book_authors (book_id, author_id) VALUES (1, 1)");
    q.exec("INSERT INTO book_authors (book_id, author_id) VALUES (2, 2)");
    q.exec("INSERT INTO book_authors (book_id, author_id) VALUES (3, 3)");
    q.exec("INSERT INTO book_authors (book_id, author_id) VALUES (4, 4)");
    q.exec("INSERT INTO book_authors (book_id, author_id) VALUES (5, 5)");
    // Two authors for book 6
    q.exec("INSERT INTO book_authors (book_id, author_id) VALUES (6, 1)");
    q.exec("INSERT INTO book_authors (book_id, author_id) VALUES (6, 2)");

    return true;
}
