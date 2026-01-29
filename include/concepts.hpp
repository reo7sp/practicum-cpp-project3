#pragma once

#include <concepts>
#include <iterator>

#include "book.hpp"

namespace bookdb {

template <typename T>
concept BookContainerLike = requires(T t) {
    { std::begin(t) };
    { std::end(t) };
    { *std::begin(t) } -> std::convertible_to<const Book&>;
};

template <typename T>
concept BookIterator = std::input_iterator<T> && requires(T it) {
    { *it } -> std::convertible_to<const Book&>;
};

template <typename S, typename I>
concept BookSentinel = std::sentinel_for<S, I> && BookIterator<I>;

template <typename P>
concept BookPredicate = std::predicate<P, const Book&>;

template <typename C>
concept BookComparator = requires(C c, const Book& a, const Book& b) {
    { c(a, b) } -> std::convertible_to<bool>;
};

}  // namespace bookdb
