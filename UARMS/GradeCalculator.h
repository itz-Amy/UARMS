#pragma once

using namespace System;

public ref class GradeCalculator
{
public:

    // Check whether a score is valid
    static bool IsValidScore(double score)
    {
        return score >= 0 && score <= 100;
    }

    // Calculate letter grade
    static String^ GetLetterGrade(double score)
    {
        if (!IsValidScore(score))
        {
            throw gcnew ArgumentException(
                "Score must be between 0 and 100.");
        }

        if (score >= 80) return "A";
        if (score >= 75) return "B+";
        if (score >= 70) return "B";
        if (score >= 65) return "C+";
        if (score >= 60) return "C";
        if (score >= 55) return "D+";
        if (score >= 50) return "D";

        return "F";
    }

    // Calculate grade point
    static double GetGradePoint(double score)
    {
        String^ grade = GetLetterGrade(score);

        if (grade == "A") return 4.0;
        if (grade == "B+") return 3.5;
        if (grade == "B") return 3.0;
        if (grade == "C+") return 2.5;
        if (grade == "C") return 2.0;
        if (grade == "D+") return 1.5;
        if (grade == "D") return 1.0;

        return 0.0;
    }

    // Calculate quality points
    static double GetQualityPoints(
        double gradePoint, double credits)
    {
        return gradePoint * credits;
    }

    // Calculate GPA or CGPA
    static double CalculateGPA(
        double totalQualityPoints,
        double totalCredits)
    {
        if (totalCredits <= 0)
        {
            return 0.0;
        }

        return totalQualityPoints / totalCredits;
    }
};
