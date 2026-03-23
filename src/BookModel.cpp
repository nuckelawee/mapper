#include "BookModel.h"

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

// --- Все данные получаем через Mapper-ы, никакого SQL ---

QVariantList BookModel::allGenres() const
{
    QVariantList list;
    auto genres = const_cast<GenreMapper&>(m_genreMapper).findAll();
    for (const auto &g : genres) {
        QVariantMap m;
        m["id"] = g.id;
        m["name"] = QString::fromStdString(g.name);
        list.append(m);
    }
    return list;
}

QVariantList BookModel::allAuthors() const
{
    QVariantList list;
    auto authors = const_cast<AuthorMapper&>(m_authorMapper).findAll();
    for (const auto &a : authors) {
        QVariantMap m;
        m["id"] = a.id;
        m["name"] = QString::fromStdString(a.name);
        list.append(m);
    }
    return list;
}

void BookModel::addBook(const QString &title, int year, int genreId, const QVariantList &authorIds)
{
    Book book;
    book.title = title.toStdString();
    book.year = year;
    book.genre = m_genreMapper.findById(genreId);
    for (const auto &v : authorIds)
        book.authors.push_back(m_authorMapper.findById(v.toInt()));

    m_bookMapper.insert(book);

    beginResetModel();
    reload();
    endResetModel();

    setCurrentIndex(static_cast<int>(m_books.size()) - 1);
}

void BookModel::updateBook(int bookId, const QString &title, int year, int genreId, const QVariantList &authorIds)
{
    Book book;
    book.id = bookId;
    book.title = title.toStdString();
    book.year = year;
    book.genre = m_genreMapper.findById(genreId);
    for (const auto &v : authorIds)
        book.authors.push_back(m_authorMapper.findById(v.toInt()));

    m_bookMapper.update(book);

    beginResetModel();
    reload();
    endResetModel();

    emit currentBookChanged();
}

void BookModel::removeBook(int bookId)
{
    m_bookMapper.remove(bookId);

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
    m_allBooks = m_bookMapper.findAll();
    m_books = m_allBooks;
}
