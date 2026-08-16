#pragma once

#include <optional>
#include <string>

#include "BST.h"
#include "Course.h"
#include "CourseKeyExtractor.h"

// Course-specific instantiation of the generic AVL BST<T>, keyed by
// courseNum. Keeps the exact interface the rest of the app already depends
// on (insert / getAllInOrder / findCourse) so CourseLoader and the GUI
// layer don't need to change.
class CourseTree : public BST<Course, std::string, CourseKeyExtractor>
{
public:
    std::optional<Course> findCourse(const std::string &courseNum) const
    {
        return find(courseNum);
    }
};
