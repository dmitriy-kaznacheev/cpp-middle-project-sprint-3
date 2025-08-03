#include <gtest/gtest.h>

#include "comparators.hpp"
#include "samples_book.hpp"

using namespace bookdb;

TEST(ComparatorsTest, less_by_title) {
    auto db = test::db_before_sort;
    std::sort(db.begin(), db.end(), comp::LessByTitle{});

    for (size_t i = 0; i != db.size(); ++i) {
        size_t j = i;
        EXPECT_EQ(db.at(i), test::db_before_sort.at(j));
    }
}

TEST(ComparatorsTest, less_by_author) {
    auto db = test::db_before_sort;
    std::sort(db.begin(), db.end(), comp::LessByAuthor{});

    for (size_t i = 0; i != db.size(); ++i) {
        size_t j = (i + 1) % db.size();
        EXPECT_EQ(db.at(i), test::db_before_sort.at(j));
    }
}

TEST(ComparatorsTest, less_by_year) {
    auto db = test::db_before_sort;
    std::sort(db.begin(), db.end(), comp::LessByYear{});

    for (size_t i = 0; i != db.size(); ++i) {
        size_t j = (i + 2) % db.size();
        EXPECT_EQ(db.at(i), test::db_before_sort.at(j));
    }
}

TEST(ComparatorsTest, less_by_genre) {
    auto db = test::db_before_sort;
    std::sort(db.begin(), db.end(), comp::LessByGenre{});

    for (size_t i = 0; i != db.size(); ++i) {
        size_t j = (i + 3) % db.size();
        EXPECT_EQ(db.at(i), test::db_before_sort.at(j));
    }
}

TEST(ComparatorsTest, less_by_rating) {
    auto db = test::db_before_sort;
    std::sort(db.begin(), db.end(), comp::LessByRating{});

    for (size_t i = 0; i != db.size(); ++i) {
        size_t j = (i + 4) % db.size();
        EXPECT_EQ(db.at(i), test::db_before_sort.at(j));
    }
}

TEST(ComparatorsTest, less_by_popularity) {
    auto db = test::db_before_sort;
    std::sort(db.begin(), db.end(), comp::LessByPopularity{});

    for (size_t i = 0; i != db.size(); ++i) {
        size_t j = (i + 5) % db.size();
        EXPECT_EQ(db.at(i), test::db_before_sort.at(j));
    }
}
