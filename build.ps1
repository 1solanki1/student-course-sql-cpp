$ErrorActionPreference = "Stop"

$ProjectRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $ProjectRoot

if (!(Test-Path "vendor\sqlite\sqlite3.c") -or !(Test-Path "vendor\sqlite\sqlite3.h")) {
    Write-Host "SQLite files are missing."
    Write-Host "Download the SQLite amalgamation from https://www.sqlite.org/download.html"
    Write-Host "Copy sqlite3.c and sqlite3.h into vendor\sqlite, then run this script again."
    exit 1
}

if (!(Test-Path "build")) {
    New-Item -ItemType Directory -Path "build" | Out-Null
}

gcc -D_WIN32_WINNT=0x0501 -c vendor\sqlite\sqlite3.c -Ivendor\sqlite -o build\sqlite3.o
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

g++ -D_WIN32_WINNT=0x0501 -std=c++11 -Wall -Wextra src\main.cpp src\App.cpp src\Database.cpp src\Utils.cpp build\sqlite3.o -Ivendor\sqlite -o build\student_course_manager.exe
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

Write-Host "Build complete: build\student_course_manager.exe"
