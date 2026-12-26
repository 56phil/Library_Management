// Library.hpp
#ifndef LIBRARY_HPP
#define LIBRARY_HPP

#include "book.hpp"
#include "lms_project.hpp"

#include <string>

// File the interactive program stores its collection in.
inline constexpr const char* kLibraryDataFile = "library_data.txt";

class Library {
public:
  bool empty() const;
  ul size() const;
  umB getAllBooks() const {
    return books;
  }
  void addBook(const Book&);
  void displayAllBooks() const;
  bool removeBook(const Book& aBook);
  void searchByAuthor(const std::string& author, vBook& results) const;
  void searchByTitle(const std::string& title, vBook& results) const;
  void searchByISBN(const std::string& isbn, vBook& results) const;
  void saveToFile(const std::string& path) const;
  void loadFromFile(const std::string& path);

  // Serialization function
  template <class Archive>
  void serialize(Archive& ar, const unsigned int version) {
    static_cast<void>(version);
    ar & books;
  }

private:
  umB books;
};

#endif // LIBRARY_HPP
