#include "sqlite3.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

string input(const string& label) {
    cout << label;
    string value;
    getline(cin, value);
    return value;
}

int inputInt(const string& label) {
    while (true) {
        string value = input(label);
        stringstream stream(value);
        int number;

        if (stream >> number) {
            return number;
        }

        cout << "Please enter a number.\n";
    }
}

double inputMarks(const string& label) {
    while (true) {
        string value = input(label);
        stringstream stream(value);
        double marks;

        if (stream >> marks && marks >= 0 && marks <= 100) {
            return marks;
        }

        cout << "Marks must be from 0 to 100.\n";
    }
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    string temp;
    getline(cin, temp);
}

void title(const string& text) {
    cout << "\n============================================================\n";
    cout << text << "\n";
    cout << "============================================================\n";
}

string readFile(const string& fileName) {
    ifstream file(fileName.c_str());
    if (!file) {
        throw runtime_error("Could not open file: " + fileName);
    }

    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

void runSql(sqlite3* db, const string& sql) {
    char* error = NULL;

    if (sqlite3_exec(db, sql.c_str(), NULL, NULL, &error) != SQLITE_OK) {
        string message = error ? error : "SQL error";
        sqlite3_free(error);
        throw runtime_error(message);
    }
}

string gradeFromMarks(double marks) {
    if (marks >= 90) return "A+";
    if (marks >= 80) return "A";
    if (marks >= 70) return "B";
    if (marks >= 60) return "C";
    if (marks >= 50) return "D";
    if (marks >= 40) return "E";
    return "F";
}

void setupDatabase(sqlite3* db) {
    runSql(db, "PRAGMA foreign_keys = ON;");
    runSql(db, readFile("sql/schema.sql"));
}

void loadSampleData(sqlite3* db) {
    title("Load Sample Data");
    runSql(db, readFile("sql/seed.sql"));
    cout << "Sample students, courses, and marks loaded.\n";
    pauseScreen();
}

void addStudent(sqlite3* db) {
    title("Add Student");

    string name = input("Name: ");
    string email = input("Email: ");
    string phone = input("Phone: ");

    sqlite3_stmt* stmt;
    string sql = "INSERT INTO students (name, email, phone) VALUES (?, ?, ?);";

    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, email.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, phone.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Student added successfully.\n";
    } else {
        cout << "Could not add student. Email may already exist.\n";
    }

    sqlite3_finalize(stmt);
    pauseScreen();
}

void addCourse(sqlite3* db) {
    title("Add Course");

    string code = input("Course code: ");
    string courseName = input("Course name: ");
    int credits = inputInt("Credits: ");

    sqlite3_stmt* stmt;
    string sql = "INSERT INTO courses (code, title, credits) VALUES (?, ?, ?);";

    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, code.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, courseName.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, credits);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Course added successfully.\n";
    } else {
        cout << "Could not add course. Course code may already exist.\n";
    }

    sqlite3_finalize(stmt);
    pauseScreen();
}

void enrollStudent(sqlite3* db) {
    title("Enroll Student / Update Marks");

    int studentId = inputInt("Student ID: ");
    int courseId = inputInt("Course ID: ");
    double marks = inputMarks("Marks: ");
    string grade = gradeFromMarks(marks);

    sqlite3_stmt* stmt;
    string sql =
        "INSERT INTO enrollments (student_id, course_id, marks, grade) "
        "VALUES (?, ?, ?, ?) "
        "ON CONFLICT(student_id, course_id) DO UPDATE SET "
        "marks = excluded.marks, grade = excluded.grade;";

    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, studentId);
    sqlite3_bind_int(stmt, 2, courseId);
    sqlite3_bind_double(stmt, 3, marks);
    sqlite3_bind_text(stmt, 4, grade.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Enrollment saved. Grade: " << grade << "\n";
    } else {
        cout << "Could not enroll student. Check student ID and course ID.\n";
    }

    sqlite3_finalize(stmt);
    pauseScreen();
}

void listStudents(sqlite3* db) {
    title("Students");

    sqlite3_stmt* stmt;
    string sql = "SELECT id, name, email, phone FROM students ORDER BY id;";

    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL);

    cout << "ID | Name | Email | Phone\n";
    cout << "-----------------------------------------------\n";

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        cout << sqlite3_column_int(stmt, 0) << " | ";
        cout << sqlite3_column_text(stmt, 1) << " | ";
        cout << sqlite3_column_text(stmt, 2) << " | ";
        cout << sqlite3_column_text(stmt, 3) << "\n";
    }

    sqlite3_finalize(stmt);
    pauseScreen();
}

