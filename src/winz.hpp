#ifndef WINZ_HPP
#define WINZ_HPP

#include "lms_project.hpp"

#include <ncurses.h>

// Thin handle for one ncurses window. The window itself belongs to curses and
// is torn down by endwin(), so this class never deletes it.
class Winz {
public:
  Winz() = default;
  Winz(int rows, int cols, int y, int x);
  Winz(const Winz&) = default;
  Winz(Winz&&) = default;
  Winz& operator=(const Winz&) = default;
  Winz& operator=(Winz&&) = default;
  ~Winz() = default;

  WINDOW* get() const {
    return aWin;
  }

private:
  WINDOW* aWin = nullptr;
};

#endif // WINZ_HPP
