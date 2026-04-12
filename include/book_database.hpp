#pragma once

#include <format>
#include <initializer_list>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

#include "book.hpp"
#include "concepts.hpp"

namespace bookdb {

template <BookContainerLike BookContainer = std::vector<Book>>
class BookDatabase {
public:
    using value_type = typename BookContainer::value_type;
    using reference = typename BookContainer::reference;
    using const_reference = typename BookContainer::const_reference;
    using iterator = typename BookContainer::iterator;
    using const_iterator = typename BookContainer::const_iterator;
    using difference_type = typename BookContainer::difference_type;
    using size_type = typename BookContainer::size_type;

    using AuthorContainer = std::unordered_set<std::string>;

    BookDatabase() = default;

    explicit BookDatabase(std::initializer_list<Book> init) {
        for (const auto& book : init) {
            PushBack(book);
        }
    }

    iterator begin() {
        return books_.begin();
    }

    const_iterator begin() const {
        return books_.begin();
    }

    const_iterator cbegin() const {
        return books_.cbegin();
    }

    iterator end() {
        return books_.end();
    }

    const_iterator end() const {
        return books_.end();
    }

    const_iterator cend() const {
        return books_.cend();
    }

    size_type size() const {
        return books_.size();
    }

    bool empty() const {
        return books_.empty();
    }

    void Clear() {
        books_.clear();
        authors_.clear();
    }

    void PushBack(const Book& book) {
        auto [author_it, _] = authors_.emplace(book.author);
        Book b = book;
        b.author = *author_it;
        books_.push_back(std::move(b));
    }

    template <typename GenreParam>
    void EmplaceBack(std::string_view title, std::string_view author, int year, GenreParam genre, double rating,
                     int read_count) {
        auto [author_it, _] = authors_.emplace(author);
        books_.emplace_back(title, *author_it, year, genre, rating, read_count);
    }

    const BookContainer& GetBooks() const {
        return books_;
    }

    const AuthorContainer& GetAuthors() const {
        return authors_;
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
    auto format(const bookdb::BookDatabase<std::vector<bookdb::Book>>& db, FormatContext& fc) const {
        std::format_to(fc.out(), "BookDatabase (size = {}): ", db.size());

        std::format_to(fc.out(), "Books:\n");
        for (const auto& book : db.GetBooks()) {
            std::format_to(fc.out(), "- {}\n", book);
        }

        std::format_to(fc.out(), "Authors:\n");
        for (const auto& author : db.GetAuthors()) {
            std::format_to(fc.out(), "- {}\n", author);
        }

        return fc.out();
    }

    constexpr auto parse(format_parse_context& ctx) {
        return ctx.begin();
    }
};

}  // namespace std
