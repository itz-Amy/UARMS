#pragma once
#include "DatabaseConfig.h"
#include "Person.h"
#include "GradeCalculator.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;
	using namespace System::Drawing::Printing;

	/// <summary>
	/// Summary for frmTranscript
	/// </summary>
	public ref class frmTranscript : public System::Windows::Forms::Form
	{
	private:
		Person^ currentUser = nullptr;

		int selectedStudentId = 0;

		bool isLoading = false;

		PrintDocument^ transcriptDocument = nullptr;

		int printRowIndex = 0;

	public:
		frmTranscript(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

		frmTranscript(Person^ user)
		{
			InitializeComponent();

			currentUser = user;
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmTranscript()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblTitle;
	private: System::Windows::Forms::Label^ lblSearchIndex;
	private: System::Windows::Forms::Label^ lblStudentName;
	private: System::Windows::Forms::Label^ lblStudentNameValue;
	private: System::Windows::Forms::Label^ lblIndexNumber;
	private: System::Windows::Forms::Label^ lblIndexNumberValue;
	private: System::Windows::Forms::Label^ lblProgramme;
	private: System::Windows::Forms::Label^ lblProgrammeValue;
	private: System::Windows::Forms::Label^ lblYearAdmitted;
	private: System::Windows::Forms::Label^ lblYearAdmittedValue;
	private: System::Windows::Forms::Label^ lblSemester;
	private: System::Windows::Forms::Label^ lblTotalCredits;
	private: System::Windows::Forms::Label^ lblGPA;
	private: System::Windows::Forms::Label^ lblCGPA;
	private: System::Windows::Forms::TextBox^ txtIndexSearch;
	private: System::Windows::Forms::TextBox^ txtTotalCredits;
	private: System::Windows::Forms::TextBox^ txtGPA;
	private: System::Windows::Forms::TextBox^ txtCGPA;
	private: System::Windows::Forms::ComboBox^ cboSemester;
	private: System::Windows::Forms::Button^ btnSearch;
	private: System::Windows::Forms::Button^ btnPrint;
	private: System::Windows::Forms::Button^ btnClear;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::DataGridView^ dgvTranscript;



	protected:

	protected:














	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->lblTitle = (gcnew System::Windows::Forms::Label());
			this->lblSearchIndex = (gcnew System::Windows::Forms::Label());
			this->lblStudentName = (gcnew System::Windows::Forms::Label());
			this->lblStudentNameValue = (gcnew System::Windows::Forms::Label());
			this->lblIndexNumber = (gcnew System::Windows::Forms::Label());
			this->lblIndexNumberValue = (gcnew System::Windows::Forms::Label());
			this->lblProgramme = (gcnew System::Windows::Forms::Label());
			this->lblProgrammeValue = (gcnew System::Windows::Forms::Label());
			this->lblYearAdmitted = (gcnew System::Windows::Forms::Label());
			this->lblYearAdmittedValue = (gcnew System::Windows::Forms::Label());
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->lblTotalCredits = (gcnew System::Windows::Forms::Label());
			this->lblGPA = (gcnew System::Windows::Forms::Label());
			this->lblCGPA = (gcnew System::Windows::Forms::Label());
			this->txtIndexSearch = (gcnew System::Windows::Forms::TextBox());
			this->txtTotalCredits = (gcnew System::Windows::Forms::TextBox());
			this->txtGPA = (gcnew System::Windows::Forms::TextBox());
			this->txtCGPA = (gcnew System::Windows::Forms::TextBox());
			this->cboSemester = (gcnew System::Windows::Forms::ComboBox());
			this->btnSearch = (gcnew System::Windows::Forms::Button());
			this->btnPrint = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->dgvTranscript = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTranscript))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitle
			// 
			this->lblTitle->AutoSize = true;
			this->lblTitle->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblTitle->Location = System::Drawing::Point(350, 20);
			this->lblTitle->Name = L"lblTitle";
			this->lblTitle->Size = System::Drawing::Size(404, 46);
			this->lblTitle->TabIndex = 0;
			this->lblTitle->Text = L"Academic Transcript";
			// 
			// lblSearchIndex
			// 
			this->lblSearchIndex->AutoSize = true;
			this->lblSearchIndex->Location = System::Drawing::Point(35, 85);
			this->lblSearchIndex->Name = L"lblSearchIndex";
			this->lblSearchIndex->Size = System::Drawing::Size(170, 29);
			this->lblSearchIndex->TabIndex = 1;
			this->lblSearchIndex->Text = L"Index Number:";
			// 
			// lblStudentName
			// 
			this->lblStudentName->AutoSize = true;
			this->lblStudentName->Location = System::Drawing::Point(35, 145);
			this->lblStudentName->Name = L"lblStudentName";
			this->lblStudentName->Size = System::Drawing::Size(172, 29);
			this->lblStudentName->TabIndex = 2;
			this->lblStudentName->Text = L"Student Name:";
			// 
			// lblStudentNameValue
			// 
			this->lblStudentNameValue->AutoSize = true;
			this->lblStudentNameValue->Location = System::Drawing::Point(215, 145);
			this->lblStudentNameValue->Name = L"lblStudentNameValue";
			this->lblStudentNameValue->Size = System::Drawing::Size(0, 29);
			this->lblStudentNameValue->TabIndex = 3;
			// 
			// lblIndexNumber
			// 
			this->lblIndexNumber->AutoSize = true;
			this->lblIndexNumber->Location = System::Drawing::Point(35, 185);
			this->lblIndexNumber->Name = L"lblIndexNumber";
			this->lblIndexNumber->Size = System::Drawing::Size(170, 29);
			this->lblIndexNumber->TabIndex = 4;
			this->lblIndexNumber->Text = L"Index Number:";
			// 
			// lblIndexNumberValue
			// 
			this->lblIndexNumberValue->AutoSize = true;
			this->lblIndexNumberValue->Location = System::Drawing::Point(215, 185);
			this->lblIndexNumberValue->Name = L"lblIndexNumberValue";
			this->lblIndexNumberValue->Size = System::Drawing::Size(0, 29);
			this->lblIndexNumberValue->TabIndex = 5;
			// 
			// lblProgramme
			// 
			this->lblProgramme->AutoSize = true;
			this->lblProgramme->Location = System::Drawing::Point(580, 145);
			this->lblProgramme->Name = L"lblProgramme";
			this->lblProgramme->Size = System::Drawing::Size(146, 29);
			this->lblProgramme->TabIndex = 6;
			this->lblProgramme->Text = L"Programme:";
			// 
			// lblProgrammeValue
			// 
			this->lblProgrammeValue->AutoSize = true;
			this->lblProgrammeValue->Location = System::Drawing::Point(760, 145);
			this->lblProgrammeValue->Name = L"lblProgrammeValue";
			this->lblProgrammeValue->Size = System::Drawing::Size(0, 29);
			this->lblProgrammeValue->TabIndex = 7;
			// 
			// lblYearAdmitted
			// 
			this->lblYearAdmitted->AutoSize = true;
			this->lblYearAdmitted->Location = System::Drawing::Point(580, 185);
			this->lblYearAdmitted->Name = L"lblYearAdmitted";
			this->lblYearAdmitted->Size = System::Drawing::Size(171, 29);
			this->lblYearAdmitted->TabIndex = 8;
			this->lblYearAdmitted->Text = L"Year Admitted:";
			// 
			// lblYearAdmittedValue
			// 
			this->lblYearAdmittedValue->AutoSize = true;
			this->lblYearAdmittedValue->Location = System::Drawing::Point(760, 185);
			this->lblYearAdmittedValue->Name = L"lblYearAdmittedValue";
			this->lblYearAdmittedValue->Size = System::Drawing::Size(0, 29);
			this->lblYearAdmittedValue->TabIndex = 9;
			// 
			// lblSemester
			// 
			this->lblSemester->AutoSize = true;
			this->lblSemester->Location = System::Drawing::Point(35, 230);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Size = System::Drawing::Size(235, 29);
			this->lblSemester->TabIndex = 10;
			this->lblSemester->Text = L"Academic Semester:";
			// 
			// lblTotalCredits
			// 
			this->lblTotalCredits->AutoSize = true;
			this->lblTotalCredits->Location = System::Drawing::Point(35, 540);
			this->lblTotalCredits->Name = L"lblTotalCredits";
			this->lblTotalCredits->Size = System::Drawing::Size(157, 29);
			this->lblTotalCredits->TabIndex = 11;
			this->lblTotalCredits->Text = L"Total Credits:";
			// 
			// lblGPA
			// 
			this->lblGPA->AutoSize = true;
			this->lblGPA->Location = System::Drawing::Point(390, 540);
			this->lblGPA->Name = L"lblGPA";
			this->lblGPA->Size = System::Drawing::Size(68, 29);
			this->lblGPA->TabIndex = 12;
			this->lblGPA->Text = L"GPA:";
			// 
			// lblCGPA
			// 
			this->lblCGPA->AutoSize = true;
			this->lblCGPA->Location = System::Drawing::Point(745, 540);
			this->lblCGPA->Name = L"lblCGPA";
			this->lblCGPA->Size = System::Drawing::Size(85, 29);
			this->lblCGPA->TabIndex = 13;
			this->lblCGPA->Text = L"CGPA:";
			// 
			// txtIndexSearch
			// 
			this->txtIndexSearch->Location = System::Drawing::Point(200, 80);
			this->txtIndexSearch->Name = L"txtIndexSearch";
			this->txtIndexSearch->Size = System::Drawing::Size(360, 35);
			this->txtIndexSearch->TabIndex = 14;
			// 
			// txtTotalCredits
			// 
			this->txtTotalCredits->Location = System::Drawing::Point(190, 535);
			this->txtTotalCredits->Name = L"txtTotalCredits";
			this->txtTotalCredits->ReadOnly = true;
			this->txtTotalCredits->Size = System::Drawing::Size(150, 35);
			this->txtTotalCredits->TabIndex = 15;
			// 
			// txtGPA
			// 
			this->txtGPA->Location = System::Drawing::Point(465, 535);
			this->txtGPA->Name = L"txtGPA";
			this->txtGPA->ReadOnly = true;
			this->txtGPA->Size = System::Drawing::Size(150, 35);
			this->txtGPA->TabIndex = 16;
			// 
			// txtCGPA
			// 
			this->txtCGPA->Location = System::Drawing::Point(835, 535);
			this->txtCGPA->Name = L"txtCGPA";
			this->txtCGPA->ReadOnly = true;
			this->txtCGPA->Size = System::Drawing::Size(150, 35);
			this->txtCGPA->TabIndex = 17;
			// 
			// cboSemester
			// 
			this->cboSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboSemester->FormattingEnabled = true;
			this->cboSemester->Location = System::Drawing::Point(270, 225);
			this->cboSemester->Name = L"cboSemester";
			this->cboSemester->Size = System::Drawing::Size(795, 37);
			this->cboSemester->TabIndex = 18;
			this->cboSemester->SelectedIndexChanged += gcnew System::EventHandler(this, &frmTranscript::cboSemester_SelectedIndexChanged);
			// 
			// btnSearch
			// 
			this->btnSearch->Location = System::Drawing::Point(580, 80);
			this->btnSearch->Name = L"btnSearch";
			this->btnSearch->Size = System::Drawing::Size(145, 36);
			this->btnSearch->TabIndex = 19;
			this->btnSearch->Text = L"Search";
			this->btnSearch->UseVisualStyleBackColor = true;
			this->btnSearch->Click += gcnew System::EventHandler(this, &frmTranscript::btnSearch_Click);
			// 
			// btnPrint
			// 
			this->btnPrint->Location = System::Drawing::Point(260, 600);
			this->btnPrint->Name = L"btnPrint";
			this->btnPrint->Size = System::Drawing::Size(185, 44);
			this->btnPrint->TabIndex = 20;
			this->btnPrint->Text = L"Print Transcript";
			this->btnPrint->UseVisualStyleBackColor = true;
			this->btnPrint->Click += gcnew System::EventHandler(this, &frmTranscript::btnPrint_Click);
			// 
			// btnClear
			// 
			this->btnClear->Location = System::Drawing::Point(465, 600);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(185, 44);
			this->btnClear->TabIndex = 21;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmTranscript::btnClear_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(670, 600);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(185, 44);
			this->btnCancel->TabIndex = 22;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmTranscript::btnCancel_Click);
			// 
			// dgvTranscript
			// 
			this->dgvTranscript->AllowUserToAddRows = false;
			this->dgvTranscript->AllowUserToDeleteRows = false;
			this->dgvTranscript->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvTranscript->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvTranscript->Location = System::Drawing::Point(35, 285);
			this->dgvTranscript->MultiSelect = false;
			this->dgvTranscript->Name = L"dgvTranscript";
			this->dgvTranscript->ReadOnly = true;
			this->dgvTranscript->RowHeadersVisible = false;
			this->dgvTranscript->RowHeadersWidth = 62;
			this->dgvTranscript->RowTemplate->Height = 28;
			this->dgvTranscript->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvTranscript->Size = System::Drawing::Size(1030, 230);
			this->dgvTranscript->TabIndex = 23;
			// 
			// frmTranscript
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(14, 29);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1708, 1006);
			this->Controls->Add(this->dgvTranscript);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnPrint);
			this->Controls->Add(this->btnSearch);
			this->Controls->Add(this->cboSemester);
			this->Controls->Add(this->txtCGPA);
			this->Controls->Add(this->txtGPA);
			this->Controls->Add(this->txtTotalCredits);
			this->Controls->Add(this->txtIndexSearch);
			this->Controls->Add(this->lblCGPA);
			this->Controls->Add(this->lblGPA);
			this->Controls->Add(this->lblTotalCredits);
			this->Controls->Add(this->lblSemester);
			this->Controls->Add(this->lblYearAdmittedValue);
			this->Controls->Add(this->lblYearAdmitted);
			this->Controls->Add(this->lblProgrammeValue);
			this->Controls->Add(this->lblProgramme);
			this->Controls->Add(this->lblIndexNumberValue);
			this->Controls->Add(this->lblIndexNumber);
			this->Controls->Add(this->lblStudentNameValue);
			this->Controls->Add(this->lblStudentName);
			this->Controls->Add(this->lblSearchIndex);
			this->Controls->Add(this->lblTitle);
			this->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Margin = System::Windows::Forms::Padding(5, 4, 5, 4);
			this->MinimizeBox = false;
			this->Name = L"frmTranscript";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Academic Transcript";
			this->Load += gcnew System::EventHandler(this, &frmTranscript::frmTranscript_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvTranscript))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
		private:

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

			void ResetTranscript()
			{
				isLoading = true;

				try
				{
					selectedStudentId = 0;

					lblStudentNameValue->Text = "";
					lblIndexNumberValue->Text = "";
					lblProgrammeValue->Text = "";
					lblYearAdmittedValue->Text = "";

					cboSemester->DataSource = nullptr;

					dgvTranscript->DataSource = nullptr;

					txtTotalCredits->Clear();
					txtGPA->Clear();
					txtCGPA->Clear();

					btnPrint->Enabled = false;
				}
				finally
				{
					isLoading = false;
				}
			}

			bool LoadStudent(String^ indexNumber)
			{
				ResetTranscript();

				if (currentUser == nullptr)
				{
					return false;
				}

				MySqlCommand^ cmd = gcnew MySqlCommand(
					"SELECT s.id, s.IndexNumber, "
					"s.YearAdmitted, "
					"CONCAT(p.FirstName, ' ', p.LastName) "
					"AS StudentName, "
					"pr.Programme "
					"FROM student s "
					"INNER JOIN person p "
					"ON s.PersonId = p.id "
					"INNER JOIN programmes pr "
					"ON s.ProgrammeId = pr.id "
					"WHERE s.IndexNumber = @indexNumber");

				cmd->Parameters->AddWithValue(
					"@indexNumber", indexNumber);

				if (currentUser->GetRole() == "Student")
				{
					cmd->CommandText +=
						" AND s.PersonId = @personId";

					cmd->Parameters->AddWithValue(
						"@personId", currentUser->GetId());
				}
				else if (currentUser->GetRole() != "Admin")
				{
					return false;
				}

				DataTable^ dt = GetData(cmd);

				if (dt->Rows->Count == 0)
				{
					return false;
				}

				DataRow^ row = dt->Rows[0];

				selectedStudentId =
					Convert::ToInt32(row["id"]);

				lblStudentNameValue->Text =
					Convert::ToString(row["StudentName"]);

				lblIndexNumberValue->Text =
					Convert::ToString(row["IndexNumber"]);

				lblProgrammeValue->Text =
					Convert::ToString(row["Programme"]);

				lblYearAdmittedValue->Text =
					Convert::ToString(row["YearAdmitted"]);

				return true;
			}

			void LoadSemesters()
			{
				isLoading = true;

				try
				{
					MySqlCommand^ cmd = gcnew MySqlCommand(
						"SELECT DISTINCT a.id, a.StartDate, "
						"CONCAT(a.AcademicYear, ' - ', "
						"a.SemesterName) AS SemesterDisplay "
						"FROM academic_semesters a "
						"INNER JOIN registrations r "
						"ON a.id = r.AcademicSemesterId "
						"WHERE r.StudentId = @studentId "
						"AND r.Status = 'Submitted' "
						"ORDER BY a.StartDate");

					cmd->Parameters->AddWithValue(
						"@studentId", selectedStudentId);

					DataTable^ dt = GetData(cmd);

					DataRow^ allRow = dt->NewRow();

					allRow["id"] = 0;
					allRow["SemesterDisplay"] = "All Semesters";

					dt->Rows->InsertAt(allRow, 0);

					cboSemester->DisplayMember =
						"SemesterDisplay";

					cboSemester->ValueMember = "id";

					cboSemester->DataSource = dt;

					cboSemester->SelectedIndex = 0;
				}
				finally
				{
					isLoading = false;
				}
			}
			void LoadTranscript()
			{
				dgvTranscript->DataSource = nullptr;

				txtTotalCredits->Clear();
				txtGPA->Clear();
				txtCGPA->Clear();

				btnPrint->Enabled = false;

				if (selectedStudentId == 0 ||
					cboSemester->SelectedIndex == -1)
				{
					return;
				}

				int semesterId = Convert::ToInt32(
					cboSemester->SelectedValue);

				MySqlCommand^ cmd = gcnew MySqlCommand(
					"SELECT "
					"CONCAT(a.AcademicYear, ' - ', "
					"a.SemesterName) AS AcademicSemester, "
					"c.CourseCode, c.CourseTitle, "
					"c.CourseCredit AS Credits, "
					"g.Score, g.LetterGrade, g.GradePoint, "
					"(c.CourseCredit * g.GradePoint) "
					"AS QualityPoints "
					"FROM student_grades g "
					"INNER JOIN registration_courses rc "
					"ON g.RegistrationCourseId = rc.id "
					"INNER JOIN registrations r "
					"ON rc.RegistrationId = r.id "
					"INNER JOIN courses c "
					"ON rc.CourseId = c.id "
					"INNER JOIN academic_semesters a "
					"ON r.AcademicSemesterId = a.id "
					"WHERE r.StudentId = @studentId "
					"AND r.Status = 'Submitted' "
					"AND g.GradeStatus = 'Published' "
					"AND g.Score IS NOT NULL "
					"AND g.LetterGrade IS NOT NULL "
					"AND g.GradePoint IS NOT NULL");

				cmd->Parameters->AddWithValue(
					"@studentId", selectedStudentId);

				if (semesterId != 0)
				{
					cmd->CommandText +=
						" AND r.AcademicSemesterId = @semesterId";

					cmd->Parameters->AddWithValue(
						"@semesterId", semesterId);
				}

				cmd->CommandText +=
					" ORDER BY a.StartDate, c.CourseCode";

				DataTable^ dt = GetData(cmd);

				dgvTranscript->AutoGenerateColumns = true;
				dgvTranscript->DataSource = dt;

				dgvTranscript->Columns["AcademicSemester"]
					->HeaderText = "Academic Semester";

				dgvTranscript->Columns["CourseCode"]
					->HeaderText = "Course Code";

				dgvTranscript->Columns["CourseTitle"]
					->HeaderText = "Course Title";

				dgvTranscript->Columns["LetterGrade"]
					->HeaderText = "Letter Grade";

				dgvTranscript->Columns["GradePoint"]
					->HeaderText = "Grade Point";

				dgvTranscript->Columns["QualityPoints"]
					->HeaderText = "Quality Points";

				dgvTranscript->Columns["AcademicSemester"]->FillWeight = 150;
				dgvTranscript->Columns["CourseCode"]->FillWeight = 80;
				dgvTranscript->Columns["CourseTitle"]->FillWeight = 220;
				dgvTranscript->Columns["Credits"]->FillWeight = 60;
				dgvTranscript->Columns["Score"]->FillWeight = 65;
				dgvTranscript->Columns["LetterGrade"]->FillWeight = 80;
				dgvTranscript->Columns["GradePoint"]->FillWeight = 80;
				dgvTranscript->Columns["QualityPoints"]->FillWeight = 90;

				dgvTranscript->DefaultCellStyle->WrapMode =
					DataGridViewTriState::True;

				dgvTranscript->AutoSizeRowsMode =
					DataGridViewAutoSizeRowsMode::AllCells;

				double totalCredits = 0;
				double totalQualityPoints = 0;

				for each (DataRow ^ row in dt->Rows)
				{
					totalCredits +=
						Convert::ToDouble(row["Credits"]);

					totalQualityPoints +=
						Convert::ToDouble(row["QualityPoints"]);
				}

				txtTotalCredits->Text =
					totalCredits.ToString("F0");

				if (totalCredits > 0)
				{
					double gpa = GradeCalculator::CalculateGPA(
						totalQualityPoints, totalCredits);

					txtGPA->Text = gpa.ToString("F2");
				}

				dgvTranscript->ClearSelection();

				LoadCGPA();
				btnPrint->Enabled =
					dt->Rows->Count > 0;
			}

			void LoadCGPA()
			{
				txtCGPA->Clear();

				if (selectedStudentId == 0)
				{
					return;
				}

				MySqlCommand^ cmd = gcnew MySqlCommand(
					"SELECT "
					"COALESCE(SUM(c.CourseCredit), 0) "
					"AS TotalCredits, "
					"COALESCE(SUM(c.CourseCredit * "
					"g.GradePoint), 0) AS TotalQualityPoints "
					"FROM student_grades g "
					"INNER JOIN registration_courses rc "
					"ON g.RegistrationCourseId = rc.id "
					"INNER JOIN registrations r "
					"ON rc.RegistrationId = r.id "
					"INNER JOIN courses c "
					"ON rc.CourseId = c.id "
					"WHERE r.StudentId = @studentId "
					"AND r.Status = 'Submitted' "
					"AND g.GradeStatus = 'Published' "
					"AND g.Score IS NOT NULL "
					"AND g.LetterGrade IS NOT NULL "
					"AND g.GradePoint IS NOT NULL");

				cmd->Parameters->AddWithValue(
					"@studentId", selectedStudentId);

				DataTable^ dt = GetData(cmd);

				if (dt->Rows->Count == 0)
				{
					return;
				}

				DataRow^ row = dt->Rows[0];

				double totalCredits =
					Convert::ToDouble(row["TotalCredits"]);

				double totalQualityPoints =
					Convert::ToDouble(row["TotalQualityPoints"]);

				if (totalCredits > 0)
				{
					double cgpa = GradeCalculator::CalculateGPA(
						totalQualityPoints, totalCredits);

					txtCGPA->Text = cgpa.ToString("F2");
				}
			}

			void PrintTranscriptPage(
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
					gcnew System::Drawing::Font("Arial", 10);

				int left = e->MarginBounds.Left;
				int right = e->MarginBounds.Right;
				int top = e->MarginBounds.Top;
				int bottom = e->MarginBounds.Bottom;
				int width = e->MarginBounds.Width;

				int y = top;

				try
				{
					StringFormat^ center = gcnew StringFormat();
					center->Alignment = StringAlignment::Center;

					g->DrawString(
						"ASHESI UNIVERSITY",
						titleFont,
						Brushes::Maroon,
						RectangleF(left, y, width, 35),
						center);

					y += 40;

					g->DrawString(
						"ACADEMIC TRANSCRIPT",
						headingFont,
						Brushes::Black,
						RectangleF(left, y, width, 25),
						center);

					y += 35;

					g->DrawLine(
						Pens::Maroon, left, y, right, y);

					y += 20;

					g->DrawString(
						"Student Name: " +
						lblStudentNameValue->Text,
						bodyFont, Brushes::Black, left, y);

					y += 25;

					g->DrawString(
						"Index Number: " +
						lblIndexNumberValue->Text,
						bodyFont, Brushes::Black, left, y);

					y += 25;

					g->DrawString(
						"Programme: " +
						lblProgrammeValue->Text,
						bodyFont, Brushes::Black, left, y);

					y += 25;

					g->DrawString(
						"Year Admitted: " +
						lblYearAdmittedValue->Text,
						bodyFont, Brushes::Black, left, y);

					y += 25;

					g->DrawString(
						"Academic Semester: " +
						cboSemester->Text,
						bodyFont, Brushes::Black, left, y);

					y += 35;

					g->DrawLine(
						Pens::Black, left, y, right, y);

					y += 15;

					// Print course results
					while (printRowIndex <
						dgvTranscript->Rows->Count)
					{
						DataGridViewRow^ row =
							dgvTranscript->Rows[printRowIndex];

						if (row->IsNewRow)
						{
							printRowIndex++;
							continue;
						}

						String^ semester = Convert::ToString(
							row->Cells["AcademicSemester"]->Value);

						String^ code = Convert::ToString(
							row->Cells["CourseCode"]->Value);

						String^ title = Convert::ToString(
							row->Cells["CourseTitle"]->Value);

						String^ credits = Convert::ToString(
							row->Cells["Credits"]->Value);

						String^ score = Convert::ToString(
							row->Cells["Score"]->Value);

						String^ grade = Convert::ToString(
							row->Cells["LetterGrade"]->Value);

						String^ gp = Convert::ToString(
							row->Cells["GradePoint"]->Value);

						String^ courseText =
							code + " - " + title;

						SizeF titleSize = g->MeasureString(
							courseText, headingFont, width);

						int rowHeight =
							(int)Math::Ceiling(titleSize.Height)
							+ 65;

						if (y + rowHeight + 100 > bottom)
						{
							e->HasMorePages = true;
							return;
						}

						g->DrawString(
							semester, bodyFont,
							Brushes::Black, left, y);

						y += 20;

						g->DrawString(
							courseText,
							headingFont,
							Brushes::Black,
							RectangleF(
								left, y, width, titleSize.Height));

						y += (int)Math::Ceiling(
							titleSize.Height) + 5;

						g->DrawString(
							"Credits: " + credits +
							"    Score: " + score +
							"    Grade: " + grade +
							"    Grade Point: " + gp,
							bodyFont, Brushes::Black, left, y);

						y += 25;

						g->DrawLine(
							Pens::LightGray, left, y, right, y);

						y += 15;

						printRowIndex++;
					}

					// Print academic summary
					y += 10;

					g->DrawString(
						"Total Credits: " +
						txtTotalCredits->Text,
						headingFont, Brushes::Black, left, y);

					y += 25;

					g->DrawString(
						"GPA: " + txtGPA->Text,
						headingFont, Brushes::Black, left, y);

					y += 25;

					g->DrawString(
						"CGPA: " + txtCGPA->Text,
						headingFont, Brushes::Black, left, y);

					g->DrawString(
						"Unofficial transcript - Generated by UARMS",
						bodyFont,
						Brushes::Gray,
						RectangleF(left, bottom - 20, width, 20),
						center);

					e->HasMorePages = false;

					delete center;
				}
				finally
				{
					delete titleFont;
					delete headingFont;
					delete bodyFont;
				}
			}

			void BeginTranscriptPrint(
				System::Object^ sender,
				PrintEventArgs^ e)
			{
				printRowIndex = 0;
			}

	private: System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ indexNumber =
			txtIndexSearch->Text->Trim();

		if (String::IsNullOrWhiteSpace(indexNumber))
		{
			MessageBox::Show(
				"Please enter an index number.");

			return;
		}

		try
		{
			if (!LoadStudent(indexNumber))
			{
				MessageBox::Show(
					"Student not found or access denied.");

				return;
			}

			LoadSemesters();
			LoadTranscript();
		}
		catch (Exception^ ex)
		{
			MessageBox::Show(
				"Unable to retrieve student details: "
				+ ex->Message);
		}
	}
