#pragma once

#include "book.hpp"

namespace bookdb::comp {

struct LessByAuthor {
    constexpr bool operator()(const Book& a, const Book& b) const noexcept {
        return a.author < b.author;
    }
};

struct LessByTitle {
    constexpr bool operator()(const Book& a, const Book& b) const noexcept {
        return a.title < b.title;
    }
};

struct LessByYear {
    constexpr bool operator()(const Book& a, const Book& b) const noexcept {
        return a.year < b.year;
    }
};

struct LessByGenre {
    constexpr bool operator()(const Book& a, const Book& b) const noexcept {
        return a.genre < b.genre;
    }
};

struct LessByRating {
    constexpr bool operator()(const Book& a, const Book& b) const noexcept {
        return a.rating < b.rating;
    }
};

struct LessByPopularity {
    constexpr bool operator()(const Book& a, const Book& b) const noexcept {
        return a.read_count < b.read_count;
    }
};

}  // namespace bookdb::comp
