@echo off
setlocal

cd /d "%~dp0"

if not exist vendor\sqlite\sqlite3.c (
    echo SQLite files are missing.
    echo Download the SQLite amalgamation from https://www.sqlite.org/download.html
    echo Copy sqlite3.c and sqlite3.h into vendor\sqlite, then run this script again.
    exit /b 1
)

if not exist vendor\sqlite\sqlite3.h (
    echo SQLite files are missing.
    echo Download the SQLite amalgamation from https://www.sqlite.org/download.html
    echo Copy sqlite3.c and sqlite3.h into vendor\sqlite, then run this script again.
    exit /b 1
)

if not exist build mkdir build

gcc -D_WIN32_WINNT=0x0501 -c vendor\sqlite\sqlite3.c -Ivendor\sqlite -o build\sqlite3.o
if errorlevel 1 exit /b 1

g++ -D_WIN32_WINNT=0x0501 -std=c++11 -Wall -Wextra src\main.cpp src\App.cpp src\Database.cpp src\Utils.cpp build\sqlite3.o -Ivendor\sqlite -o build\student_course_manager.exe
if errorlevel 1 exit /b 1

echo Build complete: build\student_course_manager.exe
