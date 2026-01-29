#pragma once

#include <format>
#include <string_view>

namespace bookdb {

enum class Genre {
    Fiction,
    NonFiction,
    SciFi,
    Biography,
    Mystery,
    Unknown,
};

constexpr Genre GenreFromString(std::string_view s) {
    // clang-format off
    if (s == "Fiction")     return Genre::Fiction;
    if (s == "NonFiction")  return Genre::NonFiction;
    if (s == "SciFi")       return Genre::SciFi;
    if (s == "Biography")   return Genre::Biography;
    if (s == "Mystery")     return Genre::Mystery;
    // clang-format on
    return Genre::Unknown;
}

constexpr std::string_view ToString(Genre g) {
    // clang-format off
    switch (g) {
        case Genre::Fiction:     return "Fiction";
        case Genre::NonFiction:  return "NonFiction";
        case Genre::SciFi:       return "SciFi";
        case Genre::Biography:   return "Biography";
        case Genre::Mystery:     return "Mystery";
        case Genre::Unknown:     return "Unknown";
    }
    // clang-format on
    return "Unknown";
}

struct Book {
    std::string_view author;  // string_view для экономии памяти, чтобы ссылаться на оригинальную строку, хранящуюся в
                              // другом контейнере
    std::string title;
    int year;
    Genre genre;
    double rating;
    int read_count;

    constexpr Book(std::string_view title, std::string_view author, int year, Genre genre, double rating,
                   int read_count)
        : author(author), title(title), year(year), genre(genre), rating(rating), read_count(read_count) {}

    constexpr Book(std::string_view title, std::string_view author, int year, std::string_view genre, double rating,
                   int read_count)
        : author(author), title(title), year(year), genre(GenreFromString(genre)), rating(rating),
          read_count(read_count) {}
};
}  // namespace bookdb

namespace std {

template <>
struct formatter<bookdb::Genre, char> {
    template <typename FormatContext>
    FormatContext::iterator format(const bookdb::Genre g, FormatContext& fc) const {
        return format_to(fc.out(), "{}", bookdb::ToString(g));
    }

    constexpr auto parse(format_parse_context& ctx) {
        return ctx.begin();
    }
};

template <>
struct formatter<bookdb::Book, char> {
    template <typename FormatContext>
    FormatContext::iterator format(const bookdb::Book b, FormatContext& fc) const {
        return format_to(fc.out(), "Book{{title=\"{}\", author=\"{}\", year={}, genre={}, rating={}, read_count={}}}",
                         b.title, b.author, b.year, b.genre, b.rating, b.read_count);
    }

    constexpr auto parse(format_parse_context& ctx) {
        return ctx.begin();
    }
};

}  // namespace std
