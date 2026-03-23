#pragma once

#include "Author.h"
#include "Genre.h"

#include <string>
#include <vector>

struct Book {
    int id = 0;
    std::string title;
    int year = 0;
    Genre genre;
    std::vector<Author> authors;
};
