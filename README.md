# Student Course Management System using Java and SQLite

A resume-ready **Java console application** that uses SQLite and SQL to manage students, courses, enrollments, marks, grades, and academic reports.

## What This Project Shows

* Java console programming
* Object-oriented programming fundamentals
* SQLite database integration using JDBC
* SQL database design with primary keys and foreign keys
* Prepared statements for safe database operations
* Insert, select, and update operations
* Reporting queries using joins, grouping, aggregation, and `CASE`
* Input validation and error handling
* A clean command-line workflow suitable for a GitHub portfolio

## Features

* Add and list students
* Add and list courses
* Enroll students in courses
* Add or update marks and grades
* Automatic grade calculation
* Load sample data for a quick demo
* Generate reports:

  * Top students by average marks
  * Average marks per course
  * Pass/fail report
* Store data locally using SQLite

## Project Structure

```text
student-course-management-java/
│
├── src/
│   └── StudentCourseManagementSystem.java
│
├── sql/
│   ├── schema.sql
│   └── seed.sql
│
├── README.md
├── .gitignore
└── pom.xml
```

## Technologies Used

* **Java**
* **SQLite**
* **JDBC**
* **SQL**
* **Maven**

## Requirements

Before running the project, install:

* Java JDK 11 or newer
* Maven 3.8 or newer

Check your installation:

```powershell
java --version
mvn --version
```

## Step-by-Step Setup on Windows

### Step 1: Clone the Repository

```powershell
git clone https://github.com/your-username/student-course-management-java.git
```

Move into the project:

```powershell
cd student-course-management-java
```

### Step 2: Build the Project

Run:

```powershell
mvn clean package
```

Maven will download the SQLite JDBC dependency automatically and compile the Java application.

### Step 3: Run the Application

Run:

```powershell
mvn exec:java
```

The application will start in the console.

Alternatively, after building:

```powershell
java -cp "target/classes;path-to-sqlite-jdbc.jar" StudentCourseManagementSystem
```

Using Maven is recommended because it manages the JDBC dependency automatically.

## Step 4: Load Sample Data

Inside the application menu, choose:

```text
7. Load sample data
```

Then try:

```text
2. List students
4. List courses
6. Reports
```

## Application Menu

```text
============================================================
Student Course Management System
============================================================
1. Add student
2. List students
3. Add course
4. List courses
5. Enroll student / update marks
6. Reports
7. Load sample data
0. Exit
```

## Database

The application uses a local SQLite database:

```text
college.db
```

The database is created automatically when the application starts.

The SQL schema is stored in:

```text
sql/schema.sql
```

Sample data is stored in:

```text
sql/seed.sql
```

## Database Tables

### students

Stores student information.

| Column | Type    | Notes            |
| ------ | ------- | ---------------- |
| id     | INTEGER | Primary key      |
| name   | TEXT    | Required         |
| email  | TEXT    | Required, unique |
| phone  | TEXT    | Optional         |

### courses

Stores course information.

| Column  | Type    | Notes            |
| ------- | ------- | ---------------- |
| id      | INTEGER | Primary key      |
| code    | TEXT    | Required, unique |
| title   | TEXT    | Required         |
| credits | INTEGER | Course credits   |

### enrollments

Connects students with courses and stores their marks.

| Column     | Type    | Notes                 |
| ---------- | ------- | --------------------- |
| student_id | INTEGER | Foreign key           |
| course_id  | INTEGER | Foreign key           |
| marks      | REAL    | 0 to 100              |
| grade      | TEXT    | Calculated from marks |

## Grade System

The application automatically calculates grades based on marks:

|  Marks | Grade |
| -----: | :---- |
| 90–100 | A+    |
|  80–89 | A     |
|  70–79 | B     |
|  60–69 | C     |
|  50–59 | D     |
|  40–49 | E     |
|   0–39 | F     |

## Reports

The application provides three reports.

### 1. Top Students

Displays students ordered by their average marks.

### 2. Average Marks Per Course

Displays the average marks for every course.

### 3. Pass / Fail Report

Displays:

```text
Student | Course | Marks | Grade | Result
```

A mark of **40 or above** is considered a pass.

## Example Resume Bullet

**Student Course Management System using Java and SQLite**
Built a console-based academic management system using Java, JDBC, and SQLite, implementing student and course management, enrollments, automatic grade calculation, prepared statements, foreign-key constraints, input validation, and SQL-based performance reports.

## Skills to Mention

* Java
* Object-Oriented Programming
* JDBC
* SQL
* SQLite
* DBMS
* Database Design
* Prepared Statements
* Foreign Keys
* SQL Joins
* Aggregate Functions
* `GROUP BY`
* `ORDER BY`
* `CASE` Expressions
* Data Validation
* Exception Handling
* Maven
* Git & GitHub

## GitHub Notes

The generated SQLite database should **not** be uploaded to GitHub.

The `.gitignore` file excludes:

```text
*.db
*.sqlite
*.sqlite3
*.class
target/
.idea/
.vscode/
```

This keeps the repository clean and allows each user to create their own local database.

## Future Improvements

Possible future improvements include:

* Java Swing or JavaFX GUI
* Student search functionality
* Delete/update student functionality
* Delete/update course functionality
* Login system
* Admin and student roles
* GPA calculation
* Export reports to CSV
* REST API backend
* MySQL/PostgreSQL support
