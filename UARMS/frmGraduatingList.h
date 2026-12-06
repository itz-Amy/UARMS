
#pragma once

#include "DatabaseConfig.h"
#include "GradeCalculator.h"
#include "Person.h"
#include "GraduationRules.h"

namespace UARMS {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Drawing::Printing;
    using namespace MySql::Data::MySqlClient;

    public ref class frmGraduatingList :
        public System::Windows::Forms::Form
    {
    public:

        frmGraduatingList(void)
        {
            InitializeComponent();
            ConnectEvents();
        }

        frmGraduatingList(Person^ user)
        {
            InitializeComponent();

            currentUser = user;

            ConnectEvents();
        }

    protected:

        ~frmGraduatingList()
        {
            if (components)
            {
                delete components;
            }
        }

    private:

        Person^ currentUser = nullptr;
        PrintDocument^ graduatingDocument = nullptr;

        int printRowIndex = 0;

        String^ reportFilters = "";

        System::Windows::Forms::Label^ lblTitle;
        System::Windows::Forms::Label^ lblProgramme;
        System::Windows::Forms::Label^ lblGraduationYear;
        System::Windows::Forms::Label^ lblClassification;
        System::Windows::Forms::Label^ lblTotalQualified;

        System::Windows::Forms::ComboBox^ cboProgramme;
        System::Windows::Forms::ComboBox^ cboGraduationYear;
        System::Windows::Forms::ComboBox^ cboClassification;

        System::Windows::Forms::Button^ btnGenerate;
        System::Windows::Forms::Button^ btnPrint;
        System::Windows::Forms::Button^ btnClear;
        System::Windows::Forms::Button^ btnCancel;

        System::Windows::Forms::DataGridView^ dgvGraduatingList;

        System::Windows::Forms::TextBox^ txtTotalQualified;

        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code

        void InitializeComponent(void)
        {
            this->lblTitle = (gcnew System::Windows::Forms::Label());
            this->lblProgramme = (gcnew System::Windows::Forms::Label());
            this->lblGraduationYear = (gcnew System::Windows::Forms::Label());
            this->lblClassification = (gcnew System::Windows::Forms::Label());
            this->lblTotalQualified = (gcnew System::Windows::Forms::Label());
            this->cboProgramme = (gcnew System::Windows::Forms::ComboBox());
            this->cboGraduationYear = (gcnew System::Windows::Forms::ComboBox());
            this->cboClassification = (gcnew System::Windows::Forms::ComboBox());
            this->btnGenerate = (gcnew System::Windows::Forms::Button());
            this->btnPrint = (gcnew System::Windows::Forms::Button());
            this->btnClear = (gcnew System::Windows::Forms::Button());
            this->btnCancel = (gcnew System::Windows::Forms::Button());
            this->dgvGraduatingList = (gcnew System::Windows::Forms::DataGridView());
            this->txtTotalQualified = (gcnew System::Windows::Forms::TextBox());
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvGraduatingList))->BeginInit();
            this->SuspendLayout();
            // 
            // lblTitle
            // 
            this->lblTitle->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20, System::Drawing::FontStyle::Bold));
            this->lblTitle->Location = System::Drawing::Point(30, 20);
            this->lblTitle->Name = L"lblTitle";
            this->lblTitle->Size = System::Drawing::Size(1030, 50);
            this->lblTitle->TabIndex = 0;
            this->lblTitle->Text = L"Graduating List and Degree Classification";
            this->lblTitle->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            // 
            // lblProgramme
            // 
            this->lblProgramme->AutoSize = true;
            this->lblProgramme->Location = System::Drawing::Point(35, 90);
            this->lblProgramme->Name = L"lblProgramme";
            this->lblProgramme->Size = System::Drawing::Size(146, 29);
            this->lblProgramme->TabIndex = 1;
            this->lblProgramme->Text = L"Programme:";
            // 
            // lblGraduationYear
            // 
            this->lblGraduationYear->AutoSize = true;
            this->lblGraduationYear->Location = System::Drawing::Point(35, 140);
            this->lblGraduationYear->Name = L"lblGraduationYear";
            this->lblGraduationYear->Size = System::Drawing::Size(194, 29);
            this->lblGraduationYear->TabIndex = 2;
            this->lblGraduationYear->Text = L"Graduation Year:";
            // 
            // lblClassification
            // 
            this->lblClassification->AutoSize = true;
            this->lblClassification->Location = System::Drawing::Point(35, 190);
            this->lblClassification->Name = L"lblClassification";
            this->lblClassification->Size = System::Drawing::Size(248, 29);
            this->lblClassification->TabIndex = 3;
            this->lblClassification->Text = L"Degree Classification:";
            // 
            // lblTotalQualified
            // 
            this->lblTotalQualified->AutoSize = true;
            this->lblTotalQualified->Location = System::Drawing::Point(35, 575);
            this->lblTotalQualified->Name = L"lblTotalQualified";
            this->lblTotalQualified->Size = System::Drawing::Size(277, 29);
            this->lblTotalQualified->TabIndex = 4;
            this->lblTotalQualified->Text = L"Total Qualified Students:";
            // 
            // cboProgramme
            // 
            this->cboProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cboProgramme->Location = System::Drawing::Point(282, 87);
            this->cboProgramme->Name = L"cboProgramme";
            this->cboProgramme->Size = System::Drawing::Size(790, 37);
            this->cboProgramme->TabIndex = 5;
            // 
            // cboGraduationYear
            // 
            this->cboGraduationYear->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cboGraduationYear->Location = System::Drawing::Point(282, 137);
            this->cboGraduationYear->Name = L"cboGraduationYear";
            this->cboGraduationYear->Size = System::Drawing::Size(790, 37);
            this->cboGraduationYear->TabIndex = 6;
            // 
            // cboClassification
            // 
            this->cboClassification->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cboClassification->Location = System::Drawing::Point(282, 190);
            this->cboClassification->Name = L"cboClassification";
            this->cboClassification->Size = System::Drawing::Size(790, 37);
            this->cboClassification->TabIndex = 7;
            // 
            // btnGenerate
            // 
            this->btnGenerate->Location = System::Drawing::Point(145, 245);
            this->btnGenerate->Name = L"btnGenerate";
            this->btnGenerate->Size = System::Drawing::Size(185, 44);
            this->btnGenerate->TabIndex = 8;
            this->btnGenerate->Text = L"Generate List";
            this->btnGenerate->UseVisualStyleBackColor = true;
            // 
            // btnPrint
            // 
            this->btnPrint->Enabled = false;
            this->btnPrint->Location = System::Drawing::Point(350, 245);
            this->btnPrint->Name = L"btnPrint";
            this->btnPrint->Size = System::Drawing::Size(185, 44);
            this->btnPrint->TabIndex = 9;
            this->btnPrint->Text = L"Print List";
            this->btnPrint->UseVisualStyleBackColor = true;
            // 
            // btnClear
            // 
            this->btnClear->Location = System::Drawing::Point(555, 245);
            this->btnClear->Name = L"btnClear";
            this->btnClear->Size = System::Drawing::Size(185, 44);
            this->btnClear->TabIndex = 10;
            this->btnClear->Text = L"Clear";
            this->btnClear->UseVisualStyleBackColor = true;
            // 
            // btnCancel
            // 
            this->btnCancel->Location = System::Drawing::Point(760, 245);
            this->btnCancel->Name = L"btnCancel";
            this->btnCancel->Size = System::Drawing::Size(185, 44);
            this->btnCancel->TabIndex = 11;
            this->btnCancel->Text = L"Cancel";
            this->btnCancel->UseVisualStyleBackColor = true;
            // 
            // dgvGraduatingList
            // 
            this->dgvGraduatingList->AllowUserToAddRows = false;
            this->dgvGraduatingList->AllowUserToDeleteRows = false;
            this->dgvGraduatingList->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->dgvGraduatingList->ColumnHeadersHeight = 34;
            this->dgvGraduatingList->Location = System::Drawing::Point(35, 315);
            this->dgvGraduatingList->MultiSelect = false;
            this->dgvGraduatingList->Name = L"dgvGraduatingList";
            this->dgvGraduatingList->ReadOnly = true;
            this->dgvGraduatingList->RowHeadersVisible = false;
            this->dgvGraduatingList->RowHeadersWidth = 62;
            this->dgvGraduatingList->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dgvGraduatingList->Size = System::Drawing::Size(1025, 235);
            this->dgvGraduatingList->TabIndex = 12;
            // 
            // txtTotalQualified
            // 
            this->txtTotalQualified->Location = System::Drawing::Point(318, 569);
            this->txtTotalQualified->Name = L"txtTotalQualified";
            this->txtTotalQualified->ReadOnly = true;
            this->txtTotalQualified->Size = System::Drawing::Size(150, 35);
            this->txtTotalQualified->TabIndex = 13;
            this->txtTotalQualified->Text = L"0";
            // 
            // frmGraduatingList
            // 
            this->BackColor = System::Drawing::SystemColors::Control;
            this->ClientSize = System::Drawing::Size(1100, 630);
            this->Controls->Add(this->lblTitle);
            this->Controls->Add(this->lblProgramme);
            this->Controls->Add(this->lblGraduationYear);
            this->Controls->Add(this->lblClassification);
            this->Controls->Add(this->lblTotalQualified);
            this->Controls->Add(this->cboProgramme);
            this->Controls->Add(this->cboGraduationYear);
            this->Controls->Add(this->cboClassification);
            this->Controls->Add(this->btnGenerate);
            this->Controls->Add(this->btnPrint);
            this->Controls->Add(this->btnClear);
            this->Controls->Add(this->btnCancel);
            this->Controls->Add(this->dgvGraduatingList);
            this->Controls->Add(this->txtTotalQualified);
            this->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12));
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->Name = L"frmGraduatingList";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"Graduating List";
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvGraduatingList))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();

        }

