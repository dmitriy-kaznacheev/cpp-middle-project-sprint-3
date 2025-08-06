#include <gtest/gtest.h>

#include "filters.hpp"
#include "samples_book.hpp"

using namespace bookdb;
using namespace std::string_view_literals;

TEST(FiltersTest, valid_year_between) {
    auto filter = YearBetween(1947, 1949);
    EXPECT_TRUE(filter(test::sample_book));
}

TEST(FiltersTest, invalid_year_between) {
    auto filter = YearBetween(1947, 1948);
    EXPECT_FALSE(filter(test::sample_book));
}

TEST(FiltersTest, valid_genre_is) {
    auto filter = GenreIs("SciFi"sv);
    EXPECT_TRUE(filter(test::sample_book));
}

TEST(FiltersTest, invalid_genre_is) {
    auto filter = GenreIs("Biography"sv);
    EXPECT_FALSE(filter(test::sample_book));
}

TEST(FiltersTest, valid_rating_above) {
    auto filter = RatingAbove(4.0);
    EXPECT_TRUE(filter(test::sample_book));
}

TEST(FiltersTest, invalid_rating_above) {
    auto filter = RatingAbove(4.1);
    EXPECT_FALSE(filter(test::sample_book));
}

TEST(FiltersTest, valid_all_of) {
    auto filter = all_of(YearBetween(1947, 1949), GenreIs("SciFi"sv), RatingAbove(4.0));
    EXPECT_TRUE(filter(test::sample_book));
}

TEST(FiltersTest, invalid_all_of) {
    auto filter = all_of(YearBetween(1947, 1949), GenreIs("SciFi"sv), RatingAbove(4.1));
    EXPECT_FALSE(filter(test::sample_book));
}

TEST(FiltersTest, valid_any_of) {
    auto filter = any_of(YearBetween(1947, 1949), GenreIs("SciFi"sv), RatingAbove(4.1));
    EXPECT_TRUE(filter(test::sample_book));
}

TEST(FiltersTest, invalid_any_of) {
    auto filter = any_of(YearBetween(1947, 1948), GenreIs("Biography"sv), RatingAbove(4.1));
    EXPECT_FALSE(filter(test::sample_book));
}
