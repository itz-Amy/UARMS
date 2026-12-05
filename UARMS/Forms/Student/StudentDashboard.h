
#pragma once

#include "../../Person.h"
#include "../../frmCourseRegistration.h"
#include "../../frmViewRegisteredCourses.h"
#include "../../StudentFees.h"
#include "../../StudentAcademicRecords.h"

namespace UARMS {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace MySql::Data::MySqlClient;

    public ref class StudentDashboard : public Form
    {
    private:
        Person^ currentUser;
        MySqlConnection^ sqlConn;

        String^ ConnectionStr =
            "datasource=localhost;port=3306;"
            "username=root;password=mysql;database=uarms;"
            "SslMode=none;";

        Label^ lblWelcome;
        Label^ lblName;
        Label^ lblIndex;
        Label^ lblEmail;
        Label^ lblProgramme;
        Label^ lblYear;
        Label^ lblLevel;
        Label^ lblSemester;
        Label^ lblCourseCount;
        Label^ lblTotalCredits;

        Button^ btnRegister;
        Button^ btnViewCourses;
        Button^ btnRefresh;
        Button^ btnViewFees;
        Button^ btnViewAcademicRecords;

        int studentID = 0;

    public:
        StudentDashboard(Person^ user)
        {
            currentUser = user;
            sqlConn = gcnew MySqlConnection();

            InitializeComponent();
            LoadDashboard();
        }

    private:
        void InitializeComponent()
        {
            this->Text = L"Student Dashboard";
            this->Size = Drawing::Size(1100, 700);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::White;
            this->AutoScroll = true;

            lblWelcome = gcnew Label();
            lblWelcome->Text = L"Student Dashboard";
            lblWelcome->Font = gcnew Drawing::Font(
                L"Segoe UI", 22, FontStyle::Bold);
            lblWelcome->Location = Point(35, 30);
            lblWelcome->Size = Drawing::Size(700, 45);
            this->Controls->Add(lblWelcome);

            lblName = gcnew Label();
            lblIndex = gcnew Label();
            lblEmail = gcnew Label();
            lblProgramme = gcnew Label();
            lblYear = gcnew Label();
            lblLevel = gcnew Label();
            lblSemester = gcnew Label();
            lblCourseCount = gcnew Label();
            lblTotalCredits = gcnew Label();

            lblName->Text = L"Student Name: Loading...";
            lblIndex->Text = L"Index Number: Loading...";
            lblEmail->Text = L"Email: Loading...";
            lblProgramme->Text = L"Programme: Loading...";
            lblYear->Text = L"Year Admitted: Loading...";
            lblLevel->Text = L"Academic Level: Loading...";
            lblSemester->Text = L"Active Semester: Loading...";
            lblCourseCount->Text = L"Registered Courses: Loading...";
            lblTotalCredits->Text = L"Total Credits: Loading...";

            lblName->Font = gcnew Drawing::Font(L"Segoe UI", 12);
            lblIndex->Font = gcnew Drawing::Font(L"Segoe UI", 12);
            lblEmail->Font = gcnew Drawing::Font(L"Segoe UI", 12);
            lblProgramme->Font = gcnew Drawing::Font(L"Segoe UI", 12);
            lblYear->Font = gcnew Drawing::Font(L"Segoe UI", 12);
            lblLevel->Font = gcnew Drawing::Font(L"Segoe UI", 12);
            lblSemester->Font = gcnew Drawing::Font(L"Segoe UI", 12);
            lblCourseCount->Font = gcnew Drawing::Font(L"Segoe UI", 12);
            lblTotalCredits->Font = gcnew Drawing::Font(L"Segoe UI", 12);

            lblName->Location = Point(45, 115);
            lblIndex->Location = Point(45, 160);
            lblEmail->Location = Point(45, 205);
            lblProgramme->Location = Point(45, 250);
            lblYear->Location = Point(45, 295);
            lblLevel->Location = Point(45, 340);
            lblSemester->Location = Point(45, 385);
            lblCourseCount->Location = Point(45, 430);
            lblTotalCredits->Location = Point(45, 475);

            lblName->Size = Drawing::Size(850, 35);
            lblIndex->Size = Drawing::Size(850, 35);
            lblEmail->Size = Drawing::Size(850, 35);
            lblProgramme->Size = Drawing::Size(850, 35);
            lblYear->Size = Drawing::Size(850, 35);
            lblLevel->Size = Drawing::Size(850, 35);
            lblSemester->Size = Drawing::Size(850, 35);
            lblCourseCount->Size = Drawing::Size(850, 35);
            lblTotalCredits->Size = Drawing::Size(850, 35);

            this->Controls->Add(lblName);
            this->Controls->Add(lblIndex);
            this->Controls->Add(lblEmail);
            this->Controls->Add(lblProgramme);
            this->Controls->Add(lblYear);
            this->Controls->Add(lblLevel);
            this->Controls->Add(lblSemester);
            this->Controls->Add(lblCourseCount);
            this->Controls->Add(lblTotalCredits);

            btnRegister = gcnew Button();
            btnRegister->Text = L"Register Courses";
            btnRegister->Location = Point(45, 545);
            btnRegister->Size = Drawing::Size(180, 45);
            btnRegister->Click += gcnew EventHandler(
                this, &StudentDashboard::btnRegister_Click);
            this->Controls->Add(btnRegister);

            btnViewCourses = gcnew Button();
            btnViewCourses->Text = L"View Registered Courses";
            btnViewCourses->Location = Point(245, 545);
            btnViewCourses->Size = Drawing::Size(210, 45);
            btnViewCourses->Click += gcnew EventHandler(
                this, &StudentDashboard::btnViewCourses_Click);
            this->Controls->Add(btnViewCourses);

            btnRefresh = gcnew Button();
            btnRefresh->Text = L"Refresh";
            btnRefresh->Location = Point(475, 545);
            btnRefresh->Size = Drawing::Size(120, 45);
            btnRefresh->Click += gcnew EventHandler(
                this, &StudentDashboard::btnRefresh_Click);
            this->Controls->Add(btnRefresh);

            btnViewFees = gcnew Button();
            btnViewFees->Text = L"View Fees & Balance";
            btnViewFees->Location = Point(620, 545);
            btnViewFees->Size = Drawing::Size(190, 45);
            btnViewFees->Click += gcnew EventHandler(
                this, &StudentDashboard::btnViewFees_Click);
            this->Controls->Add(btnViewFees);

            btnViewAcademicRecords = gcnew Button();
            btnViewAcademicRecords->Text = L"View Academic Records";
            btnViewAcademicRecords->Location = Point(830, 545);
            btnViewAcademicRecords->Size = Drawing::Size(220, 45);
            btnViewAcademicRecords->Click += gcnew EventHandler(
                this, &StudentDashboard::btnViewAcademicRecords_Click);
            this->Controls->Add(btnViewAcademicRecords);
        }

        void LoadDashboard()
        {
            if (currentUser == nullptr)
            {
                MessageBox::Show(
                    "Unable to identify the logged-in user.");
                return;
            }

            try
            {
                sqlConn->ConnectionString = ConnectionStr;
                sqlConn->Open();

                String^ query =
                    "SELECT s.id, s.IndexNumber, s.YearAdmitted, "
                    "p.FirstName, p.LastName, p.Email, "
                    "pr.Programme "
                    "FROM student s "
                    "INNER JOIN person p ON s.PersonId = p.id "
                    "INNER JOIN programmes pr ON s.ProgrammeId = pr.id "
                    "WHERE s.PersonId = @PersonId";

                MySqlCommand^ cmd =
                    gcnew MySqlCommand(query, sqlConn);

                cmd->Parameters->AddWithValue(
                    "@PersonId", currentUser->GetId());

                MySqlDataReader^ reader = cmd->ExecuteReader();

                if (reader->Read())
                {
                    studentID = Convert::ToInt32(reader["id"]);

                    lblWelcome->Text = "Welcome, " +
                        reader["FirstName"]->ToString() + "!";

                    lblName->Text = "Student Name: " +
                        reader["FirstName"]->ToString() + " " +
                        reader["LastName"]->ToString();

                    lblIndex->Text = "Index Number: " +
                        reader["IndexNumber"]->ToString();

                    lblEmail->Text = "Email: " +
                        reader["Email"]->ToString();

                    lblProgramme->Text = "Programme: " +
                        reader["Programme"]->ToString();

                    int admitted = Convert::ToInt32(
                        reader["YearAdmitted"]);

                    lblYear->Text = "Year Admitted: " +
                        admitted.ToString();
                }
                else
                {
                    reader->Close();
                    sqlConn->Close();

                    MessageBox::Show(
                        "No student record was found.");
                    return;
                }

                reader->Close();
                sqlConn->Close();

                LoadAcademicSummary();
            }
            catch (Exception^ ex)
            {
                if (sqlConn->State == ConnectionState::Open)
                    sqlConn->Close();

                MessageBox::Show(
                    "Unable to load dashboard: " + ex->Message);
            }
        }

        void LoadAcademicSummary()
        {
            try
            {
                sqlConn->ConnectionString = ConnectionStr;
                sqlConn->Open();

                String^ semesterQuery =
                    "SELECT AcademicYear, SemesterName "
                    "FROM academic_semesters "
                    "WHERE Status = 'Open' "
                    "ORDER BY id DESC LIMIT 1";

                MySqlCommand^ semesterCmd =
                    gcnew MySqlCommand(semesterQuery, sqlConn);

                MySqlDataReader^ semesterReader =
                    semesterCmd->ExecuteReader();

                String^ academicYear = "";
                String^ semesterName = "";

                if (semesterReader->Read())
                {
                    academicYear =
                        semesterReader["AcademicYear"]->ToString();

                    semesterName =
                        semesterReader["SemesterName"]->ToString();
                }

                semesterReader->Close();

                if (semesterName == "")
                {
                    lblSemester->Text = "Active Semester: None open";
                    lblCourseCount->Text = "Registered Courses: 0";
                    lblTotalCredits->Text = "Total Credits: 0";
                    lblLevel->Text = "Academic Level: Not available";

                    sqlConn->Close();
                    return;
                }

                lblSemester->Text = "Active Semester: " +
                    academicYear + " - " + semesterName;

                String^ levelQuery =
                    "SELECT MAX(Level) FROM courses "
                    "WHERE Programme = "
                    "(SELECT ProgrammeId FROM student WHERE id = @StudentId)";

                MySqlCommand^ levelCmd =
                    gcnew MySqlCommand(levelQuery, sqlConn);

                levelCmd->Parameters->AddWithValue(
                    "@StudentId", studentID);

                Object^ levelResult = levelCmd->ExecuteScalar();

                int level = 0;

                if (levelResult != nullptr &&
                    levelResult != DBNull::Value)
                {
                    level = Convert::ToInt32(levelResult);
                }

                lblLevel->Text = "Academic Level: " +
                    level.ToString();

                String^ registrationQuery =
                    "SELECT COUNT(rc.id) AS CourseCount, "
                    "COALESCE(SUM(c.CourseCredit), 0) AS TotalCredits "
                    "FROM registrations r "
                    "LEFT JOIN registration_courses rc "
                    "ON r.id = rc.RegistrationId "
                    "LEFT JOIN courses c ON rc.CourseId = c.id "
                    "WHERE r.StudentId = @StudentId "
                    "AND r.AcademicSemesterId = "
                    "(SELECT id FROM academic_semesters "
                    "WHERE Status = 'Open' "
                    "ORDER BY id DESC LIMIT 1) "
                    "AND r.Status = 'Submitted'";

                MySqlCommand^ regCmd =
                    gcnew MySqlCommand(registrationQuery, sqlConn);

                regCmd->Parameters->AddWithValue(
                    "@StudentId", studentID);

                MySqlDataReader^ regReader =
                    regCmd->ExecuteReader();

                if (regReader->Read())
                {
                    lblCourseCount->Text = "Registered Courses: " +
                        regReader["CourseCount"]->ToString();

                    lblTotalCredits->Text = "Total Credits: " +
                        regReader["TotalCredits"]->ToString();
                }

                regReader->Close();
                sqlConn->Close();
            }
            catch (Exception^ ex)
            {
                if (sqlConn->State == ConnectionState::Open)
                    sqlConn->Close();

                MessageBox::Show(
                    "Unable to load academic summary: " + ex->Message);
            }
        }

        void btnRegister_Click(Object^ sender, EventArgs^ e)
        {
            frmCourseRegistration^ form =
                gcnew frmCourseRegistration(currentUser);

            form->ShowDialog();
            LoadDashboard();
        }

        void btnViewCourses_Click(Object^ sender, EventArgs^ e)
        {
            frmViewRegisteredCourses^ form =
                gcnew frmViewRegisteredCourses(currentUser);

            form->ShowDialog();
        }

        void btnViewFees_Click(Object^ sender, EventArgs^ e)
        {
            StudentFees^ form =
                gcnew StudentFees(currentUser->GetId());

            form->ShowDialog();
        }

        void btnViewAcademicRecords_Click(
            Object^ sender, EventArgs^ e)
        {
            StudentAcademicRecords^ form =
                gcnew StudentAcademicRecords(currentUser->GetId());

            form->ShowDialog();
        }

        void btnRefresh_Click(Object^ sender, EventArgs^ e)
        {
            LoadDashboard();
        }
    };
}
