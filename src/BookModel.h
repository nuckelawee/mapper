#pragma once

#include "domain/Book.h"
#include "mapper/BookMapper.h"
#include "mapper/AuthorMapper.h"
#include "mapper/GenreMapper.h"

#include <QAbstractListModel>
#include <QQmlEngine>

class BookModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int currentIndex READ currentIndex WRITE setCurrentIndex NOTIFY currentIndexChanged)
    Q_PROPERTY(QString currentTitle READ currentTitle NOTIFY currentBookChanged)
    Q_PROPERTY(int currentYear READ currentYear NOTIFY currentBookChanged)
    Q_PROPERTY(QString currentGenre READ currentGenre NOTIFY currentBookChanged)
    Q_PROPERTY(QString currentAuthors READ currentAuthors NOTIFY currentBookChanged)

public:
    enum Roles {
        TitleRole = Qt::UserRole + 1,
        AuthorsRole,
    };

    explicit BookModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    int currentIndex() const;
    void setCurrentIndex(int index);

    QString currentTitle() const;
    int currentYear() const;
    QString currentGenre() const;
    QString currentAuthors() const;

    Q_INVOKABLE QVariantList allGenres() const;
    Q_INVOKABLE QVariantList allAuthors() const;

    Q_INVOKABLE void addBook(const QString &title, int year, int genreId, const QVariantList &authorIds);
    Q_INVOKABLE void updateBook(int bookId, const QString &title, int year, int genreId, const QVariantList &authorIds);
    Q_INVOKABLE void removeBook(int bookId);

    Q_INVOKABLE int currentBookId() const;
    Q_INVOKABLE int currentGenreId() const;
    Q_INVOKABLE QVariantList currentAuthorIds() const;

    Q_INVOKABLE void filterBooks(const QString &search);

signals:
    void currentIndexChanged();
    void currentBookChanged();

private:
    void reload();

    std::vector<Book> m_books;
    std::vector<Book> m_allBooks;
    int m_currentIndex = -1;

    BookMapper m_bookMapper;
    AuthorMapper m_authorMapper;
    GenreMapper m_genreMapper;
};
