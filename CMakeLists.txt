cmake_minimum_required(VERSION 3.20)

project(library_management VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

option(LIBRARY_MANAGEMENT_WERROR "Treat compiler warnings as errors" OFF)
option(LIBRARY_MANAGEMENT_SANITIZE "Build with AddressSanitizer and UBSan" OFF)

function(enable_project_warnings target)
  if(CMAKE_CXX_COMPILER_ID MATCHES "AppleClang|Clang|GNU")
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
    if(LIBRARY_MANAGEMENT_WERROR)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endfunction()

# Homebrew kegs are not on CMake's default search path.
foreach(prefix /opt/homebrew /usr/local)
  if(IS_DIRECTORY "${prefix}")
    list(APPEND CMAKE_PREFIX_PATH "${prefix}")
  endif()
endforeach()

# --- Dependencies -----------------------------------------------------------

if(POLICY CMP0167)
  cmake_policy(SET CMP0167 NEW) # FindBoost module is gone; use BoostConfig.
endif()

find_package(Boost REQUIRED COMPONENTS serialization)
find_package(Curses REQUIRED)

if(LIBRARY_MANAGEMENT_SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

# --- Targets ----------------------------------------------------------------

add_library(lms_core STATIC
  src/book.cpp
  src/library.cpp
  src/pagination.cpp)
target_include_directories(lms_core PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(lms_core PUBLIC Boost::serialization)
enable_project_warnings(lms_core)

add_executable(lms src/main.cpp src/winz.cpp)
target_include_directories(lms PRIVATE ${CURSES_INCLUDE_DIRS})
target_link_libraries(lms PRIVATE lms_core ${CURSES_LIBRARIES})
enable_project_warnings(lms)

include(GNUInstallDirs)
install(TARGETS lms RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# --- Tests ------------------------------------------------------------------

include(CTest)
if(BUILD_TESTING)
  find_package(Catch2 3 QUIET)
  if(NOT Catch2_FOUND)
    include(FetchContent)
    FetchContent_Declare(Catch2
      GIT_REPOSITORY https://github.com/catchorg/Catch2.git
      GIT_TAG v3.8.1)
    FetchContent_MakeAvailable(Catch2)
  endif()

  add_executable(lms_tests
    tests/test_book.cpp
    tests/test_library.cpp
    tests/test_pagination.cpp)
  target_link_libraries(lms_tests PRIVATE
    lms_core Catch2::Catch2WithMain)
  enable_project_warnings(lms_tests)

  include(Catch)
  catch_discover_tests(lms_tests)

  add_test(NAME cli_help COMMAND lms --help)
  set_tests_properties(cli_help PROPERTIES
    PASS_REGULAR_EXPRESSION "Usage: .*--help")

  add_test(NAME cli_unknown_argument COMMAND lms --no-such-flag)
  set_tests_properties(cli_unknown_argument PROPERTIES WILL_FAIL TRUE)
endif()

# --- Tooling ----------------------------------------------------------------

set(FORMAT_SOURCES
  ${CMAKE_CURRENT_SOURCE_DIR}/src/book.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/book.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/library.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/library.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/lms_project.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/pagination.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/pagination.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/winz.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/winz.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_book.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_library.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_pagination.cpp)

find_program(CLANG_FORMAT_EXE NAMES clang-format
  HINTS /opt/homebrew/opt/llvm/bin)
if(CLANG_FORMAT_EXE)
  add_custom_target(format
    COMMAND ${CLANG_FORMAT_EXE} -i ${FORMAT_SOURCES}
    COMMENT "Formatting C++ sources")
  add_custom_target(format-check
    COMMAND ${CLANG_FORMAT_EXE} --dry-run --Werror ${FORMAT_SOURCES}
    COMMENT "Checking C++ formatting")
endif()

find_program(CLANG_TIDY_EXE NAMES clang-tidy
  HINTS /opt/homebrew/opt/llvm/bin)
if(CLANG_TIDY_EXE)
  add_custom_target(tidy
    COMMAND ${CLANG_TIDY_EXE} -p ${CMAKE_BINARY_DIR} --quiet
      ${CMAKE_CURRENT_SOURCE_DIR}/src/book.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/src/library.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/src/pagination.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/src/winz.cpp
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running clang-tidy"
    USES_TERMINAL)
endif()
