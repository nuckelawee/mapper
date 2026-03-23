#pragma once

#include "domain/Genre.h"

#include <vector>

class GenreMapper {
public:
    std::vector<Genre> findAll();
    Genre findById(int id);
    void insert(Genre &genre);
    void update(const Genre &genre);
    void remove(int id);
};
