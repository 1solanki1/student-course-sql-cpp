import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Paths;
import java.sql.Connection;
import java.sql.DriverManager;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Statement;
import java.util.Scanner;

public class StudentCourseManagementSystem {
    private static final Scanner scanner = new Scanner(System.in);
    private static final String DB_URL = "jdbc:sqlite:college.db";

    public static void main(String[] args) {
        try (Connection connection = DriverManager.getConnection(DB_URL)) {
            setupDatabase(connection);

            while (true) {
                showMenu();
                int choice = inputInt("Choose: ");

                if (choice == 1) addStudent(connection);
                else if (choice == 2) listStudents(connection);
                else if (choice == 3) updateStudent(connection);
                else if (choice == 4) deleteStudent(connection);
                else if (choice == 5) addCourse(connection);
                else if (choice == 6) listCourses(connection);
                else if (choice == 7) updateCourse(connection);
                else if (choice == 8) deleteCourse(connection);
                else if (choice == 9) enrollOrUpdateMarks(connection);
                else if (choice == 10) deleteEnrollment(connection);
                else if (choice == 11) showReports(connection);
                else if (choice == 12) loadSampleData(connection);
                else if (choice == 0) break;
                else System.out.println("Invalid choice.");
            }
        } catch (Exception error) {
            System.out.println("Error: " + error.getMessage());
        }

        System.out.println("Goodbye.");
        scanner.close();
    }

    static void showMenu() {
        title("Student Course Management System");
        System.out.println("1.  Add student");
        System.out.println("2.  List students");
        System.out.println("3.  Update student");
        System.out.println("4.  Delete student");
        System.out.println("5.  Add course");
        System.out.println("6.  List courses");
        System.out.println("7.  Update course");
        System.out.println("8.  Delete course");
        System.out.println("9.  Enroll student / update marks");
        System.out.println("10. Delete enrollment");
        System.out.println("11. Reports");
        System.out.println("12. Load sample data");
        System.out.println("0.  Exit");
    }

    static void setupDatabase(Connection connection) throws SQLException, IOException {
        runSql(connection, "PRAGMA foreign_keys = ON");
        runScript(connection, "sql/schema.sql");
    }

    static void runScript(Connection connection, String fileName) throws SQLException, IOException {
        String script = Files.readString(Paths.get(fileName));
        String[] statements = script.split(";");

        for (String sql : statements) {
            String trimmedSql = sql.trim();
            if (!trimmedSql.isEmpty()) {
                runSql(connection, trimmedSql);
            }
        }
    }

    static void runSql(Connection connection, String sql) throws SQLException {
        try (Statement statement = connection.createStatement()) {
            statement.execute(sql);
        }
    }

    static void addStudent(Connection connection) {
        title("Add Student");

        String name = input("Name: ");
        String email = input("Email: ");
        String phone = input("Phone: ");

        String sql = "INSERT INTO students (name, email, phone) VALUES (?, ?, ?)";

        try (PreparedStatement statement = connection.prepareStatement(sql)) {
            statement.setString(1, name);
            statement.setString(2, email);
            statement.setString(3, phone);
            statement.executeUpdate();
            System.out.println("Student added successfully.");
        } catch (SQLException error) {
            System.out.println("Could not add student. Email may already exist.");
        }

        pauseScreen();
    }

    static void listStudents(Connection connection) {
        title("Students");

        String sql = "SELECT id, name, email, phone FROM students ORDER BY id";

        try (PreparedStatement statement = connection.prepareStatement(sql);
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
        } catch (SQLException error) {
            System.out.println("Could not retrieve students: " + error.getMessage());
        }

        pauseScreen();
    }

    static void updateStudent(Connection connection) {
        title("Update Student");

        int id = inputInt("Student ID: ");
        String name = input("New name: ");
        String email = input("New email: ");
        String phone = input("New phone: ");

        String sql = "UPDATE students SET name = ?, email = ?, phone = ? WHERE id = ?";

        try (PreparedStatement statement = connection.prepareStatement(sql)) {
            statement.setString(1, name);
            statement.setString(2, email);
            statement.setString(3, phone);
            statement.setInt(4, id);

            int rows = statement.executeUpdate();
            System.out.println(rows > 0 ? "Student updated." : "Student not found.");
        } catch (SQLException error) {
            System.out.println("Could not update student: " + error.getMessage());
        }

        pauseScreen();
    }

