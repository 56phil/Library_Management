#include "pagination.hpp"

#include <catch2/catch_test_macros.hpp>
#include <string>

namespace {

vBook makeBooks(int count) {
  vBook books;
  for (int i = 0; i < count; ++i) {
    const std::string suffix = std::to_string(i);
    books.emplace_back("Title " + suffix, "Author", "isbn-" + suffix);
  }
  return books;
}

} // namespace

TEST_CASE("a page holds one more book than the window has rows",
          "[pagination]") {
  CHECK(booksPerPage(1) == 2);
  CHECK(booksPerPage(18) == 19);
}

TEST_CASE("an empty collection still has one page", "[pagination]") {
  const vvBook pages = paginateBooks(vBook(), 5);
  REQUIRE(pages.size() == 1);
  CHECK(pages.front().empty());
}

TEST_CASE("a small collection fits on the first page", "[pagination]") {
  const vvBook pages = paginateBooks(makeBooks(3), 2);
  REQUIRE(pages.size() == 1);
  CHECK(pages.front().size() == 3);
}

TEST_CASE("pages fill up before the next one starts", "[pagination]") {
  const vvBook pages = paginateBooks(makeBooks(5), 2);
  REQUIRE(pages.size() == 2);
  CHECK(pages[0].size() == 3);
  CHECK(pages[1].size() == 2);
}

TEST_CASE("an exact multiple of the capacity spreads over equal pages",
          "[pagination]") {
  const vvBook pages = paginateBooks(makeBooks(6), 1);
  REQUIRE(pages.size() == 3);
  for (const auto& page : pages) {
    CHECK(page.size() == 2);
  }
}

TEST_CASE("pagination preserves the order of the collection", "[pagination]") {
  const vBook books = makeBooks(5);
  const vvBook pages = paginateBooks(books, 2);

  ul index = 0;
  for (const auto& page : pages) {
    for (const auto& book : page) {
      CHECK(book.getISBN() == "isbn-" + std::to_string(index));
      ++index;
    }
  }
  CHECK(index == books.size());
}
