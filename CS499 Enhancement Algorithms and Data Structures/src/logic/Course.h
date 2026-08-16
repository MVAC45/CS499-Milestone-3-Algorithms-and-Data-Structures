#pragma once

#include <string>
#include <vector>

// Course data (unchanged from the CS-300 console artifact).
struct Course
{
    std::string courseNum;
    std::string courseName;
    std::vector<std::string> PreReqs;

    Course() {}

    Course(std::string aCourseNum, std::string aCourseName)
    {
        courseNum = aCourseNum;
        courseName = aCourseName;
    }

    Course(std::string aCourseNum, std::string aCourseName, std::vector<std::string> prereqs)
    {
        courseNum = aCourseNum;
        courseName = aCourseName;
        PreReqs = prereqs;
    }
};
