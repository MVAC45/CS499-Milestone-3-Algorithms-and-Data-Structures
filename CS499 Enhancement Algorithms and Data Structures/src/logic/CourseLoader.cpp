#include "CourseLoader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace CourseLoader
{
    std::vector<Course> loadCourses(const std::string &csvPath)
    {
        std::vector<Course> courses;
        std::ifstream file(csvPath);

        if (!file.is_open())
        {
            throw std::runtime_error("Failed to open file " + csvPath);
        }

        std::string line;
        std::getline(file, line); // header line

        while (std::getline(file, line))
        {
            std::stringstream ss(line);
            std::string token;
            Course course;

            std::getline(ss, course.courseNum, ',');
            std::getline(ss, course.courseName, ',');

            while (std::getline(ss, token, ','))
            {
                course.PreReqs.push_back(token);
            }

            courses.push_back(course);
        }

        return courses;
    }

    HashTable<Course, std::string, CourseKeyExtractor> loadCoursesToHashTable(const std::string &csvPath)
    {
        HashTable<Course, std::string, CourseKeyExtractor> courseTable;
        std::vector<Course> courses = loadCourses(csvPath);

        for (auto &course : courses)
        {
            courseTable.insert(course);
        }

        return courseTable;
    }

    CourseTree loadCoursesToTree(const std::string &csvPath)
    {
        CourseTree tree;
        std::vector<Course> courses = loadCourses(csvPath);

        for (auto &course : courses)
        {
            tree.insert(course);
        }

        return tree;
    }
}