#pragma endregion

private:

    void ConnectEvents()
    {
        this->Load += gcnew System::EventHandler(
            this, &frmGraduatingList::frmGraduatingList_Load);

        btnGenerate->Click += gcnew System::EventHandler(
            this, &frmGraduatingList::btnGenerate_Click);

        btnPrint->Click += gcnew System::EventHandler(
            this, &frmGraduatingList::btnPrint_Click);

        btnClear->Click += gcnew System::EventHandler(
            this, &frmGraduatingList::btnClear_Click);

        btnCancel->Click += gcnew System::EventHandler(
            this, &frmGraduatingList::btnCancel_Click);

        cboProgramme->SelectedIndexChanged +=
            gcnew System::EventHandler(
                this, &frmGraduatingList::FiltersChanged);

        cboGraduationYear->SelectedIndexChanged +=
            gcnew System::EventHandler(
                this, &frmGraduatingList::FiltersChanged);

        cboClassification->SelectedIndexChanged +=
            gcnew System::EventHandler(
                this, &frmGraduatingList::FiltersChanged);
    }

    DataTable^ GetData(MySqlCommand^ cmd)
    {
        MySqlConnection^ conn =
            gcnew MySqlConnection(
                DatabaseConfig::GetConnectionString());

        try
        {
            cmd->Connection = conn;
            conn->Open();

            DataTable^ dt = gcnew DataTable();

            MySqlDataAdapter^ da =
                gcnew MySqlDataAdapter(cmd);

            da->Fill(dt);

            return dt;
        }
        finally
        {
            conn->Close();
        }
    }

    // Populate the programme dropdown
    void LoadProgrammes()
    {
        MySqlCommand^ cmd = gcnew MySqlCommand(
            "SELECT id, Programme "
            "FROM programmes "
            "ORDER BY Programme");

        DataTable^ dt = GetData(cmd);

        DataRow^ allRow = dt->NewRow();

        allRow["id"] = 0;
        allRow["Programme"] = "All Programmes";

        dt->Rows->InsertAt(allRow, 0);

        cboProgramme->DisplayMember = "Programme";
        cboProgramme->ValueMember = "id";
        cboProgramme->DataSource = dt;

        cboProgramme->SelectedIndex = 0;
    }

    // Populate the expected graduation year dropdown
    void LoadGraduationYears()
    {
        cboGraduationYear->Items->Clear();

        cboGraduationYear->Items->Add("All Years");

        MySqlCommand^ cmd = gcnew MySqlCommand(
            "SELECT DISTINCT "
            "(YearAdmitted + 4) AS GraduationYear "
            "FROM student "
            "ORDER BY GraduationYear DESC");

        DataTable^ dt = GetData(cmd);

        for each (DataRow ^ row in dt->Rows)
        {
            cboGraduationYear->Items->Add(
                Convert::ToString(row["GraduationYear"]));
        }

        cboGraduationYear->SelectedIndex = 0;
    }

    // Populate degree classifications
    void LoadClassifications()
    {
        cboClassification->Items->Clear();

        cboClassification->Items->Add(
            "All Classifications");

        cboClassification->Items->Add(
            "Summa Cum Laude");

        cboClassification->Items->Add(
            "Magna Cum Laude");

        cboClassification->Items->Add(
            "Cum Laude");

        cboClassification->Items->Add(
            "Bachelor's Degree");

        cboClassification->SelectedIndex = 0;
    }

    // Reset the report
    void ResetList()
    {
        dgvGraduatingList->DataSource = nullptr;

        txtTotalQualified->Text = "0";

        btnPrint->Enabled = false;

        if (cboProgramme->Items->Count > 0)
        {
            cboProgramme->SelectedIndex = 0;
        }

        if (cboGraduationYear->Items->Count > 0)
        {
            cboGraduationYear->SelectedIndex = 0;
        }

        if (cboClassification->Items->Count > 0)
        {
            cboClassification->SelectedIndex = 0;
        }
    }


    void GenerateGraduatingList()
    {
        dgvGraduatingList->DataSource = nullptr;

        txtTotalQualified->Text = "0";
        btnPrint->Enabled = false;

        if (currentUser == nullptr ||
            currentUser->GetRole() != "Admin")
        {
            MessageBox::Show("Access denied.");
            return;
        }

        int programmeId = Convert::ToInt32(
            cboProgramme->SelectedValue);

        String^ selectedYear =
            cboGraduationYear->Text;

        String^ selectedClassification =
            cboClassification->Text;

        MySqlCommand^ cmd = gcnew MySqlCommand(
            "SELECT s.id AS StudentId, "
            "s.IndexNumber, "
            "CONCAT(p.FirstName, ' ', p.LastName) "
            "AS StudentName, "
            "pr.Programme, "
            "s.YearAdmitted, "

            "SUM(c.CourseCredit) AS AttemptedCredits, "

            "SUM(c.CourseCredit * g.GradePoint) "
            "AS TotalQualityPoints, "

            "(SELECT COALESCE(SUM(c2.CourseCredit), 0) "
            "FROM courses c2 "
            "WHERE EXISTS ( "
            "SELECT 1 FROM registration_courses rc2 "
            "INNER JOIN registrations r2 "
            "ON rc2.RegistrationId = r2.id "
            "INNER JOIN student_grades g2 "
            "ON g2.RegistrationCourseId = rc2.id "
            "WHERE r2.StudentId = s.id "
            "AND rc2.CourseId = c2.id "
            "AND r2.Status = 'Submitted' "
            "AND g2.GradeStatus = 'Published' "
            "AND g2.GradePoint > 0 "
            "AND g2.Score IS NOT NULL "
            "AND g2.LetterGrade IS NOT NULL "
            ")) AS EarnedCredits "

            "FROM student s "

            "INNER JOIN person p "
            "ON s.PersonId = p.id "

            "INNER JOIN programmes pr "
            "ON s.ProgrammeId = pr.id "

            "INNER JOIN registrations r "
            "ON r.StudentId = s.id "

            "INNER JOIN registration_courses rc "
            "ON rc.RegistrationId = r.id "

            "INNER JOIN courses c "
            "ON rc.CourseId = c.id "

            "INNER JOIN student_grades g "
            "ON g.RegistrationCourseId = rc.id "

            "WHERE r.Status = 'Submitted' "
            "AND g.GradeStatus = 'Published' "
            "AND g.Score IS NOT NULL "
            "AND g.LetterGrade IS NOT NULL "
            "AND g.GradePoint IS NOT NULL");

        if (programmeId != 0)
        {
            cmd->CommandText +=
                " AND s.ProgrammeId = @programmeId";

            cmd->Parameters->AddWithValue(
                "@programmeId", programmeId);
        }

        cmd->CommandText +=
            " GROUP BY s.id, s.IndexNumber, "
            "p.FirstName, p.LastName, "
            "pr.Programme, s.YearAdmitted "
            " ORDER BY StudentName";

        DataTable^ records = GetData(cmd);

        DataTable^ results = gcnew DataTable();

        results->Columns->Add("IndexNumber",
            String::typeid);

        results->Columns->Add("StudentName",
            String::typeid);

        results->Columns->Add("Programme",
            String::typeid);

        results->Columns->Add("GraduationYear",
            Int32::typeid);

        results->Columns->Add("Credits",
            Double::typeid);

        results->Columns->Add("CGPA",
            Double::typeid);

        results->Columns->Add("Classification",
            String::typeid);

        for each (DataRow ^ row in records->Rows)
        {
            double attemptedCredits =
                Convert::ToDouble(
                    row["AttemptedCredits"]);

            double earnedCredits =
                Convert::ToDouble(
                    row["EarnedCredits"]);

            double qualityPoints =
                Convert::ToDouble(
                    row["TotalQualityPoints"]);

            if (attemptedCredits <= 0)
            {
                continue;
            }

            double cgpa =
                GradeCalculator::CalculateGPA(
                    qualityPoints,
                    attemptedCredits);

            cgpa = Math::Round(cgpa, 2);

            if (!GraduationRules::IsQualified(
                cgpa, earnedCredits))
            {
                continue;
            }

            int yearAdmitted =
                Convert::ToInt32(
                    row["YearAdmitted"]);

            int graduationYear =
                GraduationRules::
                GetExpectedGraduationYear(yearAdmitted);

            String^ classification =
                GraduationRules::GetClassification(cgpa);

            if (selectedYear != "All Years" &&
                selectedYear != graduationYear.ToString())
            {
                continue;
            }

            if (selectedClassification !=
                "All Classifications" &&
                selectedClassification != classification)
            {
                continue;
            }

            DataRow^ resultRow = results->NewRow();

            resultRow["IndexNumber"] =
                row["IndexNumber"];

            resultRow["StudentName"] =
                row["StudentName"];

            resultRow["Programme"] =
                row["Programme"];

            resultRow["GraduationYear"] =
                graduationYear;

            resultRow["Credits"] =
                earnedCredits;

            resultRow["CGPA"] = cgpa;

            resultRow["Classification"] =
                classification;

            results->Rows->Add(resultRow);
        }

        dgvGraduatingList->AutoGenerateColumns = true;

        dgvGraduatingList->DataSource = results;

        dgvGraduatingList->Columns["IndexNumber"]
            ->HeaderText = "Index Number";

        dgvGraduatingList->Columns["StudentName"]
            ->HeaderText = "Student Name";

        dgvGraduatingList->Columns["GraduationYear"]
            ->HeaderText = "Expected Graduation Year";

        dgvGraduatingList->ColumnHeadersDefaultCellStyle
            ->WrapMode = DataGridViewTriState::True;

        dgvGraduatingList->ColumnHeadersHeightSizeMode =
            DataGridViewColumnHeadersHeightSizeMode::AutoSize;



        dgvGraduatingList->Columns["Credits"]
            ->HeaderText = "Earned Credits";

        dgvGraduatingList->Columns["Classification"]
            ->HeaderText = "Degree Classification";

        dgvGraduatingList->Columns["CGPA"]
            ->DefaultCellStyle->Format = "F2";

        dgvGraduatingList->Columns["StudentName"]
            ->FillWeight = 130;

        dgvGraduatingList->Columns["Classification"]
            ->FillWeight = 150;

        dgvGraduatingList->Columns["CGPA"]
            ->FillWeight = 60;

        dgvGraduatingList->DefaultCellStyle->WrapMode =
            DataGridViewTriState::True;

        dgvGraduatingList->AutoSizeRowsMode =
            DataGridViewAutoSizeRowsMode::AllCells;

        txtTotalQualified->Text =
            results->Rows->Count.ToString();

        dgvGraduatingList->ClearSelection();
        reportFilters =
            "Programme: " + cboProgramme->Text +
            "\nExpected Graduation Year: " +
            cboGraduationYear->Text +
            "\nClassification: " +
            cboClassification->Text;

        btnPrint->Enabled =
            results->Rows->Count > 0;

        if (results->Rows->Count == 0)
        {
            MessageBox::Show(
                "No students meet the graduation "
                "screening requirements for the "
                "selected filters.");
        }
    }


    void FiltersChanged(
        System::Object^ sender,
        System::EventArgs^ e)
    {
        dgvGraduatingList->DataSource = nullptr;

        txtTotalQualified->Text = "0";

        btnPrint->Enabled = false;

        reportFilters = "";
    }


    void BeginGraduatingPrint(
        System::Object^ sender,
        PrintEventArgs^ e)
    {
        printRowIndex = 0;
    }


    void PrintGraduatingPage(
        System::Object^ sender,
        PrintPageEventArgs^ e)
    {
        Graphics^ g = e->Graphics;

        System::Drawing::Font^ titleFont =
            gcnew System::Drawing::Font(
                "Arial", 20, FontStyle::Bold);

        System::Drawing::Font^ headingFont =
            gcnew System::Drawing::Font(
                "Arial", 12, FontStyle::Bold);

        System::Drawing::Font^ bodyFont =
            gcnew System::Drawing::Font(
                "Arial", 10);

        System::Drawing::Font^ smallFont =
            gcnew System::Drawing::Font(
                "Arial", 9);

        StringFormat^ center = gcnew StringFormat();

        center->Alignment = StringAlignment::Center;

        int left = e->MarginBounds.Left;
        int right = e->MarginBounds.Right;
        int bottom = e->MarginBounds.Bottom;
        int width = e->MarginBounds.Width;

        int y = e->MarginBounds.Top;

        try
        {
            // UNIVERSITY HEADING

            g->DrawString(
                "ASHESI UNIVERSITY",
                titleFont,
                Brushes::Maroon,
                RectangleF(left, y, width, 35),
                center);

            y += 40;

            g->DrawString(
                "GRADUATING LIST AND DEGREE CLASSIFICATION",
                headingFont,
                Brushes::Black,
                RectangleF(left, y, width, 30),
                center);

            y += 40;

            g->DrawLine(
                Pens::Maroon, left, y, right, y);

            y += 15;

            // REPORT FILTERS

            SizeF filterSize = g->MeasureString(
                reportFilters, bodyFont, width);

            g->DrawString(
                reportFilters,
                bodyFont,
                Brushes::Black,
                RectangleF(
                    left, y, width,
                    filterSize.Height + 5));

            y += (int)Math::Ceiling(
                filterSize.Height) + 15;

            g->DrawString(
                "Date Generated: " +
                DateTime::Now.ToString("dd MMMM yyyy"),
                bodyFont,
                Brushes::Black,
                left, y);

            y += 25;

            g->DrawString(
                "Provisionally Qualified Students: " +
                txtTotalQualified->Text,
                headingFont,
                Brushes::Black,
                left, y);

            y += 30;

            g->DrawLine(
                Pens::Black, left, y, right, y);

            y += 10;

            // TABLE COLUMN WIDTHS

            array<int>^ columnWidths = gcnew array<int>
            {
                (int)(width * 0.13),
                    (int)(width * 0.19),
                    (int)(width * 0.18),
                    (int)(width * 0.10),
                    (int)(width * 0.08),
                    (int)(width * 0.08),
                    (int)(width * 0.24)
            };

            array<String^>^ headers = gcnew array<String^>
            {
                "Index Number",
                    "Student Name",
                    "Programme",
                    "Expected Year",
                    "Credits",
                    "CGPA",
                    "Classification"
            };

            array<String^>^ columns = gcnew array<String^>
            {
                "IndexNumber",
                    "StudentName",
                    "Programme",
                    "GraduationYear",
                    "Credits",
                    "CGPA",
                    "Classification"
            };

            // PRINT TABLE HEADINGS

            int x = left;

            for (int i = 0; i < headers->Length; i++)
            {
                g->FillRectangle(
                    Brushes::Gainsboro,
                    x, y, columnWidths[i], 40);

                g->DrawRectangle(
                    Pens::Gray,
                    x, y, columnWidths[i], 40);

                g->DrawString(
                    headers[i],
                    smallFont,
                    Brushes::Black,
                    RectangleF(
                        x + 4, y + 5,
                        columnWidths[i] - 8, 35));

                x += columnWidths[i];
            }

            y += 40;

            // PRINT STUDENT RECORDS

            while (printRowIndex <
                dgvGraduatingList->Rows->Count)
            {
                DataGridViewRow^ row =
                    dgvGraduatingList->Rows[printRowIndex];

                if (row->IsNewRow)
                {
                    printRowIndex++;
                    continue;
                }

                array<String^>^ values =
                    gcnew array<String^>(columns->Length);

                int rowHeight = 35;

                for (int i = 0; i < columns->Length; i++)
                {
                    if (columns[i] == "CGPA")
                    {
                        values[i] =
                            Convert::ToDouble(
                                row->Cells[columns[i]]->Value)
                            .ToString("F2");
                    }
                    else
                    {
                        values[i] = Convert::ToString(
                            row->Cells[columns[i]]->Value);
                    }

                    SizeF textSize = g->MeasureString(
                        values[i],
                        bodyFont,
                        columnWidths[i] - 8);

                    int neededHeight =
                        (int)Math::Ceiling(
                            textSize.Height) + 12;

                    rowHeight =
                        Math::Max(rowHeight, neededHeight);
                }

                if (y + rowHeight > bottom - 50)
                {
                    e->HasMorePages = true;
                    return;
                }

                x = left;

                for (int i = 0; i < columns->Length; i++)
                {
                    g->DrawRectangle(
                        Pens::Gray,
                        x, y,
                        columnWidths[i],
                        rowHeight);

                    g->DrawString(
                        values[i],
                        bodyFont,
                        Brushes::Black,
                        RectangleF(
                            x + 4, y + 5,
                            columnWidths[i] - 8,
                            rowHeight - 8));

                    x += columnWidths[i];
                }

                y += rowHeight;

                printRowIndex++;
            }

            // REPORT FOOTER

            g->DrawString(
                "Unofficial provisional graduation report - "
                "Generated by UARMS",
                smallFont,
                Brushes::Gray,
                RectangleF(
                    left, bottom - 25, width, 25),
                center);

            e->HasMorePages = false;
        }
        finally
        {
            delete center;
            delete titleFont;
            delete headingFont;
            delete bodyFont;
            delete smallFont;
        }
    }


    void btnPrint_Click(
        System::Object^ sender,
        System::EventArgs^ e)
    {
        if (currentUser == nullptr ||
            currentUser->GetRole() != "Admin")
        {
            MessageBox::Show("Access denied.");
            return;
        }

        if (dgvGraduatingList->Rows->Count == 0)
        {
            MessageBox::Show(
                "No graduating list available to print.");

            return;
        }

        PrintPreviewDialog^ preview = nullptr;

        try
        {
            graduatingDocument = gcnew PrintDocument();

            graduatingDocument->DocumentName =
                "Ashesi University - Graduating List";

            graduatingDocument->DefaultPageSettings
                ->Landscape = true;

            graduatingDocument->DefaultPageSettings
                ->Margins = gcnew Margins(50, 50, 50, 50);

            graduatingDocument->BeginPrint +=
                gcnew PrintEventHandler(
                    this,
                    &frmGraduatingList::BeginGraduatingPrint);

            graduatingDocument->PrintPage +=
                gcnew PrintPageEventHandler(
                    this,
                    &frmGraduatingList::PrintGraduatingPage);

            preview = gcnew PrintPreviewDialog();

            preview->Document = graduatingDocument;

            preview->Width = 1100;
            preview->Height = 750;

            preview->StartPosition =
                FormStartPosition::CenterScreen;

            preview->ShowDialog();
        }
        catch (Exception^ ex)
        {
            MessageBox::Show(
                "Unable to print graduating list: "
                + ex->Message);
        }
        finally
        {
            if (preview != nullptr)
            {
                delete preview;
            }

            if (graduatingDocument != nullptr)
            {
                delete graduatingDocument;

                graduatingDocument = nullptr;
            }
        }
    }



    void btnGenerate_Click(
        System::Object^ sender,
        System::EventArgs^ e)
    {
        try
        {
            GenerateGraduatingList();
        }
        catch (Exception^ ex)
        {
            MessageBox::Show(
                "Unable to generate graduating list: "
                + ex->Message);
        }
    }


    // Form Load event
    void frmGraduatingList_Load(
        System::Object^ sender,
        System::EventArgs^ e)
    {
        if (currentUser == nullptr ||
            currentUser->GetRole() != "Admin")
        {
            MessageBox::Show(
                "Access denied. Administrators only.");

            this->Close();
            return;
        }

        try
        {
            dgvGraduatingList->AutoGenerateColumns = true;

            lblGraduationYear->Text = "Graduation Year:";

            lblTotalQualified->Text =
                "Provisionally Qualified:";

            btnGenerate->Enabled = false;
            btnPrint->Enabled = false;

            LoadProgrammes();
            LoadGraduationYears();
            LoadClassifications();

            ResetList();
            btnGenerate->Enabled = true;
        }
        catch (Exception^ ex)
        {
            MessageBox::Show(
                "Unable to load report filters: "
                + ex->Message);
        }
    }

    // Clear button
    void btnClear_Click(
        System::Object^ sender,
        System::EventArgs^ e)
    {
        ResetList();
    }

    // Cancel button
    void btnCancel_Click(
        System::Object^ sender,
        System::EventArgs^ e)
    {
        this->Close();
    }


    };
}
