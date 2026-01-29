#include <gtest/gtest.h>
#include <span>

#include "book.hpp"
#include "book_database.hpp"
#include "filters.hpp"
#include "statsistics.hpp"

using namespace bookdb;

TEST(BookDatabase, Empty) {
    BookDatabase db;
    EXPECT_TRUE(db.empty());
    EXPECT_EQ(db.size(), 0);
    EXPECT_EQ(db.begin(), db.end());
    EXPECT_TRUE(db.GetBooks().empty());
    EXPECT_TRUE(db.GetAuthors().empty());
}

TEST(BookDatabase, PushBack) {
    BookDatabase db;
    db.PushBack(Book("1984", "George Orwell", 1949, Genre::SciFi, 4.0, 190));
    db.PushBack(Book("Animal Farm", "George Orwell", 1945, Genre::Fiction, 4.4, 143));
    db.PushBack(Book("The Great Gatsby", "F. Scott Fitzgerald", 1925, Genre::Fiction, 4.5, 120));

    EXPECT_EQ(db.size(), 3);
    EXPECT_EQ(db.GetAuthors().size(), 2);

    const auto& books = db.GetBooks();
    EXPECT_EQ(books[0].title, "1984");
    EXPECT_EQ(books[0].author, "George Orwell");
    EXPECT_EQ(books[0].year, 1949);
    EXPECT_EQ(books[1].title, "Animal Farm");
    EXPECT_EQ(books[1].author, "George Orwell");
    EXPECT_EQ(books[2].title, "The Great Gatsby");
    EXPECT_EQ(books[2].author, "F. Scott Fitzgerald");
}

TEST(BookDatabase, EmplaceBack) {
    BookDatabase db;
    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.0, 190);
    db.EmplaceBack("Animal Farm", "George Orwell", 1945, Genre::Fiction, 4.4, 143);
    db.EmplaceBack("The Great Gatsby", "F. Scott Fitzgerald", 1925, Genre::Fiction, 4.5, 120);

    EXPECT_EQ(db.size(), 3);
    EXPECT_EQ(db.GetAuthors().size(), 2);

    const auto& books = db.GetBooks();
    EXPECT_EQ(books[0].title, "1984");
    EXPECT_EQ(books[0].author, "George Orwell");
    EXPECT_EQ(books[0].year, 1949);
    EXPECT_EQ(books[1].title, "Animal Farm");
    EXPECT_EQ(books[1].author, "George Orwell");
    EXPECT_EQ(books[2].title, "The Great Gatsby");
    EXPECT_EQ(books[2].author, "F. Scott Fitzgerald");
}

TEST(BookDatabase, InitializerList) {
    BookDatabase db{
        Book("1984", "George Orwell", 1949, Genre::SciFi, 4.0, 190),
        Book("Animal Farm", "George Orwell", 1945, Genre::Fiction, 4.4, 143),
        Book("The Great Gatsby", "F. Scott Fitzgerald", 1925, Genre::Fiction, 4.5, 120),
    };

    EXPECT_EQ(db.size(), 3);
    EXPECT_EQ(db.GetAuthors().size(), 2);

    const auto& books = db.GetBooks();
    EXPECT_EQ(books[0].title, "1984");
    EXPECT_EQ(books[0].author, "George Orwell");
    EXPECT_EQ(books[0].year, 1949);
    EXPECT_EQ(books[1].title, "Animal Farm");
    EXPECT_EQ(books[1].author, "George Orwell");
    EXPECT_EQ(books[2].title, "The Great Gatsby");
    EXPECT_EQ(books[2].author, "F. Scott Fitzgerald");
}

TEST(BookDatabase, Clear) {
    BookDatabase db;
    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.0, 190);
    db.EmplaceBack("Animal Farm", "George Orwell", 1945, Genre::Fiction, 4.4, 143);
    db.EmplaceBack("The Great Gatsby", "F. Scott Fitzgerald", 1925, Genre::Fiction, 4.5, 120);

    ASSERT_EQ(db.size(), 3);
    db.Clear();

    EXPECT_TRUE(db.empty());
    EXPECT_EQ(db.size(), 0);
    EXPECT_TRUE(db.GetBooks().empty());
    EXPECT_TRUE(db.GetAuthors().empty());
    EXPECT_EQ(db.begin(), db.end());
}

TEST(Statistics, BuildAuthorHistogramFlat_EmptyDb_ReturnsEmpty) {
    BookDatabase db;

    auto hist = buildAuthorHistogramFlat(db);

    EXPECT_TRUE(hist.empty());
}

