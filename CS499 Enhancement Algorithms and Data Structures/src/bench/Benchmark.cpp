// Benchmark user for comparing vector, hashtable<Course> and the AVL
// CourseTree on insert/search cost as n grows.

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "Course.h"
#include "CourseKeyExtractor.h"
#include "CourseTree.h"
#include "HashTable.h"

namespace
{
    using Clock = std::chrono::high_resolution_clock;

    Course makeCourse(int index)
    {
        char buf[16];
        std::snprintf(buf, sizeof(buf), "CS%06d", index);
        return Course(buf, "Course " + std::to_string(index));
    }

    // Mirrors how a plain vector<Course> would actually be searched: it has
    // no index of its own, so a lookup is a linear scan.
    bool findInVector(const std::vector<Course> &courses, const std::string &key)
    {
        auto it = std::find_if(courses.begin(), courses.end(),
                                [&](const Course &c) { return c.courseNum == key; });
        return it != courses.end();
    }

    struct Timings
    {
        double vectorInsertMs = 0;
        double hashInsertMs = 0;
        double treeInsertMs = 0;
        double vectorSearchUs = 0;
        double hashSearchUs = 0;
        double treeSearchUs = 0;
    };

    // Builds n courses in sequential ascending courseNum order — the
    // worst case for an unbalanced BST (degenerates into a linked list)
    // and the realistic case of a CSV already sorted by course number.
    Timings runTrial(size_t n, std::mt19937 &rng)
    {
        Timings t;

        std::vector<Course> source;
        source.reserve(n);
        for (size_t i = 0; i < n; ++i)
        {
            source.push_back(makeCourse(static_cast<int>(i)));
        }

        std::vector<Course> vec;
        {
            auto start = Clock::now();
            for (const auto &c : source)
            {
                vec.push_back(c);
            }
            t.vectorInsertMs = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
        }

        HashTable<Course, std::string, CourseKeyExtractor> table;
        {
            auto start = Clock::now();
            for (const auto &c : source)
            {
                table.insert(c);
            }
            t.hashInsertMs = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
        }

        CourseTree tree;
        {
            auto start = Clock::now();
            for (const auto &c : source)
            {
                tree.insert(c);
            }
            t.treeInsertMs = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
        }

        // Fixed sample of existing keys so search timing is comparable
        // across structures and isn't skewed by miss-handling differences.
        size_t sampleCount = std::min<size_t>(n, 5000);
        std::uniform_int_distribution<size_t> dist(0, n - 1);
        std::vector<std::string> keys;
        keys.reserve(sampleCount);
        for (size_t i = 0; i < sampleCount; ++i)
        {
            keys.push_back(source[dist(rng)].courseNum);
        }

        // hits accumulates every search result so the optimizer can't prove
        // the loop is dead code and eliminate it.
        volatile std::size_t hits = 0;

        {
            auto start = Clock::now();
            for (const auto &key : keys)
            {
                hits += findInVector(vec, key) ? 1 : 0;
            }
            t.vectorSearchUs = std::chrono::duration<double, std::micro>(Clock::now() - start).count() / static_cast<double>(sampleCount);
        }

        {
            auto start = Clock::now();
            for (const auto &key : keys)
            {
                hits += table.find(key).has_value() ? 1 : 0;
            }
            t.hashSearchUs = std::chrono::duration<double, std::micro>(Clock::now() - start).count() / static_cast<double>(sampleCount);
        }

        {
            auto start = Clock::now();
            for (const auto &key : keys)
            {
                hits += tree.findCourse(key).has_value() ? 1 : 0;
            }
            t.treeSearchUs = std::chrono::duration<double, std::micro>(Clock::now() - start).count() / static_cast<double>(sampleCount);
        }

        if (hits == 0)
        {
            std::cerr << "warning: zero search hits recorded, results may be invalid\n";
        }

        return t;
    }

    void printRow(std::ostream &os, const std::string &label, double a, double b, double c)
    {
        os << std::left << std::setw(10) << label
           << std::right << std::setw(14) << a
           << std::setw(14) << b
           << std::setw(14) << c << "\n";
    }
}

int main()
{
    const std::vector<size_t> sizes = {100, 1000, 10000, 100000, 500000};
    std::mt19937 rng(42); // fixed seed: reproducible benchmark runs

    std::vector<Timings> results;
    results.reserve(sizes.size());
    for (size_t n : sizes)
    {
        results.push_back(runTrial(n, rng));
    }

    std::cout << std::fixed << std::setprecision(4);

    std::cout << "\nInsert time (ms), sequential ascending insertion order\n";
    std::cout << std::left << std::setw(10) << "n"
               << std::right << std::setw(14) << "Vector"
               << std::setw(14) << "HashTable"
               << std::setw(14) << "AVL Tree" << "\n";
    for (size_t i = 0; i < sizes.size(); ++i)
    {
        printRow(std::cout, std::to_string(sizes[i]),
                 results[i].vectorInsertMs, results[i].hashInsertMs, results[i].treeInsertMs);
    }

    std::cout << "\nAverage search time (us/op), sampled over min(n,5000) existing keys\n";
    std::cout << std::left << std::setw(10) << "n"
               << std::right << std::setw(14) << "Vector"
               << std::setw(14) << "HashTable"
               << std::setw(14) << "AVL Tree" << "\n";
    for (size_t i = 0; i < sizes.size(); ++i)
    {
        printRow(std::cout, std::to_string(sizes[i]),
                 results[i].vectorSearchUs, results[i].hashSearchUs, results[i].treeSearchUs);
    }

    std::cout << "\nTheoretical Big-O:\n"
                 "  Vector    : insert O(1) amortized  | search O(n)\n"
                 "  HashTable : insert O(1) average    | search O(1) average\n"
                 "  AVL Tree  : insert O(log n)        | search O(log n)\n";

    return 0;
}
