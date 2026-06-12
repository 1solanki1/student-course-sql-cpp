#include "App.h"

#include "Utils.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {
    const int NAME_WIDTH = 22;
    const int EMAIL_WIDTH = 30;
    const int COURSE_WIDTH = 12;

    void printRowLine(int width) {
        for (int i = 0; i < width; ++i) {
            std::cout << "-";
        }
        std::cout << "\n";
    }

    std::string clip(const std::string& value, std::size_t width) {
        if (value.size() <= width) {
            return value;
        }
        if (width <= 3) {
            return value.substr(0, width);
        }
        return value.substr(0, width - 3) + "...";
    }
}

App::App(const std::string& databasePath)
    : db_(databasePath) {
    initializeDatabase();
}

void App::initializeDatabase() {
    db_.execute(Utils::readFile("sql/schema.sql"));
}

void App::run() {
    bool running = true;

    while (running) {
        showMainMenu();
        int choice = Utils::promptInt("Choose option: ", 0, 10);

        try {
            switch (choice) {
                case 1:
                    addStudent();
                    break;
                case 2:
                    listStudents();
                    break;
                case 3:
                    updateStudent();
                    break;
                case 4:
                    deleteStudent();
                    break;
                case 5:
                    addCourse();
                    break;
                case 6:
                    listCourses();
                    break;
                case 7:
                    enrollStudent();
                    break;
                case 8:
                    searchStudents();
                    break;
                case 9:
                    showReportsMenu();
                    break;
                case 10:
                    loadSampleData();
                    break;
                case 0:
                    running = false;
                    break;
            }
        } catch (const std::exception& error) {
            std::cout << "\nError: " << error.what() << "\n";
            Utils::pause();
        }
    }
}

void App::showMainMenu() {
    Utils::printHeader("Student Course Management System");
    std::cout << "1.  Add student\n";
    std::cout << "2.  List students\n";
    std::cout << "3.  Update student\n";
    std::cout << "4.  Delete student\n";
    std::cout << "5.  Add course\n";
    std::cout << "6.  List courses\n";
    std::cout << "7.  Enroll student / update marks\n";
    std::cout << "8.  Search students\n";
    std::cout << "9.  Reports\n";
    std::cout << "10. Load sample data\n";
    std::cout << "0.  Exit\n\n";
}

void App::addStudent() {
    Utils::printHeader("Add Student");

    std::string name = Utils::promptLine("Name: ", false);
    std::string email = Utils::promptLine("Email: ", false);
    std::string phone = Utils::promptLine("Phone (optional): ", true);

    Statement stmt = db_.prepare(
        "INSERT INTO students (name, email, phone) VALUES (?, ?, ?);"
    );
    stmt.bindText(1, name);
    stmt.bindText(2, email);
    if (phone.empty()) {
        stmt.bindNull(3);
    } else {
        stmt.bindText(3, phone);
    }
    stmt.execute();

    std::cout << "\nStudent created with ID " << db_.lastInsertId() << ".\n";
    Utils::pause();
}

void App::listStudents() {
    Utils::printHeader("Students");

    Statement stmt = db_.prepare(
        "SELECT id, name, email, COALESCE(phone, '-') "
        "FROM students ORDER BY name;"
    );

    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(NAME_WIDTH) << "Name"
              << std::setw(EMAIL_WIDTH) << "Email"
              << "Phone\n";
    printRowLine(76);

    bool found = false;
    while (stmt.step()) {
        found = true;
        std::cout << std::left
                  << std::setw(6) << stmt.columnInt(0)
                  << std::setw(NAME_WIDTH) << clip(stmt.columnText(1), NAME_WIDTH - 1)
                  << std::setw(EMAIL_WIDTH) << clip(stmt.columnText(2), EMAIL_WIDTH - 1)
                  << stmt.columnText(3) << "\n";
    }

    if (!found) {
        std::cout << "No students found.\n";
    }

    Utils::pause();
}

