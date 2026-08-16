cmake_minimum_required(VERSION 3.20)
project(CourseManager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_library(course_logic STATIC
    src/logic/Course.h
    src/logic/CourseKeyExtractor.h
    src/logic/BST.h
    src/logic/HashTable.h
    src/logic/CourseTree.h
    src/logic/CourseLoader.h
    src/logic/CourseLoader.cpp
)
target_include_directories(course_logic PUBLIC src/logic)

add_executable(CourseManager WIN32
    src/main.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
)
target_include_directories(CourseManager PRIVATE src/ui)
target_link_libraries(CourseManager PRIVATE course_logic Qt6::Widgets)

# Standalone console benchmark comparing vector / HashTable / AVL CourseTree.
# No Qt dependency — build and run this target directly to reproduce numbers.
add_executable(Benchmark
    src/bench/Benchmark.cpp
)
target_link_libraries(Benchmark PRIVATE course_logic)