TEST(Statistics, BuildAuthorHistogramFlat_CountsBooksPerAuthor) {
    BookDatabase db;
    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.0, 190);
    db.EmplaceBack("Animal Farm", "George Orwell", 1945, Genre::Fiction, 4.4, 143);
    db.EmplaceBack("The Great Gatsby", "F. Scott Fitzgerald", 1925, Genre::Fiction, 4.5, 120);

    auto hist = buildAuthorHistogramFlat(db);

    EXPECT_EQ(hist.size(), 2);
    EXPECT_EQ(hist["George Orwell"], 2);
    EXPECT_EQ(hist["F. Scott Fitzgerald"], 1);
}

TEST(Statistics, CalculateAverageRating_EmptyDb_ReturnsZero) {
    BookDatabase db;

    EXPECT_DOUBLE_EQ(calculateAverageRating(db), 0.0);
}

TEST(Statistics, CalculateAverageRating_SingleBook_ReturnsBookRating) {
    BookDatabase db;
    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.0, 190);

    EXPECT_DOUBLE_EQ(calculateAverageRating(db), 4.0);
}

TEST(Statistics, CalculateAverageRating_MultipleBooks_ReturnsCorrectAverage) {
    BookDatabase db;
    db.EmplaceBack("A", "Author", 2000, Genre::Fiction, 4.0, 10);
    db.EmplaceBack("B", "Author", 2000, Genre::Fiction, 6.0, 10);

    EXPECT_DOUBLE_EQ(calculateAverageRating(db), 5.0);
}

TEST(Statistics, CalculateGenreRatings_EmptyRange_ReturnsEmpty) {
    BookDatabase db;

    auto ratings = calculateGenreRatings(db.begin(), db.end());

    EXPECT_TRUE(ratings.empty());
}

TEST(Statistics, CalculateGenreRatings_MultipleGenres_ReturnsAveragedRatings) {
    BookDatabase db;
    db.EmplaceBack("A", "A", 2000, Genre::Fiction, 4.0, 10);
    db.EmplaceBack("B", "B", 2000, Genre::Fiction, 6.0, 10);
    db.EmplaceBack("C", "C", 2000, Genre::SciFi, 5.0, 10);

    auto ratings = calculateGenreRatings(db.begin(), db.end());

    EXPECT_GE(ratings.size(), 2);
    EXPECT_DOUBLE_EQ(ratings[Genre::Fiction], 5.0);
    EXPECT_DOUBLE_EQ(ratings[Genre::SciFi], 5.0);
}

TEST(Statistics, SampleRandomBooks_EmptyDb_ReturnsEmpty) {
    BookDatabase db;

    auto sampled = sampleRandomBooks(db, 5);

    EXPECT_TRUE(sampled.empty());
}

TEST(Statistics, SampleRandomBooks_NLargerThanSize_ReturnsAllBooks) {
    BookDatabase db;
    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.0, 190);
    db.EmplaceBack("Animal Farm", "George Orwell", 1945, Genre::Fiction, 4.4, 143);

    auto sampled = sampleRandomBooks(db, 10);

    EXPECT_EQ(sampled.size(), 2);
}

TEST(Statistics, GetTopNBy_EmptyDb_ReturnsEmpty) {
    BookDatabase db;

    auto top = getTopNBy(db, 3);

    EXPECT_TRUE(top.empty());
}

TEST(Statistics, GetTopNBy_NLargerThanSize_ReturnsAllInDescendingRating) {
    BookDatabase db;
    db.EmplaceBack("Low", "A", 2000, Genre::Fiction, 3.0, 10);
    db.EmplaceBack("High", "B", 2000, Genre::Fiction, 5.0, 10);

    auto top = getTopNBy(db, 10);

    ASSERT_EQ(top.size(), 2);
    EXPECT_DOUBLE_EQ(top[0].get().rating, 5.0);
    EXPECT_DOUBLE_EQ(top[1].get().rating, 3.0);
}

TEST(Statistics, GetTopNBy_TakeExactlyN_ReturnsTopNByRating) {
    BookDatabase db;
    db.EmplaceBack("A", "A", 2000, Genre::Fiction, 3.0, 10);
    db.EmplaceBack("B", "B", 2000, Genre::Fiction, 5.0, 10);
    db.EmplaceBack("C", "C", 2000, Genre::Fiction, 4.0, 10);

    auto top = getTopNBy(db, 2);

    ASSERT_EQ(top.size(), 2);
    EXPECT_DOUBLE_EQ(top[0].get().rating, 5.0);
    EXPECT_DOUBLE_EQ(top[1].get().rating, 4.0);
}

TEST(Filters, YearBetween_BookInRange_ReturnsTrue) {
    Book b("T", "A", 1950, Genre::Fiction, 4.0, 10);

    auto pred = YearBetween(1900, 1999);

    EXPECT_TRUE(pred(b));
}

