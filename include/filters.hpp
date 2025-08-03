#pragma once

#include <algorithm>
#include <functional>

#include "book.hpp"
#include "concepts.hpp"

namespace bookdb {

// clang-format off

inline auto YearBetween = [](int from, int to) {
    return [from, to](const Book &book) { return from <= book.year && book.year <= to; };
};

inline auto RatingAbove = [](double rating) { 
    return [rating](const Book &book) { return book.rating >= rating; }; 
};

inline auto GenreIs = [](std::string_view genre) {
    return [genre](const Book &book) { return book.genre == GenreFromString(genre); };
};

inline auto all_of = [](auto &&...pred) { 
    return [&](const Book &book) { return (pred(book) && ...); }; 
};

inline auto any_of = [](auto &&...pred) { 
    return [&](const Book &book) { return (pred(book) || ...); }; 
};

template <BookIterator It, BookSentinel<It> Sent, BookPredicate Pred>
inline auto filterBooks(const It first, const Sent last, const Pred pred) {
    std::vector<std::reference_wrapper<const Book>> res;
    std::copy_if(first, last, std::back_inserter(res), pred);
    return res;
}

// clang-format on

}  // namespace bookdb