void App::updateStudent() {
    Utils::printHeader("Update Student");

    int id = Utils::promptInt("Student ID: ", 1, 1000000);
    std::string name = Utils::promptLine("New name: ", false);
    std::string email = Utils::promptLine("New email: ", false);
    std::string phone = Utils::promptLine("New phone (optional): ", true);

    Statement stmt = db_.prepare(
        "UPDATE students SET name = ?, email = ?, phone = ? WHERE id = ?;"
    );
    stmt.bindText(1, name);
    stmt.bindText(2, email);
    if (phone.empty()) {
        stmt.bindNull(3);
    } else {
        stmt.bindText(3, phone);
    }
    stmt.bindInt(4, id);
    stmt.execute();

    if (db_.changes() == 0) {
        std::cout << "\nNo student found with ID " << id << ".\n";
    } else {
        std::cout << "\nStudent updated.\n";
    }

    Utils::pause();
}

void App::deleteStudent() {
    Utils::printHeader("Delete Student");

    int id = Utils::promptInt("Student ID: ", 1, 1000000);
    if (!Utils::confirm("Delete this student and all enrollments")) {
        std::cout << "Delete cancelled.\n";
        Utils::pause();
        return;
    }

    Statement stmt = db_.prepare("DELETE FROM students WHERE id = ?;");
    stmt.bindInt(1, id);
    stmt.execute();

    if (db_.changes() == 0) {
        std::cout << "\nNo student found with ID " << id << ".\n";
    } else {
        std::cout << "\nStudent deleted.\n";
    }

    Utils::pause();
}

void App::addCourse() {
    Utils::printHeader("Add Course");

    std::string code = Utils::promptLine("Course code (example: CS101): ", false);
    std::string title = Utils::promptLine("Course title: ", false);
    int credits = Utils::promptInt("Credits: ", 1, 10);

    Statement stmt = db_.prepare(
        "INSERT INTO courses (code, title, credits) VALUES (?, ?, ?);"
    );
    stmt.bindText(1, code);
    stmt.bindText(2, title);
    stmt.bindInt(3, credits);
    stmt.execute();

    std::cout << "\nCourse created with ID " << db_.lastInsertId() << ".\n";
    Utils::pause();
}

void App::listCourses() {
    Utils::printHeader("Courses");

    Statement stmt = db_.prepare(
        "SELECT c.id, c.code, c.title, c.credits, COUNT(e.id) AS enrolled "
        "FROM courses c "
        "LEFT JOIN enrollments e ON e.course_id = c.id "
        "GROUP BY c.id, c.code, c.title, c.credits "
        "ORDER BY c.code;"
    );

    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(COURSE_WIDTH) << "Code"
              << std::setw(32) << "Title"
              << std::setw(10) << "Credits"
              << "Enrolled\n";
    printRowLine(74);

    bool found = false;
    while (stmt.step()) {
        found = true;
        std::cout << std::left
                  << std::setw(6) << stmt.columnInt(0)
                  << std::setw(COURSE_WIDTH) << stmt.columnText(1)
                  << std::setw(32) << clip(stmt.columnText(2), 31)
                  << std::setw(10) << stmt.columnInt(3)
                  << stmt.columnInt(4) << "\n";
    }

    if (!found) {
        std::cout << "No courses found.\n";
    }

    Utils::pause();
}

void App::enrollStudent() {
    Utils::printHeader("Enroll Student / Update Marks");

    int studentId = Utils::promptInt("Student ID: ", 1, 1000000);
    int courseId = Utils::promptInt("Course ID: ", 1, 1000000);
    double marks = Utils::promptDouble("Marks (0-100): ", 0.0, 100.0);
    std::string grade = Utils::gradeFromMarks(marks);

    Statement stmt = db_.prepare(
        "INSERT INTO enrollments (student_id, course_id, marks, grade) "
        "VALUES (?, ?, ?, ?) "
        "ON CONFLICT(student_id, course_id) DO UPDATE SET "
        "marks = excluded.marks, grade = excluded.grade;"
    );
    stmt.bindInt(1, studentId);
    stmt.bindInt(2, courseId);
    stmt.bindDouble(3, marks);
    stmt.bindText(4, grade);
    stmt.execute();

    std::cout << "\nEnrollment saved. Grade: " << grade << "\n";
    Utils::pause();
}

