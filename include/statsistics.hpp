#pragma once

#include <algorithm>
#include <flat_map>
#include <functional>
#include <iterator>
#include <numeric>
#include <random>
#include <string_view>
#include <vector>

#include "book_database.hpp"
#include "comparators.hpp"
#include "concepts.hpp"
#include "heterogeneous_lookup.hpp"

namespace bookdb {

template <BookContainerLike Container, typename Comparator = TransparentStringLess>
std::flat_map<std::string_view, std::size_t, Comparator> buildAuthorHistogramFlat(const BookDatabase<Container>& cont,
                                                                                  Comparator comp = {}) {
    std::flat_map<std::string_view, std::size_t, Comparator> counts(comp);
    for (const auto& book : cont.GetBooks()) {
        counts[book.author]++;
    }

    return counts;
}

template <BookIterator It, BookSentinel<It> Sent, typename Comparator = std::less<Genre>>
std::flat_map<Genre, double, Comparator> calculateGenreRatings(It first, Sent last, Comparator comp = {}) {
    std::flat_map<Genre, std::size_t, Comparator> counts(comp);
    for (It it = first; it != last; ++it) {
        ++counts[(*it).genre];
    }

    std::flat_map<Genre, double, Comparator> ratings(comp);
    for (It it = first; it != last; ++it) {
        ratings[(*it).genre] += (*it).rating / counts[(*it).genre];
    }

    return ratings;
}

template <BookContainerLike Container, typename Comparator = std::less<Genre>>
std::flat_map<Genre, double, Comparator> calculateGenreRatings(const BookDatabase<Container>& cont,
                                                               Comparator comp = {}) {
    return calculateGenreRatings(cont.begin(), cont.end(), comp);
}

template <BookContainerLike Container>
double calculateAverageRating(const BookDatabase<Container>& cont) {
    const auto& books = cont.GetBooks();
    if (cont.GetBooks().empty()) {
        return 0.0;
    }

    double sum = std::accumulate(books.begin(), books.end(), 0.0,
                                 [](double acc, const Book& b) { return acc + b.rating; });
    double average = sum / books.size();

    return average;
}

template <BookContainerLike Container>
std::vector<std::reference_wrapper<const Book>> sampleRandomBooks(const BookDatabase<Container>& cont, std::size_t n) {
    std::vector<std::reference_wrapper<const Book>> result;
    result.reserve(n);
    const auto& books = cont.GetBooks();
    std::sample(books.begin(), books.end(), std::back_inserter(result), n, std::mt19937{std::random_device{}()});

    return result;
}

template <BookContainerLike Container, typename Comparator = comp::LessByRating>
std::vector<std::reference_wrapper<const Book>> getTopNBy(BookDatabase<Container>& cont, std::size_t n,
                                                          Comparator comp = {}) {
    std::sort(cont.begin(), cont.end(), [&comp](const Book& a, const Book& b) { return comp(b, a); });

    const auto take = std::min(n, cont.size());
    std::vector<std::reference_wrapper<const Book>> result;
    result.reserve(take);
    std::transform(cont.begin(), cont.begin() + take, std::back_inserter(result),
                   [](const Book& b) { return std::cref(b); });

    return result;
}

}  // namespace bookdb
