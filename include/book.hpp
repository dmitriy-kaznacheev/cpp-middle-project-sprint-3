#pragma once

#include <array>
#include <format>
#include <stdexcept>
#include <string_view>

namespace bookdb {

using namespace std::string_view_literals;

enum class Genre { Fiction, NonFiction, SciFi, Biography, Mystery, Unknown };

constexpr std::array GenreDescriptions = {"Fiction"sv,   "NonFiction"sv, "SciFi"sv,
                                          "Biography"sv, "Mystery"sv,    "Unknown"sv};

constexpr Genre GenreFromString(std::string_view s) {
    const auto it = std::find(GenreDescriptions.cbegin(), GenreDescriptions.cend(), s);
    if (it == GenreDescriptions.end()) {
        throw std::logic_error{"Unsupported description of bookdb::Genre"};
    }
    const auto index = std::distance(GenreDescriptions.begin(), it);
    return static_cast<Genre>(index);
}

constexpr std::string_view GenreToString(Genre g) {
    const auto index = static_cast<size_t>(g);
    if (index >= GenreDescriptions.size()) {
        throw std::logic_error{"Unsupported bookdb::Genre"};
    }
    return GenreDescriptions[index];
}

struct Book {
    // string_view для экономии памяти, чтобы ссылаться на оригинальную строку, хранящуюся в другом контейнере
    std::string_view author;
    std::string title;

    int year;
    Genre genre;
    double rating;
    int read_count;

    // clang-format off

    // Конструктор, принимающий Genre в виде enum
    constexpr Book(std::string_view title, std::string_view author, int year, 
                   Genre genre, double rating, int read_count)
        : author{author}, title{title}, year{year}, genre{genre}
        , rating{rating}, read_count{read_count} 
    {}
    
    // Конструктор, принимающий Genre в виде строки
    constexpr Book(std::string_view title, std::string_view author, int year, 
                   std::string_view genre, double rating, int read_count)
        : author{author}, title{title}, year{year}, genre{GenreFromString(genre)}
        , rating{rating}, read_count{read_count} 
    {}

    // clang-format on

    auto operator<=>(const Book &other) const = default;
};
}  // namespace bookdb

namespace std {

template <>
struct formatter<bookdb::Genre, char> {
    template <typename FormatContext>
    auto format(const bookdb::Genre g, FormatContext &fc) const {
        return format_to(fc.out(), "{}", GenreToString(g));
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

template <>
struct formatter<bookdb::Book, char> {
    template <typename FormatContext>
    auto format(const bookdb::Book b, FormatContext &fc) const {
        return format_to(fc.out(), "Book<author : {}, title : {}, year : {}, genre : {}, rating : {}, read_count : {}>",
                         b.author, b.title, b.year, b.genre, b.rating, b.read_count);
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

}  // namespace std
