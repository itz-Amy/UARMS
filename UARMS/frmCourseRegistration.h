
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

    public ref class frmCourseRegistration : public Form
    {
    private:
        MySqlConnection^ sqlConn = gcnew MySqlConnection();

        String^ ConnectionStr =
            "datasource=localhost;port=3306;"
            "username=root;password=mysql;database=uarms;"
            "SslMode=none;";

        Person^ currentUser = nullptr;

        int globalStudentID = 0;
        int globalSemesterID = 0;
        int globalRegistrationID = 0;

        bool canModify = true;
        bool loadingSemester = false;

        Label^ lblHeading;
        Label^ lblStudentName;
        Label^ lblIndexNumber;
        Label^ lblSemester;
        Label^ lblAvailableCourses;
        Label^ lblSelectedCourses;

        ComboBox^ cboSemester;

        DataGridView^ dgvAvailableCourses;
        DataGridView^ dgvSelectedCourses;

        Button^ btnAddCourse;
        Button^ btnRemoveCourse;
        Button^ btnSubmit;
        Button^ btnCancel;

        DataTable^ selectedCourses;

    public:
        frmCourseRegistration(Person^ user)
        {
            InitializeComponent();

            currentUser = user;

            selectedCourses = gcnew DataTable();
            selectedCourses->Columns->Add("CourseId", int::typeid);
            selectedCourses->Columns->Add("CourseCode", String::typeid);
            selectedCourses->Columns->Add("CourseTitle", String::typeid);
            selectedCourses->Columns->Add("Credits", int::typeid);

            dgvSelectedCourses->DataSource = selectedCourses;

            if (dgvSelectedCourses->Columns->Contains("CourseId"))
                dgvSelectedCourses->Columns["CourseId"]->Visible = false;

            LoadStudentDetails();
            LoadAcademicSemesters();
        }

    protected:
        ~frmCourseRegistration()
        {
            if (components)
                delete components;
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent()
        {
            this->Text = L"Student Course Registration";
            this->Size = Drawing::Size(1100, 750);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::White;

            lblHeading = gcnew Label();
            lblHeading->Text = L"COURSE REGISTRATION";
            lblHeading->Font = gcnew Drawing::Font("Arial", 18, FontStyle::Bold);
            lblHeading->Location = Point(30, 20);
            lblHeading->Size = Drawing::Size(500, 35);
            this->Controls->Add(lblHeading);

            lblStudentName = gcnew Label();
            lblStudentName->Text = L"Student Name: Loading...";
            lblStudentName->Location = Point(30, 80);
            lblStudentName->Size = Drawing::Size(450, 25);
            this->Controls->Add(lblStudentName);

            lblIndexNumber = gcnew Label();
            lblIndexNumber->Text = L"Index Number: Loading...";
            lblIndexNumber->Location = Point(30, 115);
            lblIndexNumber->Size = Drawing::Size(450, 25);
            this->Controls->Add(lblIndexNumber);

            lblSemester = gcnew Label();
            lblSemester->Text = L"Academic Semester:";
            lblSemester->Location = Point(30, 155);
            lblSemester->Size = Drawing::Size(150, 25);
            this->Controls->Add(lblSemester);

            cboSemester = gcnew ComboBox();
            cboSemester->Location = Point(190, 150);
            cboSemester->Size = Drawing::Size(300, 30);
            cboSemester->DropDownStyle = ComboBoxStyle::DropDownList;
            cboSemester->SelectedIndexChanged +=
                gcnew EventHandler(this, &frmCourseRegistration::cboSemester_SelectedIndexChanged);
            this->Controls->Add(cboSemester);

            lblAvailableCourses = gcnew Label();
            lblAvailableCourses->Text = L"AVAILABLE COURSES";
            lblAvailableCourses->Font = gcnew Drawing::Font("Arial", 11, FontStyle::Bold);
            lblAvailableCourses->Location = Point(30, 200);
            lblAvailableCourses->Size = Drawing::Size(300, 25);
            this->Controls->Add(lblAvailableCourses);

            dgvAvailableCourses = gcnew DataGridView();
            dgvAvailableCourses->Location = Point(30, 230);
            dgvAvailableCourses->Size = Drawing::Size(1020, 170);
            dgvAvailableCourses->ReadOnly = true;
            dgvAvailableCourses->AllowUserToAddRows = false;
            dgvAvailableCourses->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            dgvAvailableCourses->MultiSelect = false;
            dgvAvailableCourses->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            this->Controls->Add(dgvAvailableCourses);

            btnAddCourse = gcnew Button();
            btnAddCourse->Text = L"Add Selected Course";
            btnAddCourse->Location = Point(30, 410);
            btnAddCourse->Size = Drawing::Size(180, 35);
            btnAddCourse->Click +=
                gcnew EventHandler(this, &frmCourseRegistration::btnAddCourse_Click);
            this->Controls->Add(btnAddCourse);

            lblSelectedCourses = gcnew Label();
            lblSelectedCourses->Text = L"REGISTERED / SELECTED COURSES";
            lblSelectedCourses->Font = gcnew Drawing::Font("Arial", 11, FontStyle::Bold);
            lblSelectedCourses->Location = Point(30, 460);
            lblSelectedCourses->Size = Drawing::Size(400, 25);
            this->Controls->Add(lblSelectedCourses);

            dgvSelectedCourses = gcnew DataGridView();
            dgvSelectedCourses->Location = Point(30, 490);
            dgvSelectedCourses->Size = Drawing::Size(1020, 130);
            dgvSelectedCourses->ReadOnly = true;
            dgvSelectedCourses->AllowUserToAddRows = false;
            dgvSelectedCourses->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            dgvSelectedCourses->MultiSelect = false;
            dgvSelectedCourses->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            this->Controls->Add(dgvSelectedCourses);

            btnRemoveCourse = gcnew Button();
            btnRemoveCourse->Text = L"Remove Selected Course";
            btnRemoveCourse->Location = Point(30, 635);
            btnRemoveCourse->Size = Drawing::Size(190, 35);
            btnRemoveCourse->Click +=
                gcnew EventHandler(this, &frmCourseRegistration::btnRemoveCourse_Click);
            this->Controls->Add(btnRemoveCourse);

            btnSubmit = gcnew Button();
            btnSubmit->Text = L"Save Registration";
            btnSubmit->Location = Point(780, 635);
            btnSubmit->Size = Drawing::Size(150, 35);
            btnSubmit->Click +=
                gcnew EventHandler(this, &frmCourseRegistration::btnSubmit_Click);
            this->Controls->Add(btnSubmit);

            btnCancel = gcnew Button();
            btnCancel->Text = L"Close";
            btnCancel->Location = Point(950, 635);
            btnCancel->Size = Drawing::Size(100, 35);
            btnCancel->Click +=
                gcnew EventHandler(this, &frmCourseRegistration::btnCancel_Click);
            this->Controls->Add(btnCancel);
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
                cmd->Parameters->AddWithValue("@PersonId", currentUser->GetId());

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

                MessageBox::Show("Unable to load student details: " + ex->Message);
            }
        }

        void LoadAcademicSemesters()
        {
            try
            {
                sqlConn->ConnectionString = ConnectionStr;

                MySqlDataAdapter^ adapter = gcnew MySqlDataAdapter(
                    "SELECT id, AcademicYear, SemesterName "
                    "FROM academic_semesters "
                    "WHERE Status = 'Open' ORDER BY id DESC",
                    sqlConn
                );

                DataTable^ semesters = gcnew DataTable();
                adapter->Fill(semesters);

                semesters->Columns->Add(
                    "SemesterDisplay", String::typeid,
                    "AcademicYear + ' - ' + SemesterName"
                );

                loadingSemester = true;

                cboSemester->DataSource = semesters;
                cboSemester->DisplayMember = "SemesterDisplay";
                cboSemester->ValueMember = "id";
                cboSemester->SelectedIndex = -1;

                loadingSemester = false;

                if (semesters->Rows->Count == 0)
                    MessageBox::Show("There are no open academic semesters.");
            }
            catch (Exception^ ex)
            {
                loadingSemester = false;
                MessageBox::Show("Unable to load academic semesters: " + ex->Message);
            }
        }

        void cboSemester_SelectedIndexChanged(Object^ sender, EventArgs^ e)
        {
            if (loadingSemester || cboSemester->SelectedIndex < 0)
                return;

            DataRowView^ selected =
                dynamic_cast<DataRowView^>(cboSemester->SelectedItem);

            if (selected == nullptr)
                return;

            globalSemesterID = Convert::ToInt32(selected["id"]);

            selectedCourses->Rows->Clear();

            globalRegistrationID = 0;
            canModify = true;

            btnAddCourse->Enabled = true;
            btnRemoveCourse->Enabled = true;
            btnSubmit->Enabled = true;

            LoadExistingRegistration();
            LoadAvailableCourses();
        }

        void LoadExistingRegistration()
        {
            if (globalStudentID == 0 || globalSemesterID == 0)
                return;

            try
            {
                if (sqlConn->State == ConnectionState::Open)
                    sqlConn->Close();

                sqlConn->ConnectionString = ConnectionStr;
                sqlConn->Open();

                String^ query =
                    "SELECT id, Status FROM registrations "
                    "WHERE StudentId = @StudentId "
                    "AND AcademicSemesterId = @SemesterId";

                MySqlCommand^ cmd = gcnew MySqlCommand(query, sqlConn);

                cmd->Parameters->AddWithValue("@StudentId", globalStudentID);
                cmd->Parameters->AddWithValue("@SemesterId", globalSemesterID);

                MySqlDataReader^ reader = cmd->ExecuteReader();

                if (reader->Read())
                {
                    globalRegistrationID = Convert::ToInt32(reader["id"]);

                    String^ status = reader["Status"]->ToString();

                    if (status != "Draft")
                    {
                        canModify = false;

                        btnAddCourse->Enabled = false;
                        btnRemoveCourse->Enabled = false;
                        btnSubmit->Enabled = false;

                        MessageBox::Show(
                            "This registration is no longer a Draft. "
                            "You cannot modify it."
                        );
                    }
                }

                reader->Close();
                sqlConn->Close();

                if (globalRegistrationID > 0)
                {
                    LoadExistingCourses();
                }
            }
            catch (Exception^ ex)
            {
                if (sqlConn->State == ConnectionState::Open)
                    sqlConn->Close();

                MessageBox::Show(
                    "Unable to load existing registration: " + ex->Message
                );
            }
        }

        void LoadExistingCourses()
        {
            try
            {
                sqlConn->ConnectionString = ConnectionStr;

                String^ query =
                    "SELECT c.id AS CourseId, c.CourseCode, "
                    "c.CourseTitle, c.CourseCredit AS Credits "
                    "FROM registration_courses rc "
                    "INNER JOIN courses c ON rc.CourseId = c.id "
                    "WHERE rc.RegistrationId = @RegistrationId "
                    "ORDER BY c.CourseCode";

                MySqlCommand^ cmd = gcnew MySqlCommand(query, sqlConn);

                cmd->Parameters->AddWithValue(
                    "@RegistrationId", globalRegistrationID
                );

                MySqlDataAdapter^ adapter = gcnew MySqlDataAdapter(cmd);

                DataTable^ existingCourses = gcnew DataTable();
                adapter->Fill(existingCourses);

                for each (DataRow ^ row in existingCourses->Rows)
                {
                    DataRow^ newRow = selectedCourses->NewRow();

                    newRow["CourseId"] = row["CourseId"];
                    newRow["CourseCode"] = row["CourseCode"];
                    newRow["CourseTitle"] = row["CourseTitle"];
                    newRow["Credits"] = row["Credits"];

                    selectedCourses->Rows->Add(newRow);
                }
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(
                    "Unable to load registered courses: " + ex->Message
                );
            }
        }

        void LoadAvailableCourses()
        {
            if (globalStudentID == 0 || globalSemesterID == 0)
                return;

            try
            {
                if (sqlConn->State == ConnectionState::Open)
                    sqlConn->Close();

                sqlConn->ConnectionString = ConnectionStr;

                String^ query =
                    "SELECT c.id AS CourseId, c.CourseCode, "
                    "c.CourseTitle, c.CourseCredit AS Credits "
                    "FROM courses c "
                    "INNER JOIN student s ON c.Programme = s.ProgrammeId "
                    "INNER JOIN academic_semesters a "
                    "ON c.Semester = a.SemesterName "
                    "WHERE s.id = @StudentId "
                    "AND a.id = @SemesterId "
                    "AND a.Status = 'Open' "
                    "AND NOT EXISTS ("
                    "SELECT 1 FROM registration_courses rc "
                    "INNER JOIN registrations r ON rc.RegistrationId = r.id "
                    "WHERE r.StudentId = s.id "
                    "AND r.AcademicSemesterId = a.id "
                    "AND rc.CourseId = c.id) "
                    "ORDER BY c.CourseCode";

                MySqlCommand^ cmd = gcnew MySqlCommand(query, sqlConn);

                cmd->Parameters->AddWithValue("@StudentId", globalStudentID);
                cmd->Parameters->AddWithValue("@SemesterId", globalSemesterID);

                MySqlDataAdapter^ adapter = gcnew MySqlDataAdapter(cmd);

                DataTable^ courses = gcnew DataTable();
                adapter->Fill(courses);

                dgvAvailableCourses->DataSource = courses;

                if (dgvAvailableCourses->Columns->Contains("CourseId"))
                    dgvAvailableCourses->Columns["CourseId"]->Visible = false;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show("Unable to load courses: " + ex->Message);
            }
        }

        void btnAddCourse_Click(Object^ sender, EventArgs^ e)
        {
            if (!canModify)
                return;

            if (dgvAvailableCourses->SelectedRows->Count == 0)
            {
                MessageBox::Show("Please select a course first.");
                return;
            }

            DataGridViewRow^ selectedRow =
                dgvAvailableCourses->SelectedRows[0];

            int courseId = Convert::ToInt32(
                selectedRow->Cells["CourseId"]->Value
            );

            for each (DataRow ^ row in selectedCourses->Rows)
            {
                if (Convert::ToInt32(row["CourseId"]) == courseId)
                {
                    MessageBox::Show("This course has already been selected.");
                    return;
                }
            }

            DataRow^ newRow = selectedCourses->NewRow();

            newRow["CourseId"] = courseId;
            newRow["CourseCode"] = selectedRow->Cells["CourseCode"]->Value;
            newRow["CourseTitle"] = selectedRow->Cells["CourseTitle"]->Value;
            newRow["Credits"] = selectedRow->Cells["Credits"]->Value;

            selectedCourses->Rows->Add(newRow);
        }

        void btnRemoveCourse_Click(Object^ sender, EventArgs^ e)
        {
            if (!canModify)
                return;

            if (dgvSelectedCourses->SelectedRows->Count == 0)
            {
                MessageBox::Show("Please select a course to remove.");
                return;
            }

            int rowIndex = dgvSelectedCourses->SelectedRows[0]->Index;

            if (rowIndex >= 0 && rowIndex < selectedCourses->Rows->Count)
            {
                selectedCourses->Rows->RemoveAt(rowIndex);
            }
        }

        void btnSubmit_Click(Object^ sender, EventArgs^ e)
        {
            if (!canModify)
            {
                MessageBox::Show("This registration cannot be modified.");
                return;
            }

            if (globalStudentID == 0 || globalSemesterID == 0)
            {
                MessageBox::Show("Student or semester information is missing.");
                return;
            }

           

            MySqlTransaction^ transaction = nullptr;

            try
            {
                sqlConn->ConnectionString = ConnectionStr;
                sqlConn->Open();

                transaction = sqlConn->BeginTransaction();

                MySqlCommand^ checkCmd = gcnew MySqlCommand(
                    "SELECT id, Status FROM registrations "
                    "WHERE StudentId = @StudentId "
                    "AND AcademicSemesterId = @SemesterId "
                    "FOR UPDATE",
                    sqlConn,
                    transaction
                );

                checkCmd->Parameters->AddWithValue("@StudentId", globalStudentID);
                checkCmd->Parameters->AddWithValue("@SemesterId", globalSemesterID);

                MySqlDataReader^ reader = checkCmd->ExecuteReader();

                int registrationId = 0;
                String^ registrationStatus = "";

                if (reader->Read())
                {
                    registrationId = Convert::ToInt32(reader["id"]);
                    registrationStatus = reader["Status"]->ToString();
                }

                reader->Close();

                if (registrationId > 0 && registrationStatus != "Draft")
                {
                    transaction->Rollback();
                    MessageBox::Show(
                        "This registration is no longer a Draft and cannot be changed."
                    );
                    return;
                }
                if (registrationId == 0 && selectedCourses->Rows->Count == 0)
                {
                    transaction->Rollback();

                    MessageBox::Show(
                        "Please select at least one course for a new registration."
                    );

                    return;
                }

                if (registrationId == 0)
                {
                    MySqlCommand^ insertCmd = gcnew MySqlCommand(
                        "INSERT INTO registrations "
                        "(StudentId, AcademicSemesterId, RegistrationDate, Status) "
                        "VALUES (@StudentId, @SemesterId, @RegDate, 'Draft')",
                        sqlConn,
                        transaction
                    );

                    insertCmd->Parameters->AddWithValue(
                        "@StudentId", globalStudentID
                    );

                    insertCmd->Parameters->AddWithValue(
                        "@SemesterId", globalSemesterID
                    );

                    insertCmd->Parameters->AddWithValue(
                        "@RegDate", DateTime::Today.ToString("yyyy-MM-dd")
                    );

                    insertCmd->ExecuteNonQuery();

                    registrationId = Convert::ToInt32(insertCmd->LastInsertedId);
                }
                else
                {
                    MySqlCommand^ deleteCmd = gcnew MySqlCommand(
                        "DELETE FROM registration_courses "
                        "WHERE RegistrationId = @RegistrationId",
                        sqlConn,
                        transaction
                    );

                    deleteCmd->Parameters->AddWithValue(
                        "@RegistrationId", registrationId
                    );

                    deleteCmd->ExecuteNonQuery();
                }

                for each (DataRow ^ row in selectedCourses->Rows)
                {
                    MySqlCommand^ courseCmd = gcnew MySqlCommand(
                        "INSERT INTO registration_courses "
                        "(RegistrationId, CourseId) "
                        "VALUES (@RegistrationId, @CourseId)",
                        sqlConn,
                        transaction
                    );

                    courseCmd->Parameters->AddWithValue(
                        "@RegistrationId", registrationId
                    );

                    courseCmd->Parameters->AddWithValue(
                        "@CourseId", row["CourseId"]
                    );

                    courseCmd->ExecuteNonQuery();
                }

                transaction->Commit();

                globalRegistrationID = registrationId;

                MessageBox::Show(
                    "Your course registration has been saved successfully."
                );

                LoadAvailableCourses();
            }
            catch (Exception^ ex)
            {
                if (transaction != nullptr)
                    transaction->Rollback();

                MessageBox::Show(
                    "Unable to save registration changes: " + ex->Message
                );
            }
            finally
            {
                if (sqlConn->State == ConnectionState::Open)
                    sqlConn->Close();
            }
        }

        void btnCancel_Click(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}
