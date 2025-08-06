#pragma once

#include "book.hpp"
#include "book_database.hpp"

namespace bookdb::test {

using namespace std::string_literals;
using namespace std::string_view_literals;

static const auto sample_book = Book{"1984"s, "George Orwell"sv, 1949, Genre::SciFi, 4., 190};

// clang-format off
static const auto db_before_sort = BookDatabase{
    Book{"title1"s, "author6"sv, 1905, Genre::NonFiction, 3., 192}, 
    Book{"title2"s, "author1"sv, 1906, Genre::SciFi, 4., 193},
    Book{"title3"s, "author2"sv, 1901, Genre::Unknown, 5., 194}, 
    Book{"title4"s, "author3"sv, 1902, Genre::Biography, 6., 195},
    Book{"title5"s, "author4"sv, 1903, Genre::Fiction, 1., 196}, 
    Book{"title6"s, "author5"sv, 1904, Genre::Mystery, 2., 191},
};
// clang-format on

}  // namespace bookdb::test
