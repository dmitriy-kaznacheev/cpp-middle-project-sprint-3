#pragma once

#include <string>
#include <string_view>

#include "book.hpp"

namespace bookdb {

struct TransparentStringLess {
    using is_transparent = void;

    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.title < rhs.title; }
    bool operator()(const Book &book, std::string_view book_title) const { return book.title < book_title; }
    bool operator()(std::string_view book_title, const Book &book) const { return book_title < book.title; }
    bool operator()(std::string_view lhs, std::string_view rhs) const { return lhs < rhs; }
};

struct TransparentStringEqual {
    using is_transparent = void;

    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.title == rhs.title; }
    bool operator()(const Book &book, std::string_view book_title) const { return book.title == book_title; }
    bool operator()(std::string_view book_title, const Book &book) const { return book_title == book.title; }
    bool operator()(std::string_view lhs, std::string_view rhs) const { return lhs < rhs; }
};

struct TransparentStringHash {
    using is_transparent = void;

    size_t operator()(const Book &book) const { return std::hash<std::string>{}(book.title); }
    size_t operator()(const std::string &book_title) const { return std::hash<std::string>{}(book_title); }
};

struct TransparentRatingSum {
    using is_transparent = void;

    double operator()(const Book &lhs, const Book &rhs) { return lhs.rating + rhs.rating; }
    double operator()(const Book &book, double rating) { return book.rating + rating; }
    double operator()(double rating, const Book &book) { return rating + book.rating; }
    double operator()(double lhs, double rhs) { return lhs + rhs; }
};

}  // namespace bookdb