void App::searchStudents() {
    Utils::printHeader("Search Students");

    std::string keyword = Utils::promptLine("Search by name, email, or course code: ", false);
    std::string pattern = "%" + keyword + "%";

    Statement stmt = db_.prepare(
        "SELECT s.id, s.name, s.email, COALESCE(GROUP_CONCAT(c.code, ', '), '-') AS courses "
        "FROM students s "
        "LEFT JOIN enrollments e ON e.student_id = s.id "
        "LEFT JOIN courses c ON c.id = e.course_id "
        "WHERE s.name LIKE ? OR s.email LIKE ? OR c.code LIKE ? "
        "GROUP BY s.id, s.name, s.email "
        "ORDER BY s.name;"
    );
    stmt.bindText(1, pattern);
    stmt.bindText(2, pattern);
    stmt.bindText(3, pattern);

    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(NAME_WIDTH) << "Name"
              << std::setw(EMAIL_WIDTH) << "Email"
              << "Courses\n";
    printRowLine(84);

    bool found = false;
    while (stmt.step()) {
        found = true;
        std::cout << std::left
                  << std::setw(6) << stmt.columnInt(0)
                  << std::setw(NAME_WIDTH) << clip(stmt.columnText(1), NAME_WIDTH - 1)
                  << std::setw(EMAIL_WIDTH) << clip(stmt.columnText(2), EMAIL_WIDTH - 1)
                  << stmt.columnText(3) << "\n";
    }

    if (!found) {
        std::cout << "No matching students found.\n";
    }

    Utils::pause();
}

void App::loadSampleData() {
    Utils::printHeader("Load Sample Data");

    db_.execute(Utils::readFile("sql/seed.sql"));
    std::cout << "Sample students, courses, and enrollments loaded.\n";
    Utils::pause();
}

void App::showReportsMenu() {
    bool reporting = true;

    while (reporting) {
        Utils::printHeader("Reports");
        std::cout << "1. Top students by average marks\n";
        std::cout << "2. Average marks per course\n";
        std::cout << "3. Students in a course\n";
        std::cout << "4. Pass/fail list\n";
        std::cout << "5. Enrollment count per course\n";
        std::cout << "0. Back\n\n";

        int choice = Utils::promptInt("Choose report: ", 0, 5);
        switch (choice) {
            case 1:
                reportTopStudents();
                break;
            case 2:
                reportCourseAverages();
                break;
            case 3:
                reportStudentsByCourse();
                break;
            case 4:
                reportPassFail();
                break;
            case 5:
                reportEnrollmentCount();
                break;
            case 0:
                reporting = false;
                break;
        }
    }
}

void App::reportTopStudents() {
    Utils::printHeader("Top Students");

    int limit = Utils::promptInt("How many students? ", 1, 50);
    Statement stmt = db_.prepare(
        "SELECT s.id, s.name, ROUND(AVG(e.marks), 2) AS average_marks, COUNT(e.id) AS courses "
        "FROM students s "
        "JOIN enrollments e ON e.student_id = s.id "
        "GROUP BY s.id, s.name "
        "ORDER BY average_marks DESC, courses DESC "
        "LIMIT ?;"
    );
    stmt.bindInt(1, limit);

    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(NAME_WIDTH) << "Name"
              << std::setw(14) << "Average"
              << "Courses\n";
    printRowLine(52);

    bool found = false;
    while (stmt.step()) {
        found = true;
        std::cout << std::left
                  << std::setw(6) << stmt.columnInt(0)
                  << std::setw(NAME_WIDTH) << clip(stmt.columnText(1), NAME_WIDTH - 1)
                  << std::setw(14) << stmt.columnDouble(2)
                  << stmt.columnInt(3) << "\n";
    }

    if (!found) {
        std::cout << "No marks available yet.\n";
    }

    Utils::pause();
}

void App::reportCourseAverages() {
    Utils::printHeader("Average Marks Per Course");

    Statement stmt = db_.prepare(
        "SELECT c.code, c.title, COUNT(e.id) AS students, "
        "ROUND(AVG(e.marks), 2) AS average_marks, "
        "ROUND(MIN(e.marks), 2) AS lowest, ROUND(MAX(e.marks), 2) AS highest "
        "FROM courses c "
        "LEFT JOIN enrollments e ON e.course_id = c.id "
        "GROUP BY c.id, c.code, c.title "
        "ORDER BY c.code;"
    );

    std::cout << std::left
              << std::setw(COURSE_WIDTH) << "Code"
              << std::setw(30) << "Title"
              << std::setw(10) << "Students"
              << std::setw(10) << "Avg"
              << std::setw(10) << "Low"
              << "High\n";
    printRowLine(82);

    bool found = false;
    while (stmt.step()) {
        found = true;
        std::cout << std::left
                  << std::setw(COURSE_WIDTH) << stmt.columnText(0)
                  << std::setw(30) << clip(stmt.columnText(1), 29)
                  << std::setw(10) << stmt.columnInt(2)
                  << std::setw(10) << (stmt.columnIsNull(3) ? 0.0 : stmt.columnDouble(3))
                  << std::setw(10) << (stmt.columnIsNull(4) ? 0.0 : stmt.columnDouble(4))
                  << (stmt.columnIsNull(5) ? 0.0 : stmt.columnDouble(5)) << "\n";
    }

    if (!found) {
        std::cout << "No courses found.\n";
    }

    Utils::pause();
}

