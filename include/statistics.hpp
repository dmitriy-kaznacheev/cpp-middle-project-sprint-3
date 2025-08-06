#pragma once

#include <algorithm>
#include <flat_map>
#include <iterator>
#include <random>
#include <string_view>

#include "book_database.hpp"
#include "heterogeneous_lookup.hpp"

#include <boost/container/flat_map.hpp>

#include <print>

namespace bookdb {

template <BookContainerLike T, typename Comparator = TransparentStringLess>
auto buildAuthorHistogramFlat(const BookDatabase<T> &cont, Comparator comp = {}) {
    boost::container::flat_map<std::string_view, size_t, Comparator> hist{comp};
    std::for_each(cont.cbegin(), cont.cend(), [&hist](const auto &book) { ++hist[book.author]; });
    return hist;
}

template <BookIterator It, BookSentinel<It> Sent, typename Comparator = TransparentStringLess>
auto calculateGenreRatings(const It first, const Sent last, Comparator comp = {}) {
    boost::container::flat_map<Genre, std::pair<size_t, double>> stats;
    std::for_each(first, last, [&](const auto &book) {
        auto &[count, rating_amount] = stats[book.genre];
        rating_amount += book.rating;
        ++count;
    });

    boost::container::flat_map<std::string_view, double, Comparator> hist{comp};
    std::for_each(stats.cbegin(), stats.cend(), [&hist](const auto &pair) {
        const auto &[genre, stat] = pair;
        const auto &[count, rating_amount] = stat;
        const auto ganre_str = GenreToString(genre);
        hist[ganre_str] = rating_amount / count;
    });

    return hist;
}

template <BookContainerLike T, typename BinaryOp = TransparentRatingSum>
double calculateAverageRating(const BookDatabase<T> &cont, BinaryOp op = {}) {
    auto rating_amount = std::reduce(cont.cbegin(), cont.cend(), 0.0, op);
    return cont.empty() ? 0.0 : rating_amount / cont.size();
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
        auto inv_cmp = [cmp](auto &&lhs, auto &&rhs) {
            return !cmp(std::forward<decltype(lhs)>(lhs), std::forward<decltype(rhs)>(rhs));
        };
        std::partial_sort(cont.begin(), mid, cont.end(), inv_cmp);
    }

    auto mid = std::next(cont.begin(), count);
    std::vector<std::reference_wrapper<const Book>> res(cont.begin(), mid);
    return res;
}

}  // namespace bookdb

namespace std {

template <>
struct formatter<boost::container::flat_map<std::string_view, std::size_t, bookdb::TransparentStringLess>> {
    template <typename FormatContext>
    auto format(const boost::container::flat_map<std::string_view, std::size_t, bookdb::TransparentStringLess> &hist,
                FormatContext &fc) const {
        for (const auto &[key, val] : hist) {
            format_to(fc.out(), "{:30} |{}\n", key, std::string(val, '='));
        }
        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

template <>
struct formatter<boost::container::flat_map<std::string_view, double, bookdb::TransparentStringLess>> {
    template <typename FormatContext>
    auto format(const boost::container::flat_map<std::string_view, double, bookdb::TransparentStringLess> &hist,
                FormatContext &fc) const {
        for (const auto &[key, val] : hist) {
            format_to(fc.out(), "{}: {:.3}\n", key, val);
        }
        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

}  // namespace std