# Student Course Management System

A console-based **Java, JDBC, and SQL** project for managing students, courses, enrollments, marks, grades, and academic reports.

## Resume Title

```text
Student Course Management System — Java, JDBC, SQL
```

## Resume Bullet

```text
Developed a Student Course Management System using Java, JDBC, and SQL to manage students, courses, enrollments, and academic records through CRUD operations.
```

## Features

- Add, view, update, and delete students
- Add, view, update, and delete courses
- Enroll students in courses
- Add or update student marks
- Delete enrollments
- Automatically calculate grades from marks
- Load sample data
- Generate reports:
  - Top students by average marks
  - Average marks per course
  - Pass/fail report

## Technologies Used

- Java
- JDBC
- SQL
- SQLite
- Maven

## Project Structure

```text
student-course-sql-cpp/
  src/
    StudentCourseManagementSystem.java
  sql/
    schema.sql
    seed.sql
    report_queries.sql
  pom.xml
  README.md
  .gitignore
```

## Requirements

Install:

- Java JDK 11 or newer
- Maven

Check installation:

```powershell
java --version
mvn --version
```

## How To Run

Open PowerShell in the project folder.

Build the project:

```powershell
mvn clean package
```

Run the project:

```powershell
mvn exec:java
```

The app creates this local database file automatically:

```text
college.db
```

## App Menu

```text
1.  Add student
2.  List students
3.  Update student
4.  Delete student
5.  Add course
6.  List courses
7.  Update course
8.  Delete course
9.  Enroll student / update marks
10. Delete enrollment
11. Reports
12. Load sample data
0.  Exit
```

## Database Tables

### students

Stores student details.

| Column | Meaning |
| --- | --- |
| id | Student ID |
| name | Student name |
| email | Student email |
| phone | Student phone number |

### courses

Stores course details.

| Column | Meaning |
| --- | --- |
| id | Course ID |
| code | Course code |
| title | Course name |
| credits | Course credits |

### enrollments

Connects students with courses.

| Column | Meaning |
| --- | --- |
| student_id | Student ID |
| course_id | Course ID |
| marks | Student marks |
| grade | Grade calculated from marks |

## Important SQL Concepts Used

- `CREATE TABLE`
- `INSERT`
- `SELECT`
- `UPDATE`
- `DELETE`
- `JOIN`
- `GROUP BY`
- `ORDER BY`
- `CASE`
- Primary keys
- Foreign keys
- Prepared statements

## Simple Interview Explanation

> This is a Java console application connected to an SQLite database using JDBC. It manages students, courses, and enrollments. I used SQL tables to store the data and JDBC prepared statements to perform CRUD operations safely. I also created reports using SQL joins and aggregate functions.
