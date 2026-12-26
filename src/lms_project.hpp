#ifndef LMS_PROJECT_HPP
#define LMS_PROJECT_HPP

class Book; // forward reference

#include <boost/archive/text_iarchive.hpp>
#include <boost/archive/text_oarchive.hpp>
#include <boost/serialization/string.hpp>
#include <boost/serialization/unordered_map.hpp>
#include <string>
#include <unordered_map>
#include <vector>

using umB = std::unordered_map<std::string, Book>;
using vBook = std::vector<Book>;
using vString = std::vector<std::string>;
using vvBook = std::vector<vBook>;
using ul = unsigned long;

#endif // LMS_PROJECT_HPP
