#pragma once

#include <concepts>
#include <iterator>

#include "book.hpp"

namespace bookdb {

template <typename T>
concept BookIterator = std::random_access_iterator<T>;

template <typename T>
concept BookContainerLike = requires(T cont, const T ccont) {
    requires std::regular<T>;
    requires std::swappable<T>;
    requires std::destructible<typename T::value_type>;
    requires std::same_as<typename T::reference, typename T::value_type &>;
    requires std::same_as<typename T::const_reference, const typename T::value_type &>;
    requires BookIterator<typename T::iterator>;
    requires BookIterator<typename T::const_iterator>;
    requires std::same_as<typename T::difference_type,
                          typename std::iterator_traits<typename T::iterator>::difference_type>;
    requires std::same_as<typename T::difference_type,
                          typename std::iterator_traits<typename T::const_iterator>::difference_type>;
    { cont.begin() } -> std::same_as<typename T::iterator>;
    { cont.end() } -> std::same_as<typename T::iterator>;
    { ccont.begin() } -> std::same_as<typename T::const_iterator>;
    { ccont.end() } -> std::same_as<typename T::const_iterator>;
    { cont.cbegin() } -> std::same_as<typename T::const_iterator>;
    { cont.cend() } -> std::same_as<typename T::const_iterator>;
    { cont.size() } -> std::same_as<typename T::size_type>;
    { cont.max_size() } -> std::same_as<typename T::size_type>;
    { cont.empty() } -> std::same_as<bool>;
    { cont.clear() };
};

template <typename S, typename I>
concept BookSentinel = std::sentinel_for<S, I>;

template <typename P>
concept BookPredicate = std::predicate<P, const Book &>;

template <typename C>
concept BookComparator = std::relation<C, const Book &, const Book &>;

}  // namespace bookdb