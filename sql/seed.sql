PRAGMA foreign_keys = ON;

INSERT OR IGNORE INTO students (name, email, phone) VALUES
('Aarav Sharma', 'aarav.sharma@example.com', '9876543210'),
('Meera Iyer', 'meera.iyer@example.com', '9876543211'),
('Rohan Gupta', 'rohan.gupta@example.com', '9876543212'),
('Sara Khan', 'sara.khan@example.com', '9876543213'),
('Neha Verma', 'neha.verma@example.com', '9876543214');

INSERT OR IGNORE INTO courses (code, title, credits) VALUES
('CS101', 'Programming Fundamentals', 4),
('DB201', 'Database Management Systems', 4),
('DS210', 'Data Structures', 4),
('OS220', 'Operating Systems', 3);

INSERT OR IGNORE INTO enrollments (student_id, course_id, marks, grade)
SELECT s.id, c.id, 92.0, 'A+'
FROM students s, courses c
WHERE s.email = 'aarav.sharma@example.com' AND c.code = 'CS101';

INSERT OR IGNORE INTO enrollments (student_id, course_id, marks, grade)
SELECT s.id, c.id, 85.5, 'A'
FROM students s, courses c
WHERE s.email = 'aarav.sharma@example.com' AND c.code = 'DB201';

INSERT OR IGNORE INTO enrollments (student_id, course_id, marks, grade)
SELECT s.id, c.id, 78.0, 'B'
FROM students s, courses c
WHERE s.email = 'meera.iyer@example.com' AND c.code = 'CS101';

INSERT OR IGNORE INTO enrollments (student_id, course_id, marks, grade)
SELECT s.id, c.id, 88.0, 'A'
FROM students s, courses c
WHERE s.email = 'meera.iyer@example.com' AND c.code = 'DS210';

INSERT OR IGNORE INTO enrollments (student_id, course_id, marks, grade)
SELECT s.id, c.id, 66.5, 'C'
FROM students s, courses c
WHERE s.email = 'rohan.gupta@example.com' AND c.code = 'DB201';

INSERT OR IGNORE INTO enrollments (student_id, course_id, marks, grade)
SELECT s.id, c.id, 38.0, 'F'
FROM students s, courses c
WHERE s.email = 'rohan.gupta@example.com' AND c.code = 'OS220';

INSERT OR IGNORE INTO enrollments (student_id, course_id, marks, grade)
SELECT s.id, c.id, 91.0, 'A+'
FROM students s, courses c
WHERE s.email = 'sara.khan@example.com' AND c.code = 'DB201';

INSERT OR IGNORE INTO enrollments (student_id, course_id, marks, grade)
SELECT s.id, c.id, 73.0, 'B'
FROM students s, courses c
WHERE s.email = 'neha.verma@example.com' AND c.code = 'DS210';
