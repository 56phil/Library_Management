#include "library.hpp"

#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <random>
#include <string>

namespace {

// Archive file that removes itself, so tests never touch library_data.txt.
class TempArchive {
public:
  TempArchive()
      : path(std::filesystem::temp_directory_path() /
             ("lms_test_" + std::to_string(std::random_device{}()) + ".txt")) {
    std::filesystem::remove(path);
  }

  ~TempArchive() {
    std::error_code ignored;
    std::filesystem::remove(path, ignored);
  }

  TempArchive(const TempArchive&) = delete;
  TempArchive& operator=(const TempArchive&) = delete;

  std::string str() const {
    return path.string();
  }

private:
  std::filesystem::path path;
};

Book dune() {
  return Book("Dune", "Frank Herbert", "9780441013593");
}

Book duneMessiah() {
  return Book("Dune Messiah", "Frank Herbert", "9780593098233");
}

Book programming() {
  return Book("The C++ Programming Language", "Bjarne Stroustrup", "9780321");
}

} // namespace

TEST_CASE("a new library is empty", "[library]") {
  const Library library;
  CHECK(library.empty());
  CHECK(library.size() == 0);
  CHECK(library.getAllBooks().empty());
}

TEST_CASE("addBook stores books keyed by ISBN", "[library]") {
  Library library;
  library.addBook(dune());
  library.addBook(programming());

  REQUIRE(library.size() == 2);
  CHECK_FALSE(library.empty());
  const umB books = library.getAllBooks();
  CHECK(books.at("9780441013593").getTitle() == "Dune");
  CHECK(books.at("9780321").getAuthor() == "Bjarne Stroustrup");
}

TEST_CASE("adding a second book with the same ISBN replaces the first",
          "[library]") {
  Library library;
  library.addBook(dune());

  Book replacement = dune();
  replacement.setTitle("Dune Messiah");
  library.addBook(replacement);

  REQUIRE(library.size() == 1);
  CHECK(library.getAllBooks().at("9780441013593").getTitle() == "Dune Messiah");
}

TEST_CASE("removeBook erases by ISBN and reports what happened", "[library]") {
  Library library;
  library.addBook(dune());
  library.addBook(programming());

  const Book key("ignored", "ignored", "9780441013593");
  CHECK(library.removeBook(key));
  CHECK(library.size() == 1);
  CHECK_FALSE(library.removeBook(key));
  CHECK(library.size() == 1);
}

TEST_CASE("searchByTitle matches whole titles only", "[library]") {
  Library library;
  library.addBook(dune());
  library.addBook(duneMessiah());

  vBook results;
  const std::string full = "Dune";
  library.searchByTitle(full, results);
  REQUIRE(results.size() == 1);
  CHECK(results.front().getISBN() == "9780441013593");

  const std::string prefix = "Dun";
  library.searchByTitle(prefix, results);
  CHECK(results.empty());
}

TEST_CASE("searchByAuthor returns every book by that author", "[library]") {
  Library library;
  library.addBook(dune());
  library.addBook(duneMessiah());
  library.addBook(programming());

  vBook results;
  const std::string herbert = "Frank Herbert";
  library.searchByAuthor(herbert, results);
  REQUIRE(results.size() == 2);
  for (const auto& book : results) {
    CHECK(book.getAuthor() == herbert);
  }

  const std::string unknown = "Nobody";
  library.searchByAuthor(unknown, results);
  CHECK(results.empty());
}

TEST_CASE("searchByISBN finds one book or none", "[library]") {
  Library library;
  library.addBook(dune());

  vBook results;
  const std::string isbn = "9780441013593";
  library.searchByISBN(isbn, results);
  REQUIRE(results.size() == 1);
  CHECK(results.front().getTitle() == "Dune");

  const std::string missing = "0000000000000";
  library.searchByISBN(missing, results);
  CHECK(results.empty());
}

TEST_CASE("saveToFile and loadFromFile round-trip the collection",
          "[library][serialization]") {
  const TempArchive archive;

  Library saved;
  saved.addBook(dune());
  saved.addBook(duneMessiah());
  saved.addBook(programming());
  saved.saveToFile(archive.str());
  REQUIRE(std::filesystem::exists(archive.str()));

  Library loaded;
  loaded.loadFromFile(archive.str());

  REQUIRE(loaded.size() == saved.size());
  const umB expected = saved.getAllBooks();
  const umB actual = loaded.getAllBooks();
  for (const auto& entry : expected) {
    REQUIRE(actual.count(entry.first) == 1);
    const Book& book = actual.at(entry.first);
    CHECK(book.getTitle() == entry.second.getTitle());
    CHECK(book.getAuthor() == entry.second.getAuthor());
    CHECK(book.getISBN() == entry.second.getISBN());
  }
}

TEST_CASE("loadFromFile replaces whatever the library already held",
          "[library][serialization]") {
  const TempArchive archive;

  Library saved;
  saved.addBook(dune());
  saved.saveToFile(archive.str());

  Library loaded;
  loaded.addBook(programming());
  loaded.loadFromFile(archive.str());

  REQUIRE(loaded.size() == 1);
  CHECK(loaded.getAllBooks().count("9780441013593") == 1);
  CHECK(loaded.getAllBooks().count("9780321") == 0);
}

TEST_CASE("loadFromFile ignores a missing file", "[library][serialization]") {
  const TempArchive archive;
  Library library;
  library.loadFromFile(archive.str());
  CHECK(library.empty());
}
