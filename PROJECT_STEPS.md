# Project Steps

Use this as a simple build log or explanation during interviews.

## 1. Define the Problem

The system manages students, courses, enrollments, marks, and academic reports.

## 2. Design the Database

The database has three main tables:

- `students`
- `courses`
- `enrollments`

The `enrollments` table connects students and courses using foreign keys.

## 3. Write the SQL Schema

The schema is in `sql/schema.sql`. It includes:

- Primary keys
- Unique constraints
- Foreign keys
- Check constraints
- Indexes
- A reporting view

## 4. Build the C++ Database Layer

`Database.h` and `Database.cpp` wrap the SQLite C API. This keeps raw SQLite
calls away from the main app logic.

Important concepts used:

- RAII for database and statement cleanup
- Prepared statements
- Error handling with exceptions

## 5. Build the Application Layer

`App.h` and `App.cpp` contain the menu and workflows:

- Add student
- Update student
- Delete student
- Add course
- Enroll student
- Search students
- Generate reports

## 6. Add Utility Functions

`Utils.h` and `Utils.cpp` handle input, validation, file reading, formatting,
and grade calculation.

## 7. Add Sample Data

`sql/seed.sql` inserts demo students, courses, and marks so the project can be
shown quickly.

## 8. Add Reporting Queries

`sql/report_queries.sql` contains the important SQL reports separately so
recruiters or interviewers can inspect them easily.

## 9. Build and Run

Build:

```powershell
.\build.ps1
```

Run:

```powershell
.\build\student_course_manager.exe
```

## 10. Explain the Project

Short explanation:

> This project is a C++ and SQLite based student course management system. It
> stores students, courses, enrollments, and marks in normalized SQL tables. The
> C++ app uses prepared statements for safe database operations and includes
> reports using joins, aggregation, grouping, and CASE expressions.
