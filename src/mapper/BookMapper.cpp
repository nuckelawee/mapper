#include "mapper/BookMapper.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

std::vector<Book> BookMapper::findAll()
{
    std::vector<Book> result;

    QSqlQuery q(
        "SELECT b.id, b.title, b.year, g.id, g.name "
        "FROM books b "
        "LEFT JOIN genres g ON b.genre_id = g.id "
        "ORDER BY b.title"
    );

    while (q.next()) {
        Book book;
        book.id = q.value(0).toInt();
        book.title = q.value(1).toString().toStdString();
        book.year = q.value(2).toInt();
        book.genre.id = q.value(3).toInt();
        book.genre.name = q.value(4).toString().toStdString();
        book.authors = loadAuthorsForBook(book.id);
        result.push_back(book);
    }

    return result;
}

Book BookMapper::findById(int id)
{
    QSqlQuery q;
    q.prepare(
        "SELECT b.id, b.title, b.year, g.id, g.name "
        "FROM books b "
        "LEFT JOIN genres g ON b.genre_id = g.id "
        "WHERE b.id = ?"
    );
    q.addBindValue(id);
    q.exec();

    Book book;
    if (q.next()) {
        book.id = q.value(0).toInt();
        book.title = q.value(1).toString().toStdString();
        book.year = q.value(2).toInt();
        book.genre.id = q.value(3).toInt();
        book.genre.name = q.value(4).toString().toStdString();
        book.authors = loadAuthorsForBook(book.id);
    }
    return book;
}

void BookMapper::insert(Book &book)
{
    QSqlQuery q;
    q.prepare("INSERT INTO books (title, year, genre_id) VALUES (?, ?, ?)");
    q.addBindValue(QString::fromStdString(book.title));
    q.addBindValue(book.year);
    q.addBindValue(book.genre.id);
    q.exec();
    book.id = q.lastInsertId().toInt();

    saveBookAuthors(book.id, book.authors);
}

void BookMapper::update(const Book &book)
{
    QSqlQuery q;
    q.prepare("UPDATE books SET title = ?, year = ?, genre_id = ? WHERE id = ?");
    q.addBindValue(QString::fromStdString(book.title));
    q.addBindValue(book.year);
    q.addBindValue(book.genre.id);
    q.addBindValue(book.id);
    q.exec();

    saveBookAuthors(book.id, book.authors);
}

void BookMapper::remove(int id)
{
    QSqlQuery q;
    q.prepare("DELETE FROM book_authors WHERE book_id = ?");
    q.addBindValue(id);
    q.exec();

    q.prepare("DELETE FROM books WHERE id = ?");
    q.addBindValue(id);
    q.exec();
}

std::vector<Author> BookMapper::loadAuthorsForBook(int bookId)
{
    std::vector<Author> authors;
    QSqlQuery q;
    q.prepare(
        "SELECT a.id, a.name FROM authors a "
        "JOIN book_authors ba ON a.id = ba.author_id "
        "WHERE ba.book_id = ? ORDER BY a.name"
    );
    q.addBindValue(bookId);
    q.exec();

    while (q.next()) {
        Author a;
        a.id = q.value(0).toInt();
        a.name = q.value(1).toString().toStdString();
        authors.push_back(a);
    }
    return authors;
}

void BookMapper::saveBookAuthors(int bookId, const std::vector<Author> &authors)
{
    QSqlQuery q;
    q.prepare("DELETE FROM book_authors WHERE book_id = ?");
    q.addBindValue(bookId);
    q.exec();

    for (const auto &author : authors) {
        q.prepare("INSERT INTO book_authors (book_id, author_id) VALUES (?, ?)");
        q.addBindValue(bookId);
        q.addBindValue(author.id);
        q.exec();
    }
}
