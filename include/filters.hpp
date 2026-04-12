#pragma once

#include <functional>
#include <span>
#include <vector>

#include "book.hpp"
#include "concepts.hpp"

namespace bookdb {

inline auto YearBetween(int min_year, int max_year) {
    return [min_year, max_year](const Book& b) { return b.year >= min_year && b.year <= max_year; };
}

inline auto RatingAbove(double threshold) {
    return [threshold](const Book& b) { return b.rating > threshold; };
}

inline auto GenreIs(Genre genre) {
    return [genre](const Book& b) { return b.genre == genre; };
}

template <typename... Preds>
auto all_of(Preds&&... preds) {
    return [...ps = std::forward<Preds>(preds)](const Book& b) {
        return (ps(b) && ...);
    };
}

template <typename... Preds>
auto any_of(Preds&&... preds) {
    return [...ps = std::forward<Preds>(preds)](const Book& b) {
        return (ps(b) || ...);
    };
}

template <BookIterator It, BookSentinel<It> Sent, BookPredicate Pred>
std::vector<std::reference_wrapper<const Book>> filterBooks(It first, Sent last, Pred pred) {
    std::vector<std::reference_wrapper<const Book>> result;
    for (; first != last; ++first) {
        if (pred(*first)) {
            result.push_back(std::cref(*first));
        }
    }

    return result;
}

template <BookPredicate Pred>
std::vector<std::reference_wrapper<const Book>> filterBooks(std::span<const Book> range, Pred pred) {
    return filterBooks(range.begin(), range.end(), pred);
}

}  // namespace bookdb
