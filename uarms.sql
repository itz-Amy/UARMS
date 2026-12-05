-- phpMyAdmin SQL Dump
-- version 5.2.3
-- https://www.phpmyadmin.net/
--
-- Host: localhost
-- Generation Time: Dec 04, 2026 at 10:02 AM
-- Server version: 8.0.46
-- PHP Version: 8.2.33

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Database: `uarms`
--
CREATE DATABASE IF NOT EXISTS `uarms` DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci;
USE `uarms`;

-- --------------------------------------------------------

--
-- Table structure for table `courses`
--

CREATE TABLE `courses` (
  `id` int NOT NULL,
  `Programme` int NOT NULL,
  `Level` int NOT NULL,
  `Semester` varchar(100) COLLATE utf8mb4_general_ci NOT NULL,
  `CourseCode` varchar(50) COLLATE utf8mb4_general_ci NOT NULL,
  `CourseTitle` varchar(300) COLLATE utf8mb4_general_ci NOT NULL,
  `CourseCredit` int NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `courses`
--

INSERT INTO `courses` (`id`, `Programme`, `Level`, `Semester`, `CourseCode`, `CourseTitle`, `CourseCredit`) VALUES
(1, 1, 200, 'Semester 1', 'CS212', 'Object Oriented Programming', 1),
(3, 2, 100, 'Semester 1', 'EC101', 'Introduction to Economics', 3);

-- --------------------------------------------------------

--
-- Table structure for table `department`
--

CREATE TABLE `department` (
  `id` int NOT NULL,
  `Department` varchar(200) COLLATE utf8mb4_general_ci NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `department`
--

INSERT INTO `department` (`id`, `Department`) VALUES
(1, 'CSIS Department'),
(3, 'ECONS Department');

-- --------------------------------------------------------

--
-- Table structure for table `person`
--

CREATE TABLE `person` (
  `id` int NOT NULL,
  `FirstName` varchar(100) COLLATE utf8mb4_general_ci NOT NULL,
  `LastName` varchar(100) COLLATE utf8mb4_general_ci NOT NULL,
  `DOB` date DEFAULT NULL,
  `Gender` varchar(20) COLLATE utf8mb4_general_ci DEFAULT NULL,
  `Email` varchar(150) COLLATE utf8mb4_general_ci NOT NULL,
  `Phone` varchar(30) COLLATE utf8mb4_general_ci DEFAULT NULL,
  `Address` varchar(255) COLLATE utf8mb4_general_ci DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `person`
--

INSERT INTO `person` (`id`, `FirstName`, `LastName`, `DOB`, `Gender`, `Email`, `Phone`, `Address`) VALUES
(1, 'System', 'Admin', NULL, NULL, 'admin@ashesi.edu.gh', NULL, NULL);

-- --------------------------------------------------------

--
-- Table structure for table `programmes`
--

CREATE TABLE `programmes` (
  `id` int NOT NULL,
  `Department` int NOT NULL,
  `Programme` varchar(200) COLLATE utf8mb4_general_ci NOT NULL,
  `Programmetype` varchar(50) COLLATE utf8mb4_general_ci NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `programmes`
--

INSERT INTO `programmes` (`id`, `Department`, `Programme`, `Programmetype`) VALUES
(1, 1, 'Computer Science', 'BSc'),
(2, 3, 'Economics', 'BSc');

-- --------------------------------------------------------

--
-- Table structure for table `staff`
--

CREATE TABLE `staff` (
  `id` int NOT NULL,
  `PersonId` int NOT NULL,
  `StaffNumber` varchar(30) COLLATE utf8mb4_general_ci NOT NULL,
  `DepartmentId` int DEFAULT NULL,
  `Position` varchar(100) COLLATE utf8mb4_general_ci DEFAULT NULL,
  `StaffType` varchar(20) COLLATE utf8mb4_general_ci NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `staff`
--

INSERT INTO `staff` (`id`, `PersonId`, `StaffNumber`, `DepartmentId`, `Position`, `StaffType`) VALUES
(1, 1, 'A001', NULL, 'Administrator', 'Admin');

-- --------------------------------------------------------

--
-- Table structure for table `student`
--

CREATE TABLE `student` (
  `id` int NOT NULL,
  `PersonId` int NOT NULL,
  `IndexNumber` varchar(30) COLLATE utf8mb4_general_ci NOT NULL,
  `ProgrammeId` int NOT NULL,
  `YearAdmitted` int NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `users`
--

CREATE TABLE `users` (
  `id` int NOT NULL,
  `PersonId` int NOT NULL,
  `PasswordHash` varchar(64) COLLATE utf8mb4_general_ci NOT NULL,
  `Role` int NOT NULL,
  `IsActive` tinyint NOT NULL DEFAULT '1'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `users`
--

INSERT INTO `users` (`id`, `PersonId`, `PasswordHash`, `Role`, `IsActive`) VALUES
(1, 1, '240be518fabd2724ddb6f04eeb1da5967448d7e831c08c8fa822809f74c720a9', 1, 1);

--
-- Indexes for dumped tables
--

--
-- Indexes for table `courses`
--
ALTER TABLE `courses`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `CourseCode` (`CourseCode`),
  ADD KEY `Programme` (`Programme`);

--
-- Indexes for table `department`
--
ALTER TABLE `department`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `Department` (`Department`);

--
-- Indexes for table `person`
--
ALTER TABLE `person`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `Email` (`Email`);

--
-- Indexes for table `programmes`
--
ALTER TABLE `programmes`
  ADD PRIMARY KEY (`id`),
  ADD KEY `Department` (`Department`);

--
-- Indexes for table `staff`
--
ALTER TABLE `staff`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `PersonId` (`PersonId`),
  ADD UNIQUE KEY `StaffNumber` (`StaffNumber`),
  ADD KEY `DepartmentId` (`DepartmentId`);

--
-- Indexes for table `student`
--
ALTER TABLE `student`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `PersonId` (`PersonId`),
  ADD UNIQUE KEY `IndexNumber` (`IndexNumber`),
  ADD KEY `ProgrammeId` (`ProgrammeId`);

--
-- Indexes for table `users`
--
ALTER TABLE `users`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `PersonId` (`PersonId`);

--
-- AUTO_INCREMENT for dumped tables
--

--
-- AUTO_INCREMENT for table `courses`
--
ALTER TABLE `courses`
  MODIFY `id` int NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=4;

--
-- AUTO_INCREMENT for table `department`
--
ALTER TABLE `department`
  MODIFY `id` int NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=4;

--
-- AUTO_INCREMENT for table `person`
--
ALTER TABLE `person`
  MODIFY `id` int NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=24;

--
-- AUTO_INCREMENT for table `programmes`
--
ALTER TABLE `programmes`
  MODIFY `id` int NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=4;

--
-- AUTO_INCREMENT for table `staff`
--
ALTER TABLE `staff`
  MODIFY `id` int NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=4;

--
-- AUTO_INCREMENT for table `student`
--
ALTER TABLE `student`
  MODIFY `id` int NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=4;

--
-- AUTO_INCREMENT for table `users`
--
ALTER TABLE `users`
  MODIFY `id` int NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=9;

--
-- Constraints for dumped tables
--

--
-- Constraints for table `courses`
--
ALTER TABLE `courses`
  ADD CONSTRAINT `courses_ibfk_1` FOREIGN KEY (`Programme`) REFERENCES `programmes` (`id`) ON DELETE RESTRICT;

--
-- Constraints for table `programmes`
--
ALTER TABLE `programmes`
  ADD CONSTRAINT `programmes_ibfk_1` FOREIGN KEY (`Department`) REFERENCES `department` (`id`) ON DELETE RESTRICT;

--
-- Constraints for table `staff`
--
ALTER TABLE `staff`
  ADD CONSTRAINT `staff_ibfk_1` FOREIGN KEY (`PersonId`) REFERENCES `person` (`id`) ON DELETE CASCADE,
  ADD CONSTRAINT `staff_ibfk_2` FOREIGN KEY (`DepartmentId`) REFERENCES `department` (`id`) ON DELETE SET NULL;

--
-- Constraints for table `student`
--
ALTER TABLE `student`
  ADD CONSTRAINT `student_ibfk_1` FOREIGN KEY (`PersonId`) REFERENCES `person` (`id`) ON DELETE CASCADE,
  ADD CONSTRAINT `student_ibfk_2` FOREIGN KEY (`ProgrammeId`) REFERENCES `programmes` (`id`) ON DELETE RESTRICT;

--
-- Constraints for table `users`
--
ALTER TABLE `users`
  ADD CONSTRAINT `users_ibfk_1` FOREIGN KEY (`PersonId`) REFERENCES `person` (`id`) ON DELETE CASCADE;
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
-- Student Course Registration Module

CREATE TABLE `academic_semesters` (
    `id` INT NOT NULL AUTO_INCREMENT,
    `AcademicYear` VARCHAR(20) NOT NULL,
    `SemesterName` VARCHAR(30) NOT NULL,
    `StartDate` DATE NOT NULL,
    `EndDate` DATE NOT NULL,
    `Status` VARCHAR(20) NOT NULL DEFAULT 'Closed',
    PRIMARY KEY (`id`),
    UNIQUE KEY `unique_academic_semester` (`AcademicYear`, `SemesterName`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

CREATE TABLE `registrations` (
    `id` INT NOT NULL AUTO_INCREMENT,
    `StudentId` INT NOT NULL,
    `AcademicSemesterId` INT NOT NULL,
    `RegistrationDate` DATE NOT NULL,
    `Status` VARCHAR(20) NOT NULL DEFAULT 'Draft',
    PRIMARY KEY (`id`),
    UNIQUE KEY `unique_student_semester` (`StudentId`, `AcademicSemesterId`),
    CONSTRAINT `fk_registration_student`
        FOREIGN KEY (`StudentId`) REFERENCES `student` (`id`)
        ON DELETE RESTRICT,
    CONSTRAINT `fk_registration_semester`
        FOREIGN KEY (`AcademicSemesterId`) REFERENCES `academic_semesters` (`id`)
        ON DELETE RESTRICT
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

CREATE TABLE `registration_courses` (
    `id` INT NOT NULL AUTO_INCREMENT,
    `RegistrationId` INT NOT NULL,
    `CourseId` INT NOT NULL,
    PRIMARY KEY (`id`),
    UNIQUE KEY `unique_registration_course` (`RegistrationId`, `CourseId`),
    CONSTRAINT `fk_regcourse_registration`
        FOREIGN KEY (`RegistrationId`) REFERENCES `registrations` (`id`)
        ON DELETE RESTRICT,
    CONSTRAINT `fk_regcourse_course`
        FOREIGN KEY (`CourseId`) REFERENCES `courses` (`id`)
        ON DELETE RESTRICT
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;