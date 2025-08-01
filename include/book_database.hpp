#pragma once

#include <print>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

#include "book.hpp"
#include "concepts.hpp"
#include "heterogeneous_lookup.hpp"

namespace bookdb {

template <BookContainerLike BookContainer = std::vector<Book>>
class BookDatabase {
public:
    using value_type = typename BookContainer::value_type;
    using size_type = typename BookContainer::size_type;
    using difference_type = typename BookContainer::difference_type;
    using reference = typename BookContainer::reference;
    using const_reference = typename BookContainer::const_reference;
    using pointer = typename BookContainer::pointer;
    using const_pointer = typename BookContainer::const_pointer;
    using iterator = typename BookContainer::iterator;
    using const_iterator = typename BookContainer::const_iterator;
    using reverse_iterator = typename BookContainer::reverse_iterator;
    using const_reverse_iterator = typename BookContainer::const_reverse_iterator;

    using AuthorContainer = std::unordered_set<std::string>;

    BookDatabase() = default;

    BookDatabase(std::initializer_list<Book> books) : books_{books} {
        for (auto &book : books_) {
            add_author(book.author);
        }
    }

    void clear() {
        books_.clear();
        authors_.clear();
    }

    // Standard container interface methods

    bool empty() const noexcept { return books_.empty(); }
    size_type size() const noexcept { return books_.size(); }
    size_type capacity() const noexcept { return books_.capacity(); }
    void reserve(size_type new_cap) { books_.reserve(new_cap); }

    iterator begin() { return books_.begin(); }
    const_iterator cbegin() const { return books_.cbegin(); }
    iterator end() { return books_.end(); }
    const_iterator cend() const { return books_.cend(); }
    reverse_iterator rbegin() { return std::make_reverse_iterator(end()); }
    const_reverse_iterator crbegin() const { return std::make_reverse_iterator(cend()); }
    reverse_iterator rend() { return std::make_reverse_iterator(begin()); }
    const_reverse_iterator crend() const { return std::make_reverse_iterator(cbegin()); }

    reference operator[](const size_t idx) noexcept { return books_[idx]; }
    const_reference operator[](const size_t idx) const noexcept { return books_[idx]; }
    reference at(const size_t idx) { return books_.at(idx); }
    const_reference at(const size_t idx) const { return books_.at(idx); }

    reference front() noexcept { return books_[0]; }
    const_reference front() const noexcept { return books_[0]; }
    reference back() noexcept { return books_[size() - 1]; }
    const_reference back() const noexcept { return books_[size() - 1]; }

    void push_back(const Book &book) {
        books_.push_back(book);
        add_author(book.author);
    }

    void emplace_back(auto &&...args) {
        books_.emplace_back(std::forward<decltype(args)>(args)...);
        auto &book = books_.back();
        add_author(book.author);
    }

    const BookContainer &get_books() const { return books_; }
    const AuthorContainer &get_authors() const { return authors_; }

private:
    constexpr void add_author(std::string_view author) {
        if (!author.empty()) {
            authors_.emplace(author);
        }
    }

private:
    BookContainer books_;
    AuthorContainer authors_;
};

}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::BookDatabase<std::vector<bookdb::Book>>> {
    template <typename FormatContext>
    auto format(const bookdb::BookDatabase<std::vector<bookdb::Book>> &db, FormatContext &fc) const {
        format_to(fc.out(), "BookDatabase (size = {}): ", db.size());

        format_to(fc.out(), "Books:\n");
        for (const auto &book : db.get_books()) {
            format_to(fc.out(), "- {}\n", book);
        }

        format_to(fc.out(), "Authors:\n");
        for (const auto &author : db.get_authors()) {
            format_to(fc.out(), "- {}\n", author);
        }
        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};
}  // namespace std
