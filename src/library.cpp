// library.cpp

#include "library.hpp"

#include "lms_project.hpp"

#include <fstream>
#include <iostream>
#include <string>

bool Library::empty() const {
  return this->books.empty();
}

ul Library::size() const {
  return this->books.size();
}

void Library::addBook(const Book& aBook) {
  books[aBook.getISBN()] = aBook;
}

bool Library::removeBook(const Book& aBook) {
  auto it =
      books.find(aBook.getISBN()); // Find the element in the unordered_map

  if (it != books.end()) {
    books.erase(it); // Erase the element using the iterator
    return true;     // Return true indicating successful erasure
  }
  return false; // Return false if element not found
}

void Library::displayAllBooks() const {
  for (const auto& aPair : books) {
    Book tmp;
    tmp = aPair.second;
    std::cout << tmp.formatBook();
  }
}

void Library::searchByAuthor(const std::string& author, vBook& results) const {
  results.clear();
  for (const auto& aPair : books) {
    if (aPair.second.getAuthor() == author) {
      results.emplace_back(aPair.second);
    }
  }
}

void Library::searchByISBN(const std::string& isbn, vBook& results) const {
  results.clear();
  for (const auto& aPair : books) {
    if (aPair.second.getISBN() == isbn) {
      results.emplace_back(aPair.second);
    }
  }
}

void Library::searchByTitle(const std::string& title, vBook& results) const {
  results.clear();
  for (const auto& aPair : books) {
    if (aPair.second.getTitle() == title) {
      results.emplace_back(aPair.second);
      // break;
    }
  }
}

void Library::saveToFile(const std::string& path) const {
  std::ofstream ofs(path);
  boost::archive::text_oarchive oa(ofs);
  oa << *this;
}

void Library::loadFromFile(const std::string& path) {
  std::ifstream ifs(path);
  if (ifs.is_open()) {
    boost::archive::text_iarchive ia(ifs);
    ia >> *this;
  }
}
