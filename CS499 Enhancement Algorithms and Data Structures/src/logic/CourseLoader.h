#pragma once

#include <string>
#include <vector>

#include "Course.h"
#include "CourseKeyExtractor.h"
#include "CourseTree.h"
#include "HashTable.h"

// CSV loading, unchanged from the console artifact aside from being
// declared in a header so both the logic layer and the GUI can share it.
// Throws std::runtime_error if the file cannot be opened.
namespace CourseLoader
{
    std::vector<Course> loadCourses(const std::string &csvPath);

    HashTable<Course, std::string, CourseKeyExtractor> loadCoursesToHashTable(const std::string &csvPath);

    CourseTree loadCoursesToTree(const std::string &csvPath);
}
