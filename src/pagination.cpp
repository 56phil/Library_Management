#include "pagination.hpp"

ul booksPerPage(ul maxLines) {
  return maxLines + 1;
}

vvBook paginateBooks(const vBook& books, ul maxLines) {
  const ul capacity = booksPerPage(maxLines);
  vvBook pages(1);
  for (const auto& book : books) {
    if (pages.back().size() >= capacity) {
      pages.emplace_back();
    }
    pages.back().push_back(book);
  }
  return pages;
}
