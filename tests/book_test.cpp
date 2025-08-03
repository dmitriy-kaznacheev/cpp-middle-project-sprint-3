#include <gtest/gtest.h>

#include "book.hpp"
#include "samples_book.hpp"

using namespace bookdb;
using namespace std::string_view_literals;

TEST(BookTest, valid_genre_from_string) {
    const auto expected = Genre::SciFi;
    const auto actual = GenreFromString("SciFi"sv);

    EXPECT_EQ(expected, actual);
}

TEST(BookTest, invalid_genre_from_string) {
    // clang-format off
    EXPECT_THROW(
        try {
            GenreFromString("INVALID"sv);
        } catch (const std::logic_error &e) {
            EXPECT_STREQ("Unsupported description of bookdb::Genre", e.what());
            throw;
        },
        std::logic_error
    );
    // clang-format on
}

TEST(BookTest, valid_genre_to_string) {
    const auto expected = "SciFi"sv;
    const auto actual = GenreToString(Genre::SciFi);

    EXPECT_EQ(expected, actual);
}

TEST(BookTest, invalid_genre_to_string) {
    // clang-format off
    EXPECT_THROW(
        try {
            GenreToString(static_cast<Genre>(42));
        } catch (const std::logic_error &e) {
            EXPECT_STREQ("Unsupported bookdb::Genre", e.what());
            throw;
        },
        std::logic_error
    );
    // clang-format on
}

TEST(BookTest, create_using_string) {
    auto title = test::sample_book.title;
    auto author = test::sample_book.author;
    auto year = test::sample_book.year;
    auto genre = GenreToString(test::sample_book.genre);
    auto rating = test::sample_book.rating;
    auto read_count = test::sample_book.read_count;

    const auto book = Book{title, author, year, genre, rating, read_count};

    EXPECT_EQ(book.title, test::sample_book.title);
    EXPECT_EQ(book.author, test::sample_book.author);
    EXPECT_EQ(book.year, test::sample_book.year);
    EXPECT_EQ(book.genre, test::sample_book.genre);
    EXPECT_EQ(book.rating, test::sample_book.rating);
    EXPECT_EQ(book.read_count, test::sample_book.read_count);
}

TEST(BookTest, create_using_enum) {
    auto title = test::sample_book.title;
    auto author = test::sample_book.author;
    auto year = test::sample_book.year;
    auto genre = test::sample_book.genre;
    auto rating = test::sample_book.rating;
    auto read_count = test::sample_book.read_count;

    const auto book = Book{title, author, year, genre, rating, read_count};

    EXPECT_EQ(book.title, test::sample_book.title);
    EXPECT_EQ(book.author, test::sample_book.author);
    EXPECT_EQ(book.year, test::sample_book.year);
    EXPECT_EQ(book.genre, test::sample_book.genre);
    EXPECT_EQ(book.rating, test::sample_book.rating);
    EXPECT_EQ(book.read_count, test::sample_book.read_count);
}