private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
	ResetTranscript();
	txtIndexSearch->Clear();
}
private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}
private: System::Void cboSemester_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
	if (isLoading || selectedStudentId == 0)
	{
		return;
	}

	try
	{
		LoadTranscript();
	}
	catch (Exception^ ex)
	{
		MessageBox::Show(
			"Unable to load transcript: " + ex->Message);
	}
}
private: System::Void frmTranscript_Load(System::Object^ sender, System::EventArgs^ e) {
	dgvTranscript->AutoGenerateColumns = true;

	dgvTranscript->ReadOnly = true;
	dgvTranscript->AllowUserToAddRows = false;
	dgvTranscript->AllowUserToDeleteRows = false;

	txtTotalCredits->ReadOnly = true;
	txtGPA->ReadOnly = true;
	txtCGPA->ReadOnly = true;

	ResetTranscript();

	if (currentUser == nullptr)
	{
		MessageBox::Show("Access denied.");
		this->Close();
		return;
	}

	String^ role = currentUser->GetRole();

	if (role != "Admin" && role != "Student")
	{
		MessageBox::Show(
			"You are not authorized to view transcripts.");

		this->Close();
		return;
	}

	if (role == "Student")
	{
		try
		{
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT IndexNumber FROM student "
				"WHERE PersonId = @personId");

			cmd->Parameters->AddWithValue(
				"@personId", currentUser->GetId());

			DataTable^ dt = GetData(cmd);

			if (dt->Rows->Count == 0)
			{
				MessageBox::Show(
					"Student record not found.");

				this->Close();
				return;
			}

			DataRow^ row = dt->Rows[0];

			txtIndexSearch->Text =
				Convert::ToString(row["IndexNumber"]);

			txtIndexSearch->ReadOnly = true;

			btnSearch->Enabled = false;
			btnClear->Enabled = false;

			if (LoadStudent(txtIndexSearch->Text))
			{
				LoadSemesters();
				LoadTranscript();
			}
		}
		catch (Exception^ ex)
		{
			MessageBox::Show(
				"Unable to load student transcript: "
				+ ex->Message);
		}
	}
}
private: System::Void btnPrint_Click(System::Object^ sender, System::EventArgs^ e) {
	if (selectedStudentId == 0 ||
		dgvTranscript->Rows->Count == 0)
	{
		MessageBox::Show(
			"No transcript available to print.");

		return;
	}

	PrintPreviewDialog^ preview = nullptr;

	try
	{
		transcriptDocument = gcnew PrintDocument();

		transcriptDocument->DocumentName =
			"Academic Transcript - " +
			lblIndexNumberValue->Text;

		transcriptDocument->DefaultPageSettings->Margins =
			gcnew Margins(60, 60, 60, 60);

		transcriptDocument->BeginPrint +=
			gcnew PrintEventHandler(
				this,
				&frmTranscript::BeginTranscriptPrint);

		transcriptDocument->PrintPage +=
			gcnew PrintPageEventHandler(
				this,
				&frmTranscript::PrintTranscriptPage);

		preview = gcnew PrintPreviewDialog();

		preview->Document = transcriptDocument;

		preview->Width = 1000;
		preview->Height = 750;

		preview->StartPosition =
			FormStartPosition::CenterScreen;

		preview->ShowDialog();
	}
	catch (Exception^ ex)
	{
		MessageBox::Show(
			"Unable to print transcript: " +
			ex->Message);
	}
	finally
	{
		if (preview != nullptr)
		{
			delete preview;
		}

		if (transcriptDocument != nullptr)
		{
			delete transcriptDocument;
			transcriptDocument = nullptr;
		}
	}
}
};
}
