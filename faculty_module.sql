-- UARMS Faculty and Academic Reports Module
-- Person 3
-- Prerequisite: Person 2's registration tables

USE uarms;

-- Faculty Course Assignments

CREATE TABLE IF NOT EXISTS course_assignments (
    id INT NOT NULL AUTO_INCREMENT,
    StaffId INT NOT NULL,
    CourseId INT NOT NULL,
    AcademicSemesterId INT NOT NULL,

    PRIMARY KEY (id),

    UNIQUE KEY unique_course_assignment
        (StaffId, CourseId, AcademicSemesterId),

    CONSTRAINT fk_assignment_staff
        FOREIGN KEY (StaffId)
        REFERENCES staff(id)
        ON DELETE RESTRICT,

    CONSTRAINT fk_assignment_course
        FOREIGN KEY (CourseId)
        REFERENCES courses(id)
        ON DELETE RESTRICT,

    CONSTRAINT fk_assignment_semester
        FOREIGN KEY (AcademicSemesterId)
        REFERENCES academic_semesters(id)
        ON DELETE RESTRICT

) ENGINE=InnoDB
DEFAULT CHARSET=utf8mb4
COLLATE=utf8mb4_general_ci;


-- Student Grades

CREATE TABLE IF NOT EXISTS student_grades (
    id INT AUTO_INCREMENT PRIMARY KEY,

    RegistrationCourseId INT NOT NULL UNIQUE,

    Score DECIMAL(5,2) NULL,
    LetterGrade VARCHAR(2) NULL,
    GradePoint DECIMAL(3,2) NULL,

    GradeStatus ENUM('Pending', 'Published')
        DEFAULT 'Pending',

    GradedAt DATETIME NULL,

    CreatedAt TIMESTAMP
        DEFAULT CURRENT_TIMESTAMP,

    UpdatedAt TIMESTAMP
        DEFAULT CURRENT_TIMESTAMP
        ON UPDATE CURRENT_TIMESTAMP,

    CONSTRAINT fk_student_grades_registration_course
        FOREIGN KEY (RegistrationCourseId)
        REFERENCES registration_courses(id)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    CONSTRAINT chk_student_grade_score
        CHECK (Score IS NULL OR
              (Score >= 0 AND Score <= 100)),

    CONSTRAINT chk_student_grade_point
        CHECK (GradePoint IS NULL OR
              (GradePoint >= 0 AND GradePoint <= 4))

) ENGINE=InnoDB
DEFAULT CHARSET=utf8mb4
COLLATE=utf8mb4_general_ci;