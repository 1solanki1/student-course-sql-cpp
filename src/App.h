#ifndef APP_H
#define APP_H

#include "Database.h"

#include <string>

class App {
public:
    explicit App(const std::string& databasePath);
    void run();

private:
    Database db_;

    void initializeDatabase();
    void showMainMenu();
    void showReportsMenu();

    void addStudent();
    void listStudents();
    void updateStudent();
    void deleteStudent();

    void addCourse();
    void listCourses();

    void enrollStudent();
    void searchStudents();
    void loadSampleData();

    void reportTopStudents();
    void reportCourseAverages();
    void reportStudentsByCourse();
    void reportPassFail();
    void reportEnrollmentCount();
};

#endif