void App::reportStudentsByCourse() {
    Utils::printHeader("Students In Course");

    std::string code = Utils::promptLine("Course code: ", false);
    Statement stmt = db_.prepare(
        "SELECT s.id, s.name, s.email, e.marks, e.grade "
        "FROM students s "
        "JOIN enrollments e ON e.student_id = s.id "
        "JOIN courses c ON c.id = e.course_id "
        "WHERE c.code = ? "
        "ORDER BY s.name;"
    );
    stmt.bindText(1, code);

    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(NAME_WIDTH) << "Name"
              << std::setw(EMAIL_WIDTH) << "Email"
              << std::setw(10) << "Marks"
              << "Grade\n";
    printRowLine(86);

    bool found = false;
    while (stmt.step()) {
        found = true;
        std::cout << std::left
                  << std::setw(6) << stmt.columnInt(0)
                  << std::setw(NAME_WIDTH) << clip(stmt.columnText(1), NAME_WIDTH - 1)
                  << std::setw(EMAIL_WIDTH) << clip(stmt.columnText(2), EMAIL_WIDTH - 1)
                  << std::setw(10) << stmt.columnDouble(3)
                  << stmt.columnText(4) << "\n";
    }

    if (!found) {
        std::cout << "No students found for course code " << code << ".\n";
    }

    Utils::pause();
}

void App::reportPassFail() {
    Utils::printHeader("Pass / Fail List");

    double passMark = Utils::promptDouble("Pass mark: ", 0.0, 100.0);
    Statement stmt = db_.prepare(
        "SELECT s.name, c.code, e.marks, e.grade, "
        "CASE WHEN e.marks >= ? THEN 'PASS' ELSE 'FAIL' END AS result "
        "FROM enrollments e "
        "JOIN students s ON s.id = e.student_id "
        "JOIN courses c ON c.id = e.course_id "
        "ORDER BY result, s.name, c.code;"
    );
    stmt.bindDouble(1, passMark);

    std::cout << std::left
              << std::setw(NAME_WIDTH) << "Name"
              << std::setw(COURSE_WIDTH) << "Course"
              << std::setw(10) << "Marks"
              << std::setw(8) << "Grade"
              << "Result\n";
    printRowLine(64);

    bool found = false;
    while (stmt.step()) {
        found = true;
        std::cout << std::left
                  << std::setw(NAME_WIDTH) << clip(stmt.columnText(0), NAME_WIDTH - 1)
                  << std::setw(COURSE_WIDTH) << stmt.columnText(1)
                  << std::setw(10) << stmt.columnDouble(2)
                  << std::setw(8) << stmt.columnText(3)
                  << stmt.columnText(4) << "\n";
    }

    if (!found) {
        std::cout << "No enrollments found.\n";
    }

    Utils::pause();
}

void App::reportEnrollmentCount() {
    Utils::printHeader("Enrollment Count Per Course");

    Statement stmt = db_.prepare(
        "SELECT c.code, c.title, COUNT(e.id) AS enrolled "
        "FROM courses c "
        "LEFT JOIN enrollments e ON e.course_id = c.id "
        "GROUP BY c.id, c.code, c.title "
        "ORDER BY enrolled DESC, c.code;"
    );

    std::cout << std::left
              << std::setw(COURSE_WIDTH) << "Code"
              << std::setw(34) << "Title"
              << "Enrolled\n";
    printRowLine(56);

    bool found = false;
    while (stmt.step()) {
        found = true;
        std::cout << std::left
                  << std::setw(COURSE_WIDTH) << stmt.columnText(0)
                  << std::setw(34) << clip(stmt.columnText(1), 33)
                  << stmt.columnInt(2) << "\n";
    }

    if (!found) {
        std::cout << "No courses found.\n";
    }

    Utils::pause();
}
