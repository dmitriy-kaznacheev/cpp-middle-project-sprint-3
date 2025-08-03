#include <gtest/gtest.h>

#include "comparators.hpp"
#include "statistics.hpp"

using namespace bookdb;
using namespace std::string_literals;
using namespace std::string_view_literals;

class StatisticsTest : public ::testing::Test {
protected:
    BookDatabase<> db = {
        {"1984"s, "George Orwell"sv, 1949, Genre::SciFi, 4., 190},
        {"Animal Farm"s, "George Orwell"sv, 1945, Genre::Fiction, 4.4, 143},
        {"The Great Gatsby"s, "F. Scott Fitzgerald"sv, 1925, Genre::Fiction, 4.5, 120},
    };
};

TEST_F(StatisticsTest, author_histogram) {
    auto histogram = buildAuthorHistogramFlat(db);
    EXPECT_EQ(histogram.size(), 2);
    EXPECT_EQ(histogram["George Orwell"sv], 2);
    EXPECT_EQ(histogram["F. Scott Fitzgerald"sv], 1);

    db.clear();
    histogram = buildAuthorHistogramFlat(db);
    EXPECT_TRUE(histogram.empty());
}

TEST_F(StatisticsTest, genre_ratings) {
    auto ratings = calculateGenreRatings(db.begin(), db.end());
    EXPECT_EQ(ratings.size(), 2);
    EXPECT_DOUBLE_EQ(ratings["SciFi"sv], 4.);
    EXPECT_DOUBLE_EQ(ratings["Fiction"sv], (4.4 + 4.5) / 2.0);

    db.clear();
    ratings = calculateGenreRatings(db.begin(), db.end());
    EXPECT_TRUE(ratings.empty());
}

TEST_F(StatisticsTest, average_rating) {
    double actual = calculateAverageRating(db);
    double expected = (4.0 + 4.4 + 4.5) / 3.0;
    EXPECT_DOUBLE_EQ(expected, actual);

    db.clear();
    actual = calculateAverageRating(db);
    expected = 0.0;
    EXPECT_DOUBLE_EQ(expected, actual);
}

TEST_F(StatisticsTest, sample_random_books) {
    {
        size_t count = 2;
        auto sample = sampleRandomBooks(db, count);
        EXPECT_EQ(sample.size(), count);
    }

    {
        size_t count = db.size() * 2;
        size_t expected = std::min(count, db.size());
        auto sample = sampleRandomBooks(db, count);
        EXPECT_EQ(sample.size(), expected);
    }

    {
        size_t count = 0;
        auto sample = sampleRandomBooks(db, count);
        EXPECT_TRUE(sample.empty());
    }
}

TEST_F(StatisticsTest, top_by_rating) {
    size_t count = 2;
    auto top = getTopNBy(db, count, comp::LessByRating{});
    EXPECT_EQ(top.size(), count);

    EXPECT_EQ(top[0].get().title, "The Great Gatsby"s);
    EXPECT_EQ(top[1].get().title, "Animal Farm"s);

    // входные данные тоже изменеилсь
    EXPECT_EQ(db[0].title, top[0].get().title);
    EXPECT_EQ(db[1].title, top[1].get().title);
}

TEST_F(StatisticsTest, top_by_popularity) {
    size_t count = 2;
    auto top = getTopNBy(db, count, comp::LessByPopularity{});
    EXPECT_EQ(top.size(), count);

    EXPECT_EQ(top[0].get().title, "1984"s);
    EXPECT_EQ(top[1].get().title, "Animal Farm"s);

    // входные данные тоже изменеилсь
    EXPECT_EQ(db[0].title, top[0].get().title);
    EXPECT_EQ(db[1].title, top[1].get().title);
}
