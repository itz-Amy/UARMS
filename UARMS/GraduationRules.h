#pragma once

namespace UARMS
{
    using namespace System;

    public ref class GraduationRules abstract sealed
    {
    public:

        static bool IsQualified(
            double cgpa, double earnedCredits)
        {
            if (Double::IsNaN(cgpa) ||
                cgpa < 0.0 || cgpa > 4.0)
            {
                return false;
            }

            cgpa = Math::Round(cgpa, 2);

            return cgpa >= 2.00 &&
                earnedCredits >= 34.0;
        }

        static String^ GetClassification(double cgpa)
        {
            if (Double::IsNaN(cgpa) ||
                cgpa < 0.0 || cgpa > 4.0)
            {
                return "Not Qualified";
            }

            cgpa = Math::Round(cgpa, 2);

            if (cgpa >= 3.85)
                return "Summa Cum Laude";

            if (cgpa >= 3.70)
                return "Magna Cum Laude";

            if (cgpa >= 3.50)
                return "Cum Laude";

            if (cgpa >= 2.00)
                return "Bachelor's Degree";

            return "Not Qualified";
        }

        static int GetExpectedGraduationYear(
            int yearAdmitted)
        {
            return yearAdmitted + 4;
        }
    };
}
