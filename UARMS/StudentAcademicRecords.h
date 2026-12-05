
#pragma once

namespace UARMS {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace MySql::Data::MySqlClient;

    public ref class StudentAcademicRecords : public Form
    {
    private:
        int loggedInPersonID;
        MySqlConnection^ sqlConn;

        String^ ConnectionStr =
            "datasource=localhost;port=3306;"
            "username=root;password=mysql;database=uarms;"
            "SslMode=none;";

        Label^ lblTitle;
        Label^ lblDescription;
        DataGridView^ dgvRecords;
        Button^ btnRefresh;
        Button^ btnClose;

    public:
        StudentAcademicRecords(int personID)
        {
            loggedInPersonID = personID;
            sqlConn = gcnew MySqlConnection();

            InitializeComponent();
            LoadAcademicRecords();
        }

    private:
        void InitializeComponent()
        {
            this->Text = L"My Academic Records";
            this->Size = Drawing::Size(1100, 650);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::White;

            lblTitle = gcnew Label();
            lblTitle->Text = L"My Academic Records";
            lblTitle->Font = gcnew Drawing::Font(
                L"Segoe UI", 22, FontStyle::Bold);
            lblTitle->Location = Point(30, 25);
            lblTitle->Size = Drawing::Size(700, 45);
            this->Controls->Add(lblTitle);

            lblDescription = gcnew Label();
            lblDescription->Text =
                L"Your published academic results";
            lblDescription->Font =
                gcnew Drawing::Font(L"Segoe UI", 11);
            lblDescription->Location = Point(32, 80);
            lblDescription->Size = Drawing::Size(700, 30);
            this->Controls->Add(lblDescription);

            dgvRecords = gcnew DataGridView();
            dgvRecords->Location = Point(30, 130);
            dgvRecords->Size = Drawing::Size(1020, 390);
            dgvRecords->ReadOnly = true;
            dgvRecords->AllowUserToAddRows = false;
            dgvRecords->AllowUserToDeleteRows = false;
            dgvRecords->AutoSizeColumnsMode =
                DataGridViewAutoSizeColumnsMode::Fill;
            dgvRecords->SelectionMode =
                DataGridViewSelectionMode::FullRowSelect;
            dgvRecords->MultiSelect = false;
            dgvRecords->BackgroundColor = Color::White;
            dgvRecords->RowHeadersVisible = false;

            this->Controls->Add(dgvRecords);

            btnRefresh = gcnew Button();
            btnRefresh->Text = L"Refresh Records";
            btnRefresh->Location = Point(30, 550);
            btnRefresh->Size = Drawing::Size(160, 40);
            btnRefresh->Click += gcnew EventHandler(
                this, &StudentAcademicRecords::btnRefresh_Click);
            this->Controls->Add(btnRefresh);

            btnClose = gcnew Button();
            btnClose->Text = L"Close";
            btnClose->Location = Point(210, 550);
            btnClose->Size = Drawing::Size(120, 40);
            btnClose->Click += gcnew EventHandler(
                this, &StudentAcademicRecords::btnClose_Click);
            this->Controls->Add(btnClose);
        }

        void LoadAcademicRecords()
        {
            try
            {
                sqlConn->ConnectionString = ConnectionStr;
                sqlConn->Open();

                String^ query =
                    "SELECT "
                    "sem.AcademicYear AS `Academic Year`, "
                    "sem.SemesterName AS Semester, "
                    "c.CourseCode AS `Course Code`, "
                    "c.CourseTitle AS `Course Title`, "
                    "c.CourseCredit AS Credits, "
                    "sg.Score AS Score, "
                    "sg.LetterGrade AS `Letter Grade`, "
                    "sg.GradePoint AS `Grade Point` "
                    "FROM student_grades sg "
                    "INNER JOIN registration_courses rc "
                    "ON sg.RegistrationCourseId = rc.id "
                    "INNER JOIN registrations r "
                    "ON rc.RegistrationId = r.id "
                    "INNER JOIN student s "
                    "ON r.StudentId = s.id "
                    "INNER JOIN courses c "
                    "ON rc.CourseId = c.id "
                    "INNER JOIN academic_semesters sem "
                    "ON r.AcademicSemesterId = sem.id "
                    "WHERE s.PersonId = @PersonId "
                    "AND sg.GradeStatus = 'Published' "
                    "ORDER BY sem.id DESC, c.CourseCode ASC";

                MySqlCommand^ cmd =
                    gcnew MySqlCommand(query, sqlConn);

                cmd->Parameters->AddWithValue(
                    "@PersonId", loggedInPersonID);

                MySqlDataAdapter^ adapter =
                    gcnew MySqlDataAdapter(cmd);

                DataTable^ records = gcnew DataTable();

                adapter->Fill(records);

                dgvRecords->DataSource = records;

                sqlConn->Close();

                if (records->Rows->Count == 0)
                {
                    MessageBox::Show(
                        "No published academic records are available yet.",
                        "Academic Records",
                        MessageBoxButtons::OK,
                        MessageBoxIcon::Information);
                }
            }
            catch (Exception^ ex)
            {
                if (sqlConn->State == ConnectionState::Open)
                    sqlConn->Close();

                MessageBox::Show(
                    "Unable to load academic records: " +
                    ex->Message,
                    "Database Error",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Error);
            }
        }

        void btnRefresh_Click(Object^ sender, EventArgs^ e)
        {
            LoadAcademicRecords();
        }

        void btnClose_Click(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}