TEST(Filters, YearBetween_BookOutsideRange_ReturnsFalse) {
    Book b("T", "A", 1850, Genre::Fiction, 4.0, 10);

    auto pred = YearBetween(1900, 1999);

    EXPECT_FALSE(pred(b));
}

TEST(Filters, YearBetween_BookOnBoundary_Inclusive) {
    Book b1("T", "A", 1900, Genre::Fiction, 4.0, 10);
    Book b2("T", "A", 1999, Genre::Fiction, 4.0, 10);

    auto pred = YearBetween(1900, 1999);

    EXPECT_TRUE(pred(b1));
    EXPECT_TRUE(pred(b2));
}

TEST(Filters, RatingAbove_BookAbove_ReturnsTrue) {
    Book b("T", "A", 2000, Genre::Fiction, 4.5, 10);

    EXPECT_TRUE(RatingAbove(4.0)(b));
}

TEST(Filters, RatingAbove_BookBelowOrEqual_ReturnsFalse) {
    Book b("T", "A", 2000, Genre::Fiction, 4.0, 10);

    EXPECT_FALSE(RatingAbove(4.0)(b));
    EXPECT_FALSE(RatingAbove(4.5)(b));
}

TEST(Filters, GenreIs_Match_ReturnsTrue) {
    Book b("T", "A", 2000, Genre::SciFi, 4.0, 10);

    EXPECT_TRUE(GenreIs(Genre::SciFi)(b));
}

TEST(Filters, GenreIs_NoMatch_ReturnsFalse) {
    Book b("T", "A", 2000, Genre::Fiction, 4.0, 10);

    EXPECT_FALSE(GenreIs(Genre::SciFi)(b));
}

TEST(Filters, AllOf_AllTrue_ReturnsTrue) {
    Book b("T", "A", 1950, Genre::Fiction, 4.5, 10);

    auto pred = all_of(YearBetween(1900, 1999), RatingAbove(4.0));

    EXPECT_TRUE(pred(b));
}

TEST(Filters, AllOf_OneFalse_ReturnsFalse) {
    Book b("T", "A", 1950, Genre::Fiction, 3.0, 10);

    auto pred = all_of(YearBetween(1900, 1999), RatingAbove(4.0));

    EXPECT_FALSE(pred(b));
}

TEST(Filters, AnyOf_OneTrue_ReturnsTrue) {
    Book b("T", "A", 1850, Genre::Fiction, 4.5, 10);

    auto pred = any_of(YearBetween(1900, 1999), RatingAbove(4.0));

    EXPECT_TRUE(pred(b));
}

TEST(Filters, AnyOf_AllFalse_ReturnsFalse) {
    Book b("T", "A", 1850, Genre::Fiction, 3.0, 10);

    auto pred = any_of(YearBetween(1900, 1999), RatingAbove(4.0));

    EXPECT_FALSE(pred(b));
}

TEST(Filters, FilterBooks_EmptyRange_ReturnsEmpty) {
    BookDatabase db;

    auto result = filterBooks(db.begin(), db.end(), YearBetween(1900, 1999));

    EXPECT_TRUE(result.empty());
}

TEST(Filters, FilterBooks_NoMatch_ReturnsEmpty) {
    BookDatabase db;
    db.EmplaceBack("A", "A", 1850, Genre::Fiction, 3.0, 10);

    auto result = filterBooks(db.begin(), db.end(), all_of(YearBetween(1900, 1999), RatingAbove(4.0)));

    EXPECT_TRUE(result.empty());
}

TEST(Filters, FilterBooks_AllMatch_ReturnsAll) {
    BookDatabase db;
    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.0, 190);
    db.EmplaceBack("Animal Farm", "George Orwell", 1945, Genre::Fiction, 4.4, 143);

    auto result = filterBooks(db.begin(), db.end(), YearBetween(1900, 1999));

    EXPECT_EQ(result.size(), 2);
}

TEST(Filters, FilterBooks_PartialMatch_ReturnsOnlyMatching) {
    BookDatabase db;
    db.EmplaceBack("Old", "A", 1850, Genre::Fiction, 4.5, 10);
    db.EmplaceBack("New", "B", 1950, Genre::Fiction, 4.5, 10);

    auto result = filterBooks(db.begin(), db.end(), YearBetween(1900, 1999));

    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0].get().title, "New");
}

TEST(Filters, FilterBooks_WithSpan_ReturnsMatching) {
    BookDatabase db;
    db.EmplaceBack("1984", "George Orwell", 1949, Genre::SciFi, 4.0, 190);
    db.EmplaceBack("Animal Farm", "George Orwell", 1945, Genre::Fiction, 4.4, 143);

    const auto& books = db.GetBooks();
    std::span<const Book> range(books.data(), books.size());
    auto result = filterBooks(range, GenreIs(Genre::SciFi));

    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0].get().title, "1984");
}
