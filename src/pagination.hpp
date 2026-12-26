#ifndef PAGINATION_HPP
#define PAGINATION_HPP

#include "book.hpp"
#include "lms_project.hpp"

/*
   Number of books one page holds when the catalog window has room for
   `maxLines` rows of books. The historical paging loop closed a page only
   after it had already grown past `maxLines`, so a page holds one more book
   than the window has rows.
 */
ul booksPerPage(ul maxLines);

/*
   Split a collection of books into pages that fit the catalog window.
   Order is preserved and the result always holds at least one page, so an
   empty collection yields a single empty page.
 */
vvBook paginateBooks(const vBook& books, ul maxLines);

#endif // PAGINATION_HPP