    static void deleteStudent(Connection connection) {
        title("Delete Student");

        int id = inputInt("Student ID: ");
        String sql = "DELETE FROM students WHERE id = ?";

        try (PreparedStatement statement = connection.prepareStatement(sql)) {
            statement.setInt(1, id);
            int rows = statement.executeUpdate();
            System.out.println(rows > 0 ? "Student deleted." : "Student not found.");
        } catch (SQLException error) {
            System.out.println("Could not delete student: " + error.getMessage());
        }

        pauseScreen();
    }

    static void addCourse(Connection connection) {
        title("Add Course");

        String code = input("Course code: ");
        String title = input("Course title: ");
        int credits = inputInt("Credits: ");

        String sql = "INSERT INTO courses (code, title, credits) VALUES (?, ?, ?)";

        try (PreparedStatement statement = connection.prepareStatement(sql)) {
            statement.setString(1, code);
            statement.setString(2, title);
            statement.setInt(3, credits);
            statement.executeUpdate();
            System.out.println("Course added successfully.");
        } catch (SQLException error) {
            System.out.println("Could not add course. Course code may already exist.");
        }

        pauseScreen();
    }

    static void listCourses(Connection connection) {
        title("Courses");

        String sql = "SELECT id, code, title, credits FROM courses ORDER BY id";

        try (PreparedStatement statement = connection.prepareStatement(sql);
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
        } catch (SQLException error) {
            System.out.println("Could not retrieve courses: " + error.getMessage());
        }

        pauseScreen();
    }

    static void updateCourse(Connection connection) {
        title("Update Course");

        int id = inputInt("Course ID: ");
        String code = input("New course code: ");
        String title = input("New course title: ");
        int credits = inputInt("New credits: ");

        String sql = "UPDATE courses SET code = ?, title = ?, credits = ? WHERE id = ?";

        try (PreparedStatement statement = connection.prepareStatement(sql)) {
            statement.setString(1, code);
            statement.setString(2, title);
            statement.setInt(3, credits);
            statement.setInt(4, id);

            int rows = statement.executeUpdate();
            System.out.println(rows > 0 ? "Course updated." : "Course not found.");
        } catch (SQLException error) {
            System.out.println("Could not update course: " + error.getMessage());
        }

        pauseScreen();
    }

    static void deleteCourse(Connection connection) {
        title("Delete Course");

        int id = inputInt("Course ID: ");
        String sql = "DELETE FROM courses WHERE id = ?";

        try (PreparedStatement statement = connection.prepareStatement(sql)) {
            statement.setInt(1, id);
            int rows = statement.executeUpdate();
            System.out.println(rows > 0 ? "Course deleted." : "Course not found.");
        } catch (SQLException error) {
            System.out.println("Could not delete course: " + error.getMessage());
        }

        pauseScreen();
    }

    static void enrollOrUpdateMarks(Connection connection) {
        title("Enroll Student / Update Marks");

        int studentId = inputInt("Student ID: ");
        int courseId = inputInt("Course ID: ");
        double marks = inputMarks("Marks: ");
        String grade = gradeFromMarks(marks);

        String sql =
                "INSERT INTO enrollments (student_id, course_id, marks, grade) " +
                "VALUES (?, ?, ?, ?) " +
                "ON CONFLICT(student_id, course_id) DO UPDATE SET " +
                "marks = excluded.marks, grade = excluded.grade";

        try (PreparedStatement statement = connection.prepareStatement(sql)) {
            statement.setInt(1, studentId);
            statement.setInt(2, courseId);
            statement.setDouble(3, marks);
            statement.setString(4, grade);
            statement.executeUpdate();
            System.out.println("Enrollment saved. Grade: " + grade);
        } catch (SQLException error) {
            System.out.println("Could not save enrollment. Check student ID and course ID.");
        }

        pauseScreen();
    }

    static void deleteEnrollment(Connection connection) {
        title("Delete Enrollment");

        int studentId = inputInt("Student ID: ");
        int courseId = inputInt("Course ID: ");

        String sql = "DELETE FROM enrollments WHERE student_id = ? AND course_id = ?";

        try (PreparedStatement statement = connection.prepareStatement(sql)) {
            statement.setInt(1, studentId);
            statement.setInt(2, courseId);

            int rows = statement.executeUpdate();
            System.out.println(rows > 0 ? "Enrollment deleted." : "Enrollment not found.");
        } catch (SQLException error) {
            System.out.println("Could not delete enrollment: " + error.getMessage());
        }

        pauseScreen();
    }

