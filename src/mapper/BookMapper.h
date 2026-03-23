#pragma once

#include "domain/Book.h"

#include <vector>

class BookMapper {
public:
    std::vector<Book> findAll();
    Book findById(int id);
    void insert(Book &book);
    void update(const Book &book);
    void remove(int id);

private:
    std::vector<Author> loadAuthorsForBook(int bookId);
    void saveBookAuthors(int bookId, const std::vector<Author> &authors);
};
