-- Top students by average marks
SELECT
    s.id,
    s.name,
    ROUND(AVG(e.marks), 2) AS average_marks,
    COUNT(e.id) AS courses_taken
FROM students s
JOIN enrollments e ON e.student_id = s.id
GROUP BY s.id, s.name
ORDER BY average_marks DESC, courses_taken DESC
LIMIT 5;

-- Average marks per course
SELECT
    c.code,
    c.title,
    COUNT(e.id) AS total_students,
    ROUND(AVG(e.marks), 2) AS average_marks,
    ROUND(MIN(e.marks), 2) AS lowest_marks,
    ROUND(MAX(e.marks), 2) AS highest_marks
FROM courses c
LEFT JOIN enrollments e ON e.course_id = c.id
GROUP BY c.id, c.code, c.title
ORDER BY c.code;

-- Students enrolled in a course
SELECT
    s.id,
    s.name,
    s.email,
    e.marks,
    e.grade
FROM students s
JOIN enrollments e ON e.student_id = s.id
JOIN courses c ON c.id = e.course_id
WHERE c.code = 'DB201'
ORDER BY s.name;

-- Pass/fail report
SELECT
    s.name,
    c.code,
    e.marks,
    e.grade,
    CASE WHEN e.marks >= 40 THEN 'PASS' ELSE 'FAIL' END AS result
FROM enrollments e
JOIN students s ON s.id = e.student_id
JOIN courses c ON c.id = e.course_id
ORDER BY result, s.name, c.code;

-- Course enrollment count
SELECT
    c.code,
    c.title,
    COUNT(e.id) AS enrolled_students
FROM courses c
LEFT JOIN enrollments e ON e.course_id = c.id
GROUP BY c.id, c.code, c.title
ORDER BY enrolled_students DESC, c.code;
