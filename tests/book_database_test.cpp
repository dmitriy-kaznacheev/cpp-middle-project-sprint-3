#include <gtest/gtest.h>

#include "book_database.hpp"
#include "samples_book.hpp"

using namespace bookdb;

TEST(BookDataBaseTest, initializer_list) {
    const auto db = BookDatabase{
        test::sample_book,
        test::sample_book,
        test::sample_book,
    };

    EXPECT_EQ(db.size(), 3);
}

TEST(BookDataBaseTest, is_empty) {
    const auto db = BookDatabase{};
    const auto &books = db.get_books();
    const auto &authors = db.get_authors();

    EXPECT_TRUE(db.empty());
    EXPECT_TRUE(books.empty());
    EXPECT_TRUE(authors.empty());
}

TEST(BookDataBaseTest, clear_container) {
    auto db = BookDatabase{
        test::sample_book,
        test::sample_book,
        test::sample_book,
    };

    EXPECT_FALSE(db.empty());

    db.clear();
    EXPECT_TRUE(db.empty());
}

TEST(BookDataBaseTest, push_back) {
    auto db = BookDatabase{};
    const auto book = test::sample_book;
    db.push_back(book);

    EXPECT_EQ(db.size(), 1);
    EXPECT_EQ(db.back().title, book.title);
    EXPECT_EQ(db.back().author, book.author);
    EXPECT_EQ(db.back().year, book.year);
    EXPECT_EQ(db.back().genre, book.genre);
    EXPECT_EQ(db.back().rating, book.rating);
    EXPECT_EQ(db.back().read_count, book.read_count);
}

TEST(BookDataBaseTest, emplace_back) {
    auto db = BookDatabase{};
    const auto book = test::sample_book;
    db.emplace_back(book.title, book.author, book.year, book.genre, book.rating, book.read_count);

    EXPECT_EQ(db.size(), 1);
    EXPECT_EQ(db.back().title, book.title);
    EXPECT_EQ(db.back().author, book.author);
    EXPECT_EQ(db.back().year, book.year);
    EXPECT_EQ(db.back().genre, book.genre);
    EXPECT_EQ(db.back().rating, book.rating);
    EXPECT_EQ(db.back().read_count, book.read_count);
}

TEST(BookDataBaseTest, duplication_of_authors) {
    const auto db = BookDatabase{
        test::sample_book,
        test::sample_book,
        test::sample_book,
    };
    const auto &books = db.get_books();
    const auto &authors = db.get_authors();

    EXPECT_EQ(db.size(), 3);
    EXPECT_EQ(books.size(), 3);
    EXPECT_EQ(authors.size(), 1);
}

TEST(BookDataBaseTest, access_to_elements) {
    const auto db = BookDatabase{
        test::sample_book,
        test::sample_book,
        test::sample_book,
    };

    EXPECT_EQ(db[0].title, test::sample_book.title);
    EXPECT_EQ(db.at(1).author, test::sample_book.author);
    EXPECT_THROW(db.at(100), std::out_of_range);
}
