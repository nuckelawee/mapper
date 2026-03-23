#pragma once

#include "domain/Author.h"

#include <vector>

class AuthorMapper {
public:
    std::vector<Author> findAll();
    Author findById(int id);
    void insert(Author &author);
    void update(const Author &author);
    void remove(int id);
};