void listCourses(sqlite3* db) {
    title("Courses");

    sqlite3_stmt* stmt;
    string sql = "SELECT id, code, title, credits FROM courses ORDER BY id;";

    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL);

    cout << "ID | Code | Title | Credits\n";
    cout << "-----------------------------------------------\n";

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        cout << sqlite3_column_int(stmt, 0) << " | ";
        cout << sqlite3_column_text(stmt, 1) << " | ";
        cout << sqlite3_column_text(stmt, 2) << " | ";
        cout << sqlite3_column_int(stmt, 3) << "\n";
    }

    sqlite3_finalize(stmt);
    pauseScreen();
}

void topStudentsReport(sqlite3* db) {
    title("Top Students Report");

    sqlite3_stmt* stmt;
    string sql =
        "SELECT s.name, ROUND(AVG(e.marks), 2) "
        "FROM students s "
        "JOIN enrollments e ON s.id = e.student_id "
        "GROUP BY s.id, s.name "
        "ORDER BY AVG(e.marks) DESC;";

    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL);

    cout << "Student | Average Marks\n";
    cout << "-----------------------------------------------\n";

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        cout << sqlite3_column_text(stmt, 0) << " | ";
        cout << sqlite3_column_double(stmt, 1) << "\n";
    }

    sqlite3_finalize(stmt);
    pauseScreen();
}

void courseAverageReport(sqlite3* db) {
    title("Average Marks Per Course");

    sqlite3_stmt* stmt;
    string sql =
        "SELECT c.code, c.title, ROUND(AVG(e.marks), 2) "
        "FROM courses c "
        "LEFT JOIN enrollments e ON c.id = e.course_id "
        "GROUP BY c.id, c.code, c.title "
        "ORDER BY c.code;";

    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL);

    cout << "Code | Course | Average Marks\n";
    cout << "-----------------------------------------------\n";

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        cout << sqlite3_column_text(stmt, 0) << " | ";
        cout << sqlite3_column_text(stmt, 1) << " | ";

        if (sqlite3_column_type(stmt, 2) == SQLITE_NULL) {
            cout << "No marks yet\n";
        } else {
            cout << sqlite3_column_double(stmt, 2) << "\n";
        }
    }

    sqlite3_finalize(stmt);
    pauseScreen();
}

void passFailReport(sqlite3* db) {
    title("Pass / Fail Report");

    sqlite3_stmt* stmt;
    string sql =
        "SELECT s.name, c.code, e.marks, e.grade, "
        "CASE WHEN e.marks >= 40 THEN 'PASS' ELSE 'FAIL' END "
        "FROM enrollments e "
        "JOIN students s ON s.id = e.student_id "
        "JOIN courses c ON c.id = e.course_id "
        "ORDER BY s.name;";

    sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL);

    cout << "Student | Course | Marks | Grade | Result\n";
    cout << "-----------------------------------------------\n";

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        cout << sqlite3_column_text(stmt, 0) << " | ";
        cout << sqlite3_column_text(stmt, 1) << " | ";
        cout << sqlite3_column_double(stmt, 2) << " | ";
        cout << sqlite3_column_text(stmt, 3) << " | ";
        cout << sqlite3_column_text(stmt, 4) << "\n";
    }

    sqlite3_finalize(stmt);
    pauseScreen();
}

void showReports(sqlite3* db) {
    while (true) {
        title("Reports");
        cout << "1. Top students\n";
        cout << "2. Average marks per course\n";
        cout << "3. Pass / fail report\n";
        cout << "0. Back\n";

        int choice = inputInt("Choose: ");

        if (choice == 1) topStudentsReport(db);
        else if (choice == 2) courseAverageReport(db);
        else if (choice == 3) passFailReport(db);
        else if (choice == 0) return;
        else cout << "Invalid choice.\n";
    }
}

void showMenu() {
    title("Student Course Management System");
    cout << "1. Add student\n";
    cout << "2. List students\n";
    cout << "3. Add course\n";
    cout << "4. List courses\n";
    cout << "5. Enroll student / update marks\n";
    cout << "6. Reports\n";
    cout << "7. Load sample data\n";
    cout << "0. Exit\n";
}

int main() {
    sqlite3* db;

    if (sqlite3_open("college.db", &db) != SQLITE_OK) {
        cout << "Could not open database.\n";
        return 1;
    }

    try {
        setupDatabase(db);

        while (true) {
            showMenu();
            int choice = inputInt("Choose: ");

            if (choice == 1) addStudent(db);
            else if (choice == 2) listStudents(db);
            else if (choice == 3) addCourse(db);
            else if (choice == 4) listCourses(db);
            else if (choice == 5) enrollStudent(db);
            else if (choice == 6) showReports(db);
            else if (choice == 7) loadSampleData(db);
            else if (choice == 0) break;
            else cout << "Invalid choice.\n";
        }
    } catch (const exception& error) {
        cout << "Error: " << error.what() << "\n";
        sqlite3_close(db);
        return 1;
    }

    sqlite3_close(db);
    cout << "Goodbye.\n";
    return 0;
}
