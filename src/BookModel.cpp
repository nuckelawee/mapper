#include "BookModel.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

BookModel::BookModel(QObject *parent)
    : QAbstractListModel(parent)
{
    reload();
}

int BookModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return static_cast<int>(m_books.size());
}

QVariant BookModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= static_cast<int>(m_books.size()))
        return {};

    const auto &book = m_books[index.row()];
    switch (role) {
    case TitleRole:
        return QString::fromStdString(book.title);
    case AuthorsRole: {
        QStringList names;
        for (const auto &a : book.authors)
            names << QString::fromStdString(a.name);
        return names.join(", ");
    }
    }
    return {};
}

QHash<int, QByteArray> BookModel::roleNames() const
{
    return {
        {TitleRole, "title"},
        {AuthorsRole, "authors"},
    };
}

int BookModel::currentIndex() const { return m_currentIndex; }

void BookModel::setCurrentIndex(int index)
{
    if (m_currentIndex == index) return;
    m_currentIndex = index;
    emit currentIndexChanged();
    emit currentBookChanged();
}

QString BookModel::currentTitle() const
{
    if (m_currentIndex < 0 || m_currentIndex >= static_cast<int>(m_books.size())) return {};
    return QString::fromStdString(m_books[m_currentIndex].title);
}

int BookModel::currentYear() const
{
    if (m_currentIndex < 0 || m_currentIndex >= static_cast<int>(m_books.size())) return 0;
    return m_books[m_currentIndex].year;
}

QString BookModel::currentGenre() const
{
    if (m_currentIndex < 0 || m_currentIndex >= static_cast<int>(m_books.size())) return {};
    return QString::fromStdString(m_books[m_currentIndex].genre.name);
}

QString BookModel::currentAuthors() const
{
    if (m_currentIndex < 0 || m_currentIndex >= static_cast<int>(m_books.size())) return {};
    QStringList names;
    for (const auto &a : m_books[m_currentIndex].authors)
        names << QString::fromStdString(a.name);
    return names.join(", ");
}

// --- SQL-запросы прямо в модели ---

QVariantList BookModel::allGenres() const
{
    QVariantList list;
    QSqlQuery q("SELECT id, name FROM genres ORDER BY name");
    while (q.next()) {
        QVariantMap m;
        m["id"] = q.value(0).toInt();
        m["name"] = q.value(1).toString();
        list.append(m);
    }
    return list;
}

QVariantList BookModel::allAuthors() const
{
    QVariantList list;
    QSqlQuery q("SELECT id, name FROM authors ORDER BY name");
    while (q.next()) {
        QVariantMap m;
        m["id"] = q.value(0).toInt();
        m["name"] = q.value(1).toString();
        list.append(m);
    }
    return list;
}

void BookModel::addBook(const QString &title, int year, int genreId, const QVariantList &authorIds)
{
    QSqlQuery q;
    q.prepare("INSERT INTO books (title, year, genre_id) VALUES (?, ?, ?)");
    q.addBindValue(title);
    q.addBindValue(year);
    q.addBindValue(genreId);
    q.exec();
    int bookId = q.lastInsertId().toInt();

    for (const auto &v : authorIds) {
        q.prepare("INSERT INTO book_authors (book_id, author_id) VALUES (?, ?)");
        q.addBindValue(bookId);
        q.addBindValue(v.toInt());
        q.exec();
    }

    beginResetModel();
    reload();
    endResetModel();

    setCurrentIndex(static_cast<int>(m_books.size()) - 1);
}

void BookModel::updateBook(int bookId, const QString &title, int year, int genreId, const QVariantList &authorIds)
{
    QSqlQuery q;
    q.prepare("UPDATE books SET title = ?, year = ?, genre_id = ? WHERE id = ?");
    q.addBindValue(title);
    q.addBindValue(year);
    q.addBindValue(genreId);
    q.addBindValue(bookId);
    q.exec();

    q.prepare("DELETE FROM book_authors WHERE book_id = ?");
    q.addBindValue(bookId);
    q.exec();

    for (const auto &v : authorIds) {
        q.prepare("INSERT INTO book_authors (book_id, author_id) VALUES (?, ?)");
        q.addBindValue(bookId);
        q.addBindValue(v.toInt());
        q.exec();
    }

    beginResetModel();
    reload();
    endResetModel();

    emit currentBookChanged();
}

void BookModel::removeBook(int bookId)
{
    QSqlQuery q;
    q.prepare("DELETE FROM book_authors WHERE book_id = ?");
    q.addBindValue(bookId);
    q.exec();

    q.prepare("DELETE FROM books WHERE id = ?");
    q.addBindValue(bookId);
    q.exec();

    beginResetModel();
    reload();
    endResetModel();

    if (m_currentIndex >= static_cast<int>(m_books.size()))
        setCurrentIndex(static_cast<int>(m_books.size()) - 1);
    else
        emit currentBookChanged();
}

int BookModel::currentBookId() const
{
    if (m_currentIndex < 0 || m_currentIndex >= static_cast<int>(m_books.size())) return -1;
    return m_books[m_currentIndex].id;
}

int BookModel::currentGenreId() const
{
    if (m_currentIndex < 0 || m_currentIndex >= static_cast<int>(m_books.size())) return -1;
    return m_books[m_currentIndex].genre.id;
}

QVariantList BookModel::currentAuthorIds() const
{
    QVariantList ids;
    if (m_currentIndex < 0 || m_currentIndex >= static_cast<int>(m_books.size())) return ids;
    for (const auto &a : m_books[m_currentIndex].authors)
        ids.append(a.id);
    return ids;
}

void BookModel::filterBooks(const QString &search)
{
    beginResetModel();
    if (search.isEmpty()) {
        m_books = m_allBooks;
    } else {
        m_books.clear();
        QString lower = search.toLower();
        for (const auto &b : m_allBooks) {
            if (QString::fromStdString(b.title).toLower().contains(lower)) {
                m_books.push_back(b);
            }
        }
    }
    endResetModel();

    if (!m_books.empty())
        setCurrentIndex(0);
    else
        setCurrentIndex(-1);
}

void BookModel::reload()
{
    m_allBooks.clear();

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

        // Загрузка авторов — ещё один SQL-запрос прямо здесь
        QSqlQuery aq;
        aq.prepare(
            "SELECT a.id, a.name FROM authors a "
            "JOIN book_authors ba ON a.id = ba.author_id "
            "WHERE ba.book_id = ? ORDER BY a.name"
        );
        aq.addBindValue(book.id);
        aq.exec();
        while (aq.next()) {
            Author a;
            a.id = aq.value(0).toInt();
            a.name = aq.value(1).toString().toStdString();
            book.authors.push_back(a);
        }

        m_allBooks.push_back(book);
    }

    m_books = m_allBooks;
}
