cmake_minimum_required(VERSION 3.10)

project(StudentCourseManagerSqlCpp LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(student_course_manager
    src/main.cpp
    src/App.cpp
    src/Database.cpp
    src/Utils.cpp
    vendor/sqlite/sqlite3.c
)

target_include_directories(student_course_manager PRIVATE
    vendor/sqlite
)
