#pragma once

#include <string>

#include "Course.h"

// Extracts the ordering/hash key (courseNum) from a Course, so the generic
// BST<T,...> and HashTable<T,...> templates can operate on Course without
// either container hardcoding Course's field layout.
struct CourseKeyExtractor
{
    const std::string &operator()(const Course &course) const
    {
        return course.courseNum;
    }
};
