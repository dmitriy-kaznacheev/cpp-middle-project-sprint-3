#pragma once

#include <algorithm>
#include <flat_map>
#include <iterator>
#include <random>
#include <string_view>

#include "book_database.hpp"
#include "heterogeneous_lookup.hpp"

#include <print>

namespace bookdb {

template <BookContainerLike T, typename Comparator = TransparentStringLess>
auto buildAuthorHistogramFlat(const BookDatabase<T> &cont, Comparator comp = {}) {
    std::flat_map<std::string_view, size_t, Comparator> hist{comp};
    std::for_each(cont.cbegin(), cont.cend(), [&hist](const auto &book) { ++hist[book.author]; });
    return hist;
}

template <BookContainerLike T, typename Comparator = TransparentStringLess>
auto calculateGenreRatings(const BookDatabase<T> &cont, Comparator comp = {}) {
    std::flat_map<Genre, std::pair<size_t, double>> stats;
    std::for_each(cont.cbegin(), cont.cend(), [&](const auto &book) {
        auto &[count, raiting_amount] = stats[book.genre];
        raiting_amount += book.raiting;
        ++count;
    });

    std::flat_map<std::string_view, double> hist{comp};
    std::for_each(stats.cbegin(), stats.cend(), [&hist](const auto &pair) {
        const auto &[genre, stat] = pair;
        const auto &[count, raiting_amount] = stat;
        const auto ganre_str = GenreToString(genre);
        hist[ganre_str] = raiting_amount / count;
    });

    return hist;
}

template <BookContainerLike T>
double calculateAverageRating(const BookDatabase<T> &cont) {
    auto raiting_amount = std::reduce(cont.cbegin(), cont.cend(), 0.0,
                                      [](auto result, const auto &book) { return result + book.raiting; });
    return raiting_amount / cont.size();
}

template <BookContainerLike T>
auto sampleRandomBooks(const BookDatabase<T> &cont, size_t count) {
    std::vector<std::reference_wrapper<const Book>> res;
    res.reserve(count);
    std::sample(cont.cbegin(), cont.cend(), std::back_inserter(res), count, std::mt19937{std::random_device{}()});
    return res;
}

template <BookContainerLike T, BookComparator C>
auto getTopNBy(BookDatabase<T> &cont, size_t count, C cmp) {
    count = std::min(count, cont.size());

    {
        auto mid = std::next(cont.begin(), count);
        std::partial_sort(cont.begin(), mid, cont.end(), cmp);
    }

    auto mid = std::next(cont.begin(), count);
    std::vector<std::reference_wrapper<const Book>> res(cont.begin(), mid);
    return res;
}

}  // namespace bookdb
