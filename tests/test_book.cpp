#include "book.hpp"

#include <catch2/catch_test_macros.hpp>
#include <functional>
#include <string>

TEST_CASE("Book stores the fields it was constructed with", "[book]") {
  const Book book("Dune", "Frank Herbert", "9780441013593");
  CHECK(book.getTitle() == "Dune");
  CHECK(book.getAuthor() == "Frank Herbert");
  CHECK(book.getISBN() == "9780441013593");
}

TEST_CASE("setters replace fields and clear empties them", "[book]") {
  Book book;
  CHECK(book.getTitle().empty());
  CHECK(book.getAuthor().empty());
  CHECK(book.getISBN().empty());

  book.setTitle("Dune Messiah");
  book.setAuthor("Frank Herbert");
  book.setISBN("9780593098233");
  CHECK(book.getTitle() == "Dune Messiah");
  CHECK(book.getAuthor() == "Frank Herbert");
  CHECK(book.getISBN() == "9780593098233");

  book.clear();
  CHECK(book.getTitle().empty());
  CHECK(book.getAuthor().empty());
  CHECK(book.getISBN().empty());
}

TEST_CASE("formatBook right-aligns each column and ends the line", "[book]") {
  const Book book("Dune", "Frank Herbert", "9780441013593");
  CHECK(book.formatBook(6, 14, 14) == "  Dune Frank Herbert 9780441013593\n");
  CHECK(book.formatBook().size() == 3 * 22 + 1);
}

TEST_CASE("Book ordering uses author, then title, then ISBN", "[book]") {
  const Book dune("Dune", "Frank Herbert", "9780441013593");
  const Book duneMessiah("Dune Messiah", "Frank Herbert", "9780593098233");
  const Book otherAuthor("Dune", "Other Author", "1");
  const Book laterIsbn("Dune", "Frank Herbert", "9780441013594");

  CHECK(dune < duneMessiah);
  CHECK(duneMessiah < otherAuthor);
  CHECK(dune < laterIsbn);
  CHECK_FALSE(laterIsbn < dune);
}

TEST_CASE("equal books hash equally", "[book]") {
  const std::hash<Book> hash;
  CHECK(hash(Book("Dune", "Frank Herbert", "1")) ==
        hash(Book("Dune", "Frank Herbert", "1")));
}
