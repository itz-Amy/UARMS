
#pragma once

#include "Person.h"

namespace UARMS {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace MySql::Data::MySqlClient;

    public ref class frmViewRegisteredCourses : public Form
    {
    private:
        MySqlConnection^ sqlConn = gcnew MySqlConnection();

        String^ ConnectionStr =
            "datasource=localhost;port=3306;"
            "username=root;password=mysql;database=uarms;"
            "SslMode=none;";

        Person^ currentUser = nullptr;

        int globalStudentID = 0;

        Label^ lblHeading;
        Label^ lblStudentName;
        Label^ lblIndexNumber;
        Label^ lblTotalCourses;
        Label^ lblTotalCredits;

        DataGridView^ dgvRegisteredCourses;

        Button^ btnRefresh;
        Button^ btnClose;

    public:
        frmViewRegisteredCourses(Person^ user)
        {
            InitializeComponent();

            currentUser = user;

            LoadStudentDetails();
            LoadRegisteredCourses();
        }

    protected:
        ~frmViewRegisteredCourses()
        {
            if (components)
                delete components;
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent()
        {
            this->components = gcnew System::ComponentModel::Container();

            this->Text = L"View Registered Courses";
            this->Size = Drawing::Size(1100, 700);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::White;

            lblHeading = gcnew Label();
            lblHeading->Text = L"MY REGISTERED COURSES";
            lblHeading->Font =
                gcnew Drawing::Font("Arial", 18, FontStyle::Bold);
            lblHeading->Location = Point(30, 25);
            lblHeading->Size = Drawing::Size(550, 40);
            this->Controls->Add(lblHeading);

            lblStudentName = gcnew Label();
            lblStudentName->Text = L"Student Name: Loading...";
            lblStudentName->Location = Point(30, 90);
            lblStudentName->Size = Drawing::Size(450, 25);
            this->Controls->Add(lblStudentName);

            lblIndexNumber = gcnew Label();
            lblIndexNumber->Text = L"Index Number: Loading...";
            lblIndexNumber->Location = Point(30, 125);
            lblIndexNumber->Size = Drawing::Size(450, 25);
            this->Controls->Add(lblIndexNumber);

            dgvRegisteredCourses = gcnew DataGridView();
            dgvRegisteredCourses->Location = Point(30, 180);
            dgvRegisteredCourses->Size = Drawing::Size(1020, 350);
            dgvRegisteredCourses->ReadOnly = true;
            dgvRegisteredCourses->AllowUserToAddRows = false;
            dgvRegisteredCourses->AllowUserToDeleteRows = false;
            dgvRegisteredCourses->SelectionMode =
                DataGridViewSelectionMode::FullRowSelect;
            dgvRegisteredCourses->MultiSelect = false;
            dgvRegisteredCourses->AutoSizeColumnsMode =
                DataGridViewAutoSizeColumnsMode::Fill;
            dgvRegisteredCourses->RowHeadersVisible = false;
            this->Controls->Add(dgvRegisteredCourses);

            lblTotalCourses = gcnew Label();
            lblTotalCourses->Text = L"Total Courses: 0";
            lblTotalCourses->Font =
                gcnew Drawing::Font("Arial", 10, FontStyle::Bold);
            lblTotalCourses->Location = Point(30, 555);
            lblTotalCourses->Size = Drawing::Size(250, 25);
            this->Controls->Add(lblTotalCourses);

            lblTotalCredits = gcnew Label();
            lblTotalCredits->Text = L"Total Credit Hours: 0";
            lblTotalCredits->Font =
                gcnew Drawing::Font("Arial", 10, FontStyle::Bold);
            lblTotalCredits->Location = Point(300, 555);
            lblTotalCredits->Size = Drawing::Size(300, 25);
            this->Controls->Add(lblTotalCredits);

            btnRefresh = gcnew Button();
            btnRefresh->Text = L"Refresh";
            btnRefresh->Location = Point(800, 590);
            btnRefresh->Size = Drawing::Size(110, 35);
            btnRefresh->Click +=
                gcnew EventHandler(this, &frmViewRegisteredCourses::btnRefresh_Click);
            this->Controls->Add(btnRefresh);

            btnClose = gcnew Button();
            btnClose->Text = L"Close";
            btnClose->Location = Point(930, 590);
            btnClose->Size = Drawing::Size(110, 35);
            btnClose->Click +=
                gcnew EventHandler(this, &frmViewRegisteredCourses::btnClose_Click);
            this->Controls->Add(btnClose);
        }

        void LoadStudentDetails()
        {
            if (currentUser == nullptr)
            {
                MessageBox::Show("Unable to identify the logged-in user.");
                return;
            }

            try
            {
                sqlConn->ConnectionString = ConnectionStr;
                sqlConn->Open();

                String^ query =
                    "SELECT s.id, s.IndexNumber, "
                    "CONCAT(p.FirstName, ' ', p.LastName) AS StudentName "
                    "FROM student s "
                    "INNER JOIN person p ON s.PersonId = p.id "
                    "WHERE s.PersonId = @PersonId";

                MySqlCommand^ cmd = gcnew MySqlCommand(query, sqlConn);

                cmd->Parameters->AddWithValue(
                    "@PersonId", currentUser->GetId());

                MySqlDataReader^ reader = cmd->ExecuteReader();

                if (reader->Read())
                {
                    globalStudentID = Convert::ToInt32(reader["id"]);

                    lblStudentName->Text =
                        "Student Name: " + reader["StudentName"]->ToString();

                    lblIndexNumber->Text =
                        "Index Number: " + reader["IndexNumber"]->ToString();
                }
                else
                {
                    MessageBox::Show("No student record was found.");
                }

                reader->Close();
                sqlConn->Close();
            }
            catch (Exception^ ex)
            {
                if (sqlConn->State == ConnectionState::Open)
                    sqlConn->Close();

                MessageBox::Show(
                    "Unable to load student details: " + ex->Message);
            }
        }

        void LoadRegisteredCourses()
        {
            if (globalStudentID == 0)
                return;

            try
            {
                if (sqlConn->State == ConnectionState::Open)
                    sqlConn->Close();

                sqlConn->ConnectionString = ConnectionStr;

                String^ query =
                    "SELECT "
                    "a.AcademicYear, "
                    "a.SemesterName, "
                    "c.CourseCode, "
                    "c.CourseTitle, "
                    "c.CourseCredit, "
                    "r.RegistrationDate, "
                    "r.Status "
                    "FROM registrations r "
                    "INNER JOIN academic_semesters a "
                    "ON r.AcademicSemesterId = a.id "
                    "INNER JOIN registration_courses rc "
                    "ON r.id = rc.RegistrationId "
                    "INNER JOIN courses c "
                    "ON rc.CourseId = c.id "
                    "WHERE r.StudentId = @StudentId "
                    "ORDER BY a.id DESC, c.CourseCode";

                MySqlCommand^ cmd = gcnew MySqlCommand(query, sqlConn);

                cmd->Parameters->AddWithValue(
                    "@StudentId", globalStudentID);

                MySqlDataAdapter^ adapter =
                    gcnew MySqlDataAdapter(cmd);

                DataTable^ courses = gcnew DataTable();

                adapter->Fill(courses);

                dgvRegisteredCourses->DataSource = courses;

                int totalCredits = 0;

                for each (DataRow ^ row in courses->Rows)
                {
                    totalCredits +=
                        Convert::ToInt32(row["CourseCredit"]);
                }

                lblTotalCourses->Text =
                    "Total Courses: " + courses->Rows->Count.ToString();

                lblTotalCredits->Text =
                    "Total Credit Hours: " + totalCredits.ToString();

                if (courses->Rows->Count == 0)
                {
                    MessageBox::Show(
                        "You have not registered for any courses yet.");
                }
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(
                    "Unable to load registered courses: " + ex->Message);
            }
        }

        void btnRefresh_Click(Object^ sender, EventArgs^ e)
        {
            LoadRegisteredCourses();
        }

        void btnClose_Click(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}