    static void showReports(Connection connection) {
        while (true) {
            title("Reports");
            System.out.println("1. Top students");
            System.out.println("2. Average marks per course");
            System.out.println("3. Pass / fail report");
            System.out.println("0. Back");

            int choice = inputInt("Choose report: ");

            if (choice == 1) topStudentsReport(connection);
            else if (choice == 2) courseAverageReport(connection);
            else if (choice == 3) passFailReport(connection);
            else if (choice == 0) return;
            else System.out.println("Invalid choice.");
        }
    }

    static void topStudentsReport(Connection connection) {
        title("Top Students Report");

        String sql =
                "SELECT s.name, ROUND(AVG(e.marks), 2) AS average_marks " +
                "FROM students s " +
                "JOIN enrollments e ON s.id = e.student_id " +
                "GROUP BY s.id, s.name " +
                "ORDER BY average_marks DESC";

        try (PreparedStatement statement = connection.prepareStatement(sql);
             ResultSet result = statement.executeQuery()) {

            System.out.println("Student | Average Marks");
            System.out.println("-----------------------------------------------");

            while (result.next()) {
                System.out.println(result.getString("name") + " | " + result.getDouble("average_marks"));
            }
        } catch (SQLException error) {
            System.out.println("Could not generate report: " + error.getMessage());
        }

        pauseScreen();
    }

    static void courseAverageReport(Connection connection) {
        title("Average Marks Per Course");

        String sql =
                "SELECT c.code, c.title, ROUND(AVG(e.marks), 2) AS average_marks " +
                "FROM courses c " +
                "LEFT JOIN enrollments e ON c.id = e.course_id " +
                "GROUP BY c.id, c.code, c.title " +
                "ORDER BY c.code";

        try (PreparedStatement statement = connection.prepareStatement(sql);
             ResultSet result = statement.executeQuery()) {

            System.out.println("Code | Course | Average Marks");
            System.out.println("-----------------------------------------------");

            while (result.next()) {
                String average = result.getObject("average_marks") == null
                        ? "No marks yet"
                        : String.valueOf(result.getDouble("average_marks"));

                System.out.println(
                        result.getString("code") + " | " +
                        result.getString("title") + " | " +
                        average
                );
            }
        } catch (SQLException error) {
            System.out.println("Could not generate report: " + error.getMessage());
        }

        pauseScreen();
    }

    static void passFailReport(Connection connection) {
        title("Pass / Fail Report");

        String sql =
                "SELECT s.name, c.code, e.marks, e.grade, " +
                "CASE WHEN e.marks >= 40 THEN 'PASS' ELSE 'FAIL' END AS result " +
                "FROM enrollments e " +
                "JOIN students s ON s.id = e.student_id " +
                "JOIN courses c ON c.id = e.course_id " +
                "ORDER BY s.name, c.code";

        try (PreparedStatement statement = connection.prepareStatement(sql);
             ResultSet result = statement.executeQuery()) {

            System.out.println("Student | Course | Marks | Grade | Result");
            System.out.println("-----------------------------------------------");

            while (result.next()) {
                System.out.println(
                        result.getString("name") + " | " +
                        result.getString("code") + " | " +
                        result.getDouble("marks") + " | " +
                        result.getString("grade") + " | " +
                        result.getString("result")
                );
            }
        } catch (SQLException error) {
            System.out.println("Could not generate report: " + error.getMessage());
        }

        pauseScreen();
    }

    static void loadSampleData(Connection connection) {
        title("Load Sample Data");

        try {
            runScript(connection, "sql/seed.sql");
            System.out.println("Sample students, courses, and marks loaded.");
        } catch (Exception error) {
            System.out.println("Could not load sample data: " + error.getMessage());
        }

        pauseScreen();
    }

    static String gradeFromMarks(double marks) {
        if (marks >= 90) return "A+";
        if (marks >= 80) return "A";
        if (marks >= 70) return "B";
        if (marks >= 60) return "C";
        if (marks >= 50) return "D";
        if (marks >= 40) return "E";
        return "F";
    }

    static String input(String label) {
        System.out.print(label);
        return scanner.nextLine().trim();
    }

    static int inputInt(String label) {
        while (true) {
            try {
                return Integer.parseInt(input(label));
            } catch (NumberFormatException error) {
                System.out.println("Please enter a valid number.");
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
            } catch (NumberFormatException ignored) {
            }

            System.out.println("Marks must be from 0 to 100.");
        }
    }

    static void title(String text) {
        System.out.println("\n============================================================");
        System.out.println(text);
        System.out.println("============================================================");
    }

    static void pauseScreen() {
        System.out.print("\nPress Enter to continue...");
        scanner.nextLine();
    }
}
