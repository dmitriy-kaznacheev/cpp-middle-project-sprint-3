#include "book_database.hpp"
#include "comparators.hpp"
#include <gtest/gtest.h>
#include <print>

using namespace bookdb;
using namespace std::string_literals;
using namespace std::string_view_literals;

class BookDatabaseTestInit : public ::testing::Test {
protected:
    BookDatabase<std::vector<Book>> db{
        {"Nineteen Eighty-Four"sv, "George Orwell"sv, 1949, Genre::SciFi, 3, 333},
        {"The Martian Chronicles"sv, "Ray Bradbury"sv, 1950, Genre::SciFi, 3, 333},
        {"Fahrenheit 451"sv, "Ray Bradbury"sv, 1953, Genre::SciFi, 3, 333},
        {"The Midwich Cuckoos"sv, "John Wyndham"sv, 1957, Genre::SciFi, 3, 333},
        {"Mission of Gravity"sv, "Hal Clement"sv, 1954, Genre::SciFi, 3, 333},
        {"The Stars My Destination"sv, "Alfred Bester"sv, 1956, Genre::SciFi, 3, 333},
        {"Frankenstein"sv, "Mary Shelley"sv, 1818, Genre::Fiction, 3, 333},
        {"The Adventures of Tom Sawyer"sv, "Mark Twain"sv, 1876, Genre::Fiction, 3, 333},
        {"The Time Machine"sv, "H.G. Wells"sv, 1895, Genre::Fiction, 3, 333},
        {"The Diary of a Young Girl"sv, "Anne Frank"sv, 1947, Genre::Biography, 3, 333},
        {"Alexander the Great: A Life"sv, "Robin Lane Fox"sv, 1973, Genre::Biography, 3, 333},
        {"Einstein: His Life and Universe"sv, "Walter Isaacson"sv, 2007, Genre::Biography, 3, 333},
        {"Steve Jobs"sv, "Walter Isaacson"sv, 2011, Genre::Biography, 3, 333},
    };
};

TEST(BookDatabaseTest, constructor_initializer_list) {
    BookDatabase<std::vector<Book>> db{
        {"The Martian Chronicles"sv, "Ray Bradbury"sv, 1950, Genre::SciFi, 3, 333},
        {"Fahrenheit 451"sv, "Ray Bradbury"sv, 1953, Genre::SciFi, 3, 333},
        {"Steve Jobs"sv, "Walter Isaacson"sv, 2011, Genre::Biography, 3, 333},
    };

    EXPECT_EQ(db.size(), 3);
    EXPECT_EQ(db.get_books().size(), 3);
    EXPECT_EQ(db.get_authors().size(), 2);
    EXPECT_EQ(db.at(0).title, "The Martian Chronicles"s);
    EXPECT_EQ(db.at(1).author, "Ray Bradbury"sv);
    EXPECT_TRUE(db.get_authors().contains("Walter Isaacson"s));
}

TEST(BookDatabaseTest, adding_elements) {
    BookDatabase db{};
    db.emplace_back("The Martian Chronicles"sv, "Ray Bradbury"sv, 1950, Genre::SciFi, 3, 333);
    db.emplace_back("Fahrenheit 451"sv, "Ray Bradbury"sv, 1953, Genre::SciFi, 3, 333);
    db.push_back(Book{"Steve Jobs"sv, "Walter Isaacson"sv, 2011, Genre::Biography, 3, 333});

    EXPECT_EQ(db.size(), 3);
    EXPECT_EQ(db.get_books().size(), 3);
    EXPECT_EQ(db.get_authors().size(), 2);
    EXPECT_EQ(db.at(0).title, "The Martian Chronicles"s);
    EXPECT_EQ(db.at(1).author, "Ray Bradbury"sv);
    EXPECT_TRUE(db.get_authors().contains("Walter Isaacson"s));
}

TEST_F(BookDatabaseTestInit, clearing_container) {
    db.clear();
    EXPECT_TRUE(db.empty());
    EXPECT_TRUE(db.get_books().empty());
    EXPECT_TRUE(db.get_authors().empty());
}

TEST_F(BookDatabaseTestInit, access_to_elements) {
    EXPECT_EQ(db[0].title, "Nineteen Eighty-Four"sv);
    EXPECT_EQ(db.at(1).author, "Ray Bradbury"sv);
    EXPECT_THROW(db.at(100), std::out_of_range);
}

TEST_F(BookDatabaseTestInit, sorting_by_author) {
    auto mid = std::next(db.begin(), 3);
    std::partial_sort(db.begin(), mid, db.end(), comp::LessByAuthor{});
    EXPECT_EQ(db[0].author, "Alfred Bester");
    EXPECT_EQ(db[1].author, "Anne Frank");
    EXPECT_EQ(db[2].author, "George Orwell");
}

TEST_F(BookDatabaseTestInit, sorting_by_title) {
    auto mid = std::next(db.begin(), 3);
    std::partial_sort(db.begin(), mid, db.end(), comp::LessByTitle{});
    EXPECT_EQ(db[0].title, "Alexander the Great: A Life");
    EXPECT_EQ(db[1].title, "Einstein: His Life and Universe");
    EXPECT_EQ(db[2].title, "Fahrenheit 451");
}

TEST_F(BookDatabaseTestInit, sorting_by_year) {
    auto mid = std::next(db.begin(), 3);
    std::partial_sort(db.begin(), mid, db.end(), comp::LessByYear{});
    EXPECT_EQ(db[0].year, 1818);
    EXPECT_EQ(db[1].year, 1876);
    EXPECT_EQ(db[2].year, 1895);
}
