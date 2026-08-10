```java
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Paths;
import java.sql.*;
import java.util.Scanner;

public class StudentCourseManagementSystem {

    private static final Scanner scanner = new Scanner(System.in);

    // =========================
    // Input Methods
    // =========================

    static String input(String label) {
        System.out.print(label);
        return scanner.nextLine();
    }

    static int inputInt(String label) {
        while (true) {
            try {
                return Integer.parseInt(input(label));
            } catch (NumberFormatException e) {
                System.out.println("Please enter a number.");
            }
        }
    }

    static double inputMarks(String label) {
        while (true) {
            try {
                double marks = Double.parseDouble(input(label));

                if (marks >= 0 && marks <= 100) {
                    return marks;
                }

                System.out.println("Marks must be from 0 to 100.");

            } catch (NumberFormatException e) {
                System.out.println("Please enter valid marks.");
            }
        }
    }

    static void pauseScreen() {
        System.out.print("\nPress Enter to continue...");
        scanner.nextLine();
    }

    static void title(String text) {
        System.out.println("\n============================================================");
        System.out.println(text);
        System.out.println("============================================================");
    }

    // =========================
    // File / SQL Methods
    // =========================

    static String readFile(String fileName) throws IOException {
        return Files.readString(Paths.get(fileName));
    }

    static void runSql(Connection connection, String sql)
            throws SQLException {

        try (Statement statement = connection.createStatement()) {
            statement.execute(sql);
        }
    }

    // =========================
    // Grade Calculation
    // =========================

    static String gradeFromMarks(double marks) {

        if (marks >= 90)
            return "A+";

        if (marks >= 80)
            return "A";

        if (marks >= 70)
            return "B";

        if (marks >= 60)
            return "C";

        if (marks >= 50)
            return "D";

        if (marks >= 40)
            return "E";

        return "F";
    }

    // =========================
    // Database Setup
    // =========================

    static void setupDatabase(Connection connection)
            throws SQLException, IOException {

        runSql(connection, "PRAGMA foreign_keys = ON;");

        runSql(connection, readFile("sql/schema.sql"));
    }

    // =========================
    // Load Sample Data
    // =========================

    static void loadSampleData(Connection connection)
            throws SQLException, IOException {

        title("Load Sample Data");

        runSql(connection, readFile("sql/seed.sql"));

        System.out.println(
                "Sample students, courses, and marks loaded."
        );

        pauseScreen();
    }

    // =========================
    // Add Student
    // =========================

    static void addStudent(Connection connection) {

        title("Add Student");

        String name = input("Name: ");
        String email = input("Email: ");
        String phone = input("Phone: ");

        String sql =
                "INSERT INTO students (name, email, phone) " +
                "VALUES (?, ?, ?)";

        try (PreparedStatement statement =
                     connection.prepareStatement(sql)) {

            statement.setString(1, name);
            statement.setString(2, email);
            statement.setString(3, phone);

            statement.executeUpdate();

            System.out.println("Student added successfully.");

        } catch (SQLException e) {

            System.out.println(
                    "Could not add student. Email may already exist."
            );
        }

        pauseScreen();
    }

    // =========================
    // Add Course
    // =========================

    static void addCourse(Connection connection) {

        title("Add Course");

        String code = input("Course code: ");
        String courseName = input("Course name: ");
        int credits = inputInt("Credits: ");

        String sql =
                "INSERT INTO courses (code, title, credits) " +
                "VALUES (?, ?, ?)";

        try (PreparedStatement statement =
                     connection.prepareStatement(sql)) {

            statement.setString(1, code);
            statement.setString(2, courseName);
            statement.setInt(3, credits);

            statement.executeUpdate();

            System.out.println("Course added successfully.");

        } catch (SQLException e) {

            System.out.println(
                    "Could not add course. Course code may already exist."
            );
        }

        pauseScreen();
    }

    // =========================
    // Enroll Student / Update Marks
    // =========================

    static void enrollStudent(Connection connection) {

        title("Enroll Student / Update Marks");

        int studentId = inputInt("Student ID: ");
        int courseId = inputInt("Course ID: ");
        double marks = inputMarks("Marks: ");

        String grade = gradeFromMarks(marks);

        String sql =
                "INSERT INTO enrollments " +
                "(student_id, course_id, marks, grade) " +
                "VALUES (?, ?, ?, ?) " +
                "ON CONFLICT(student_id, course_id) " +
                "DO UPDATE SET " +
                "marks = excluded.marks, " +
                "grade = excluded.grade";

        try (PreparedStatement statement =
                     connection.prepareStatement(sql)) {

            statement.setInt(1, studentId);
            statement.setInt(2, courseId);
            statement.setDouble(3, marks);
            statement.setString(4, grade);

            statement.executeUpdate();

            System.out.println(
                    "Enrollment saved. Grade: " + grade
            );

        } catch (SQLException e) {

            System.out.println(
                    "Could not enroll student. " +
                    "Check student ID and course ID."
            );
        }

        pauseScreen();
    }

    // =========================
    // List Students
    // =========================

    static void listStudents(Connection connection) {

        title("Students");

        String sql =
                "SELECT id, name, email, phone " +
                "FROM students ORDER BY id";

        try (PreparedStatement statement =
                     connection.prepareStatement(sql);
             ResultSet result = statement.executeQuery()) {

            System.out.println("ID | Name | Email | Phone");
            System.out.println("-----------------------------------------------");

            while (result.next()) {

                System.out.println(
                        result.getInt("id") + " | " +
                        result.getString("name") + " | " +
                        result.getString("email") + " | " +
                        result.getString("phone")
                );
            }

        } catch (SQLException e) {

            System.out.println(
                    "Could not retrieve students: "
                            + e.getMessage()
            );
        }

        pauseScreen();
    }

    // =========================
    // List Courses
    // =========================

    static void listCourses(Connection connection) {

        title("Courses");

        String sql =
                "SELECT id, code, title, credits " +
                "FROM courses ORDER BY id";

        try (PreparedStatement statement =
                     connection.prepareStatement(sql);
             ResultSet result = statement.executeQuery()) {

            System.out.println("ID | Code | Title | Credits");
            System.out.println("-----------------------------------------------");

            while (result.next()) {

                System.out.println(
                        result.getInt("id") + " | " +
                        result.getString("code") + " | " +
                        result.getString("title") + " | " +
                        result.getInt("credits")
                );
            }

        } catch (SQLException e) {

            System.out.println(
                    "Could not retrieve courses: "
                            + e.getMessage()
            );
        }

        pauseScreen();
    }

    // =========================
    // Top Students Report
    // =========================

    static void topStudentsReport(Connection connection) {

        title("Top Students Report");

        String sql =
                "SELECT s.name, ROUND(AVG(e.marks), 2) " +
                "FROM students s " +
                "JOIN enrollments e " +
                "ON s.id = e.student_id " +
                "GROUP BY s.id, s.name " +
                "ORDER BY AVG(e.marks) DESC";

        try (PreparedStatement statement =
                     connection.prepareStatement(sql);
             ResultSet result = statement.executeQuery()) {

            System.out.println("Student | Average Marks");
            System.out.println("-----------------------------------------------");

            while (result.next()) {

                System.out.println(
                        result.getString(1) +
                        " | " +
                        result.getDouble(2)
                );
            }

        } catch (SQLException e) {

            System.out.println(
                    "Could not generate report: "
                            + e.getMessage()
            );
        }

        pauseScreen();
    }

    // =========================
    // Course Average Report
    // =========================

    static void courseAverageReport(Connection connection) {

        title("Average Marks Per Course");

        String sql =
                "SELECT c.code, c.title, " +
                "ROUND(AVG(e.marks), 2) " +
                "FROM courses c " +
                "LEFT JOIN enrollments e " +
                "ON c.id = e.course_id " +
                "GROUP BY c.id, c.code, c.title " +
                "ORDER BY c.code";

        try (PreparedStatement statement =
                     connection.prepareStatement(sql);
             ResultSet result = statement.executeQuery()) {

            System.out.println(
                    "Code | Course | Average Marks"
            );

            System.out.println(
                    "-----------------------------------------------"
            );

            while (result.next()) {

                System.out.print(
                        result.getString(1) + " | "
                );

                System.out.print(
                        result.getString(2) + " | "
                );

                if (result.getObject(3) == null) {

                    System.out.println("No marks yet");

                } else {

                    System.out.println(
                            result.getDouble(3)
                    );
                }
            }

        } catch (SQLException e) {

            System.out.println(
                    "Could not generate report: "
                            + e.getMessage()
            );
        }

        pauseScreen();
    }

    // =========================
    // Pass / Fail Report
    // =========================

    static void passFailReport(Connection connection) {

        title("Pass / Fail Report");

        String sql =
                "SELECT s.name, c.code, e.marks, e.grade, " +
                "CASE WHEN e.marks >= 40 " +
                "THEN 'PASS' ELSE 'FAIL' END " +
                "FROM enrollments e " +
                "JOIN students s " +
                "ON s.id = e.student_id " +
                "JOIN courses c " +
                "ON c.id = e.course_id " +
                "ORDER BY s.name";

        try (PreparedStatement statement =
                     connection.prepareStatement(sql);
             ResultSet result = statement.executeQuery()) {

            System.out.println(
                    "Student | Course | Marks | Grade | Result"
            );

            System.out.println(
                    "-----------------------------------------------"
            );

            while (result.next()) {

                System.out.println(
                        result.getString(1) + " | " +
                        result.getString(2) + " | " +
                        result.getDouble(3) + " | " +
                        result.getString(4) + " | " +
                        result.getString(5)
                );
            }

        } catch (SQLException e) {

            System.out.println(
                    "Could not generate report: "
                            + e.getMessage()
            );
        }

        pauseScreen();
    }

    // =========================
    // Reports Menu
    // =========================

    static void showReports(Connection connection) {

        while (true) {

            title("Reports");

            System.out.println("1. Top students");
            System.out.println("2. Average marks per course");
            System.out.println("3. Pass / fail report");
            System.out.println("0. Back");

            int choice = inputInt("Choose: ");

            if (choice == 1) {

                topStudentsReport(connection);

            } else if (choice == 2) {

                courseAverageReport(connection);

            } else if (choice == 3) {

                passFailReport(connection);

            } else if (choice == 0) {

                return;

            } else {

                System.out.println("Invalid choice.");
            }
        }
    }

    // =========================
    // Main Menu
    // =========================

    static void showMenu() {

        title("Student Course Management System");

        System.out.println("1. Add student");
        System.out.println("2. List students");
        System.out.println("3. Add course");
        System.out.println("4. List courses");
        System.out.println("5. Enroll student / update marks");
        System.out.println("6. Reports");
        System.out.println("7. Load sample data");
        System.out.println("0. Exit");
    }

    // =========================
    // Main
    // =========================

    public static void main(String[] args) {

        String databaseUrl = "jdbc:sqlite:college.db";

        try (Connection connection =
                     DriverManager.getConnection(databaseUrl)) {

            setupDatabase(connection);

            while (true) {

                showMenu();

                int choice = inputInt("Choose: ");

                if (choice == 1) {

                    addStudent(connection);

                } else if (choice == 2) {

                    listStudents(connection);

                } else if (choice == 3) {

                    addCourse(connection);

                } else if (choice == 4) {

                    listCourses(connection);

                } else if (choice == 5) {

                    enrollStudent(connection);

                } else if (choice == 6) {

                    showReports(connection);

                } else if (choice == 7) {

                    loadSampleData(connection);

                } else if (choice == 0) {

                    break;

                } else {

                    System.out.println("Invalid choice.");
                }
            }

        } catch (Exception e) {

            System.out.println(
                    "Error: " + e.getMessage()
            );
        }

        System.out.println("Goodbye.");
        scanner.close();
    }
}
```
