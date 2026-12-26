# Library Management System (LMS)

The Library Management System (LMS) is a console application built using C++. It
provides a user-friendly interface for managing books in a library. Users can
perform various operations such as adding books, removing books, searching for
books by title or author, displaying all books in the library, and more.

## Features

- Add a book to the library
- Remove a book from the library
- Search for a book by title
- Search for a book by author
- Search for a book by ISBN
- Display all books in the library, paginated and sortable by title, author or
  ISBN
- User-friendly console interface with a menu system, built on ncurses
- The collection is stored between runs with Boost's text archive

## Getting Started

1. Ensure you have a C++ compiler installed on your system.
2. Clone the repository or download the source code files.
3. Build with CMake, as described below.
4. Run the executable:

   ```sh
   ./build/release/lms
   ```

5. The program will display a welcome message and the main menu. Follow the
   on-screen instructions to navigate through the menu and perform various
   operations.

## Requirements

| Tool | Version | Notes |
| --- | --- | --- |
| C++ compiler | C++20 | `clang++` or `g++` |
| [Boost](https://www.boost.org/) | 1.7x or newer | `brew install boost` / `apt install libboost-serialization-dev` |
| [ncurses](https://invisible-island.net/ncurses/) | any | `apt install libncurses-dev`; ships with macOS |
| CMake | 3.20+ | `brew install cmake` |
| Ninja | any | used by the presets; `brew install ninja` |
| [Catch2](https://github.com/catchorg/Catch2) | 3.x | optional: fetched automatically when not installed |
| `clang-format`, `clang-tidy` | any | optional: enable the format/tidy targets |

Boost serialization and ncurses are the only runtime dependencies. CMake looks
for them in the default locations and, on macOS, in the Homebrew prefixes
`/opt/homebrew` and `/usr/local`.

## Build and run

```sh
cmake --preset release
cmake --build --preset release
./build/release/lms          # opens the catalog in library_data.txt
./build/release/lms --help   # usage summary, no terminal needed
```

The interface needs a terminal of at least 24 rows by 112 columns. Resize the
terminal **before** starting the program.

Presets are defined in `CMakePresets.json`:

| Preset | Purpose |
| --- | --- |
| `debug` | `-g`, no optimisation |
| `release` | `-O3` (CMake default release flags) |
| `asan` | debug with AddressSanitizer and UBSan |
| `ci` | release with warnings as errors |

Without Ninja, configure a single directory by hand:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/lms
```

The collection is saved to `library_data.txt` in the working directory, so the
next run starts from the books you left behind.

## Tests

[`Catch2`](https://github.com/catchorg/Catch2) v3 drives the unit tests. CMake
uses an installed copy when available and otherwise fetches v3.8.1.

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

The suite covers the `Book` value type, `Library` add/remove/search, the
pagination math of the catalog window, and Boost archive round-trips through a
temporary file. It never talks to ncurses or the terminal, so it runs in CI and
on a headless machine. Two extra tests check the command line: `--help` prints
usage and an unknown argument fails.

The sanitizer preset runs the same suite under ASan/UBSan:

```sh
cmake --preset asan
cmake --build --preset asan
ctest --preset asan
```

## Tooling

| Command | Effect |
| --- | --- |
| `cmake --build --preset debug --target format` | rewrite sources with `.clang-format` |
| `cmake --build --preset debug --target format-check` | fail on unformatted sources |
| `cmake --build --preset debug --target tidy` | run `.clang-tidy` over `src/` |

The format and tidy targets are only created when `clang-format` and
`clang-tidy` are found. Homebrew's LLVM is keg-only, so its tools live in
`/opt/homebrew/opt/llvm/bin`; CMake looks there as well.

`.editorconfig`, `.clang-format` and `.clang-tidy` keep editors and CI
consistent.

## Editor support

CMake writes `compile_commands.json` into each preset build directory
(`build/release/compile_commands.json`, ...). Point clangd at it, for example
with a symlink at the repository root:

```sh
ln -sf build/release/compile_commands.json compile_commands.json
```

The symlink is git-ignored.

## Continuous integration

`.github/workflows/ci.yml` runs on every push and pull request on
`ubuntu-latest`: it installs clang, clang-tidy, CMake, Ninja,
`libboost-serialization-dev` and `libncurses-dev`, configures the `ci` preset,
builds, runs `ctest`, checks formatting with a pinned clang-format, and runs
clang-tidy.

## Project layout

```text
CMakeLists.txt          targets, dependencies, tooling targets
CMakePresets.json       debug / release / asan / ci presets
src/
  lms_project.hpp       shared typedefs and Boost archive headers
  book.hpp/.cpp         Book value type and its column formatting
  library.hpp/.cpp      Library CRUD, search and archive load/save
  pagination.hpp/.cpp   catalog page math
  winz.hpp/.cpp         ncurses window handle
  main.cpp              ncurses menus, catalog view, argument parsing
tests/
  test_book.cpp         Book storage, formatting, ordering
  test_library.cpp      CRUD, search, serialization round-trips
  test_pagination.cpp   page capacity and pagination
.github/workflows/ci.yml
```

## Contributing

Contributions to the Library Management System project are welcome! If you have
any suggestions, bug fixes, or new features to propose, please open an issue or
submit a pull request.

## License

The Library Management System project is licensed under the [CC0-1.0](LICENSE).

Feel free to modify and use the project according to your needs.
