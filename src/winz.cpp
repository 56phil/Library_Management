#include "winz.hpp"

#include "lms_project.hpp"

Winz::Winz(int rows, int cols, int y, int x) : aWin(newwin(rows, cols, y, x)) {}
