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

	/// <summary>
	/// Summary for frmGrades
	/// </summary>
	public ref class frmGrades : public System::Windows::Forms::Form
	{
	private:
		Person^ currentUser = nullptr;

		int staffId = 0;

		int selectedRegistrationCourseId = 0;

		bool isLoading = false;
	public:
		frmGrades(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

		frmGrades(Person^ user)
		{
			InitializeComponent();

			currentUser = user;
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmGrades()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblTitle;
	private: System::Windows::Forms::Label^ lblLoggedIn;
	private: System::Windows::Forms::Label^ lblSemester;
	private: System::Windows::Forms::Label^ lblCourse;
	private: System::Windows::Forms::Label^ lblScore;
	private: System::Windows::Forms::Label^ lblLetterGrade;
	private: System::Windows::Forms::Label^ lblGradePoint;
	private: System::Windows::Forms::ComboBox^ cboSemester;
	private: System::Windows::Forms::ComboBox^ cboCourse;
	private: System::Windows::Forms::TextBox^ txtScore;
	private: System::Windows::Forms::TextBox^ txtLetterGrade;
	private: System::Windows::Forms::TextBox^ txtGradePoint;
	private: System::Windows::Forms::Button^ btnSaveGrade;

	private: System::Windows::Forms::Button^ btnUpdateGrade;

	private: System::Windows::Forms::Button^ btnPublish;

	private: System::Windows::Forms::Button^ btnClear;

	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::DataGridView^ dgvStudents;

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
			this->lblLoggedIn = (gcnew System::Windows::Forms::Label());
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->lblCourse = (gcnew System::Windows::Forms::Label());
			this->lblScore = (gcnew System::Windows::Forms::Label());
			this->lblLetterGrade = (gcnew System::Windows::Forms::Label());
			this->lblGradePoint = (gcnew System::Windows::Forms::Label());
			this->cboSemester = (gcnew System::Windows::Forms::ComboBox());
			this->cboCourse = (gcnew System::Windows::Forms::ComboBox());
			this->txtScore = (gcnew System::Windows::Forms::TextBox());
			this->txtLetterGrade = (gcnew System::Windows::Forms::TextBox());
			this->txtGradePoint = (gcnew System::Windows::Forms::TextBox());
			this->btnSaveGrade = (gcnew System::Windows::Forms::Button());
			this->btnUpdateGrade = (gcnew System::Windows::Forms::Button());
			this->btnPublish = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->dgvStudents = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStudents))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitle
			// 
			this->lblTitle->AutoSize = true;
			this->lblTitle->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblTitle->Location = System::Drawing::Point(250, 20);
			this->lblTitle->Name = L"lblTitle";
			this->lblTitle->Size = System::Drawing::Size(536, 46);
			this->lblTitle->TabIndex = 0;
			this->lblTitle->Text = L"Faculty Grade Management";
			// 
			// lblLoggedIn
			// 
			this->lblLoggedIn->AutoSize = true;
			this->lblLoggedIn->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblLoggedIn->Location = System::Drawing::Point(35, 65);
			this->lblLoggedIn->Name = L"lblLoggedIn";
			this->lblLoggedIn->Size = System::Drawing::Size(158, 29);
			this->lblLoggedIn->TabIndex = 1;
			this->lblLoggedIn->Text = L"Logged in as:";
			// 
			// lblSemester
			// 
			this->lblSemester->AutoSize = true;
			this->lblSemester->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSemester->Location = System::Drawing::Point(35, 105);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Size = System::Drawing::Size(235, 29);
			this->lblSemester->TabIndex = 2;
			this->lblSemester->Text = L"Academic Semester:";
			// 
			// lblCourse
			// 
			this->lblCourse->AutoSize = true;
			this->lblCourse->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblCourse->Location = System::Drawing::Point(35, 157);
			this->lblCourse->Name = L"lblCourse";
			this->lblCourse->Size = System::Drawing::Size(203, 29);
			this->lblCourse->TabIndex = 3;
			this->lblCourse->Text = L"Assigned Course:";
			// 
			// lblScore
			// 
			this->lblScore->AutoSize = true;
			this->lblScore->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblScore->Location = System::Drawing::Point(35, 500);
			this->lblScore->Name = L"lblScore";
			this->lblScore->Size = System::Drawing::Size(83, 29);
			this->lblScore->TabIndex = 4;
			this->lblScore->Text = L"Score:";
			// 
			// lblLetterGrade
			// 
			this->lblLetterGrade->AutoSize = true;
			this->lblLetterGrade->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblLetterGrade->Location = System::Drawing::Point(330, 500);
			this->lblLetterGrade->Name = L"lblLetterGrade";
			this->lblLetterGrade->Size = System::Drawing::Size(153, 29);
			this->lblLetterGrade->TabIndex = 5;
			this->lblLetterGrade->Text = L"Letter Grade:";
			// 
			// lblGradePoint
			// 
			this->lblGradePoint->AutoSize = true;
			this->lblGradePoint->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblGradePoint->Location = System::Drawing::Point(675, 500);
			this->lblGradePoint->Name = L"lblGradePoint";
			this->lblGradePoint->Size = System::Drawing::Size(147, 29);
			this->lblGradePoint->TabIndex = 6;
			this->lblGradePoint->Text = L"Grade Point:";
			// 
			// cboSemester
			// 
			this->cboSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboSemester->FormattingEnabled = true;
			this->cboSemester->Location = System::Drawing::Point(270, 100);
			this->cboSemester->Name = L"cboSemester";
			this->cboSemester->Size = System::Drawing::Size(690, 28);
			this->cboSemester->TabIndex = 7;
			this->cboSemester->SelectedIndexChanged += gcnew System::EventHandler(this, &frmGrades::cboSemester_SelectedIndexChanged);
			// 
			// cboCourse
			// 
			this->cboCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboCourse->FormattingEnabled = true;
			this->cboCourse->Location = System::Drawing::Point(270, 152);
			this->cboCourse->Name = L"cboCourse";
			this->cboCourse->Size = System::Drawing::Size(690, 28);
			this->cboCourse->TabIndex = 8;
			this->cboCourse->SelectedIndexChanged += gcnew System::EventHandler(this, &frmGrades::cboCourse_SelectedIndexChanged);
			// 
			// txtScore
			// 
			this->txtScore->Location = System::Drawing::Point(110, 495);
			this->txtScore->Name = L"txtScore";
			this->txtScore->ReadOnly = true;
			this->txtScore->Size = System::Drawing::Size(140, 26);
			this->txtScore->TabIndex = 9;
			this->txtScore->TextChanged += gcnew System::EventHandler(this, &frmGrades::txtScore_TextChanged);
			// 
			// txtLetterGrade
			// 
			this->txtLetterGrade->Location = System::Drawing::Point(475, 495);
			this->txtLetterGrade->Name = L"txtLetterGrade";
			this->txtLetterGrade->Size = System::Drawing::Size(100, 26);
			this->txtLetterGrade->TabIndex = 10;
			// 
			// txtGradePoint
			// 
			this->txtGradePoint->Location = System::Drawing::Point(825, 495);
			this->txtGradePoint->Name = L"txtGradePoint";
			this->txtGradePoint->Size = System::Drawing::Size(130, 26);
			this->txtGradePoint->TabIndex = 11;
			// 
			// btnSaveGrade
			// 
			this->btnSaveGrade->Location = System::Drawing::Point(35, 560);
			this->btnSaveGrade->Name = L"btnSaveGrade";
			this->btnSaveGrade->Size = System::Drawing::Size(170, 46);
			this->btnSaveGrade->TabIndex = 12;
			this->btnSaveGrade->Text = L"Save Grade";
			this->btnSaveGrade->UseVisualStyleBackColor = true;
			this->btnSaveGrade->Click += gcnew System::EventHandler(this, &frmGrades::btnSaveGrade_Click);
			// 
			// btnUpdateGrade
			// 
			this->btnUpdateGrade->Location = System::Drawing::Point(222, 560);
			this->btnUpdateGrade->Name = L"btnUpdateGrade";
			this->btnUpdateGrade->Size = System::Drawing::Size(170, 46);
			this->btnUpdateGrade->TabIndex = 13;
			this->btnUpdateGrade->Text = L"\tUpdate Grade";
			this->btnUpdateGrade->UseVisualStyleBackColor = true;
			this->btnUpdateGrade->Click += gcnew System::EventHandler(this, &frmGrades::btnUpdateGrade_Click);
			// 
			// btnPublish
			// 
			this->btnPublish->Location = System::Drawing::Point(409, 560);
			this->btnPublish->Name = L"btnPublish";
			this->btnPublish->Size = System::Drawing::Size(170, 46);
			this->btnPublish->TabIndex = 14;
			this->btnPublish->Text = L"\tPublish";
			this->btnPublish->UseVisualStyleBackColor = true;
			this->btnPublish->Click += gcnew System::EventHandler(this, &frmGrades::btnPublish_Click);
			// 
			// btnClear
			// 
			this->btnClear->Location = System::Drawing::Point(596, 560);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(170, 46);
			this->btnClear->TabIndex = 15;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmGrades::btnClear_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(783, 560);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(170, 46);
			this->btnCancel->TabIndex = 16;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmGrades::btnCancel_Click);
			// 
			// dgvStudents
			// 
			this->dgvStudents->AllowUserToAddRows = false;
			this->dgvStudents->AllowUserToDeleteRows = false;
			this->dgvStudents->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvStudents->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvStudents->Location = System::Drawing::Point(30, 205);
			this->dgvStudents->MultiSelect = false;
			this->dgvStudents->Name = L"dgvStudents";
			this->dgvStudents->ReadOnly = true;
			this->dgvStudents->RowHeadersVisible = false;
			this->dgvStudents->RowHeadersWidth = 62;
			this->dgvStudents->RowTemplate->Height = 28;
			this->dgvStudents->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvStudents->Size = System::Drawing::Size(925, 245);
			this->dgvStudents->TabIndex = 17;
			this->dgvStudents->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmGrades::dgvStudents_CellClick);
			// 
			// frmGrades
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(998, 644);
			this->Controls->Add(this->dgvStudents);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnPublish);
			this->Controls->Add(this->btnUpdateGrade);
			this->Controls->Add(this->btnSaveGrade);
			this->Controls->Add(this->txtGradePoint);
			this->Controls->Add(this->txtLetterGrade);
			this->Controls->Add(this->txtScore);
			this->Controls->Add(this->cboCourse);
			this->Controls->Add(this->cboSemester);
			this->Controls->Add(this->lblGradePoint);
			this->Controls->Add(this->lblLetterGrade);
			this->Controls->Add(this->lblScore);
			this->Controls->Add(this->lblCourse);
			this->Controls->Add(this->lblSemester);
			this->Controls->Add(this->lblLoggedIn);
			this->Controls->Add(this->lblTitle);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MaximizeBox = false;
			this->Name = L"frmGrades";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Faculty Grade Management";
			this->Load += gcnew System::EventHandler(this, &frmGrades::frmGrades_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStudents))->EndInit();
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

			int ExecuteCommand(MySqlCommand^ cmd)
			{
				MySqlConnection^ conn =
					gcnew MySqlConnection(
						DatabaseConfig::GetConnectionString());

				try
				{
					cmd->Connection = conn;
					conn->Open();

					return cmd->ExecuteNonQuery();
				}
				finally
				{
					conn->Close();
				}
			}

			bool ValidateGrade(double% score)
			{
				if (selectedRegistrationCourseId == 0)
				{
					MessageBox::Show(
						"Please select a student first.");

					return false;
				}

				if (!Double::TryParse(txtScore->Text, score) ||
					!GradeCalculator::IsValidScore(score))
				{
					MessageBox::Show(
						"Please enter a valid score between 0 and 100.");

					return false;
				}

				if (Math::Abs(score - Math::Round(score, 2)) > 0.0000001)
				{
					MessageBox::Show(
						"Enter a score with at most two decimal places.");

					return false;
				}

				return true;
			}

			void AddGradeParameters(MySqlCommand^ cmd, double score)
			{
				cmd->Parameters->AddWithValue(
					"@registrationCourseId",
					selectedRegistrationCourseId);

				cmd->Parameters->AddWithValue(
					"@staffId", staffId);

				cmd->Parameters->AddWithValue(
					"@courseId", cboCourse->SelectedValue);

				cmd->Parameters->AddWithValue(
					"@semesterId", cboSemester->SelectedValue);

				cmd->Parameters->AddWithValue(
					"@score", score);

				cmd->Parameters->AddWithValue(
					"@letterGrade",
					GradeCalculator::GetLetterGrade(score));

				cmd->Parameters->AddWithValue(
					"@gradePoint",
					GradeCalculator::GetGradePoint(score));
			}
			String^ GetFinalRegistrationStatus()
			{
				return "Submitted";
			}

			bool LoadFacultyIdentity()
			{
				if (currentUser == nullptr ||
					currentUser->GetRole() != "Faculty")
				{
					return false;
				}

				MySqlCommand^ cmd = gcnew MySqlCommand(
					"SELECT s.id FROM staff s "
					"INNER JOIN users u ON u.PersonId = s.PersonId "
					"WHERE s.PersonId = @personId "
					"AND s.StaffType = 'Faculty' "
					"AND u.Role = 2 AND u.IsActive = 1");

				cmd->Parameters->AddWithValue(
					"@personId", currentUser->GetId());

				DataTable^ dt = GetData(cmd);

				if (dt->Rows->Count == 0)
				{
					return false;
				}

				DataRow^ row = dt->Rows[0];

				staffId = Convert::ToInt32(row["id"]);

				lblLoggedIn->Text =
					"Logged in as: " + currentUser->GetFullName();

				return true;
			}

			void LoadSemesters()
			{
				MySqlCommand^ cmd = gcnew MySqlCommand(
					"SELECT DISTINCT a.id, a.StartDate, "
					"CONCAT(a.AcademicYear, ' - ', "
					"a.SemesterName) AS SemesterDisplay "
					"FROM academic_semesters a "
					"INNER JOIN course_assignments ca "
					"ON a.id = ca.AcademicSemesterId "
					"WHERE ca.StaffId = @staffId "
					"ORDER BY a.StartDate DESC");

				cmd->Parameters->AddWithValue(
					"@staffId", staffId);

				cboSemester->DisplayMember = "SemesterDisplay";
				cboSemester->ValueMember = "id";

				cboSemester->DataSource = GetData(cmd);

				cboSemester->SelectedIndex = -1;
			}

			void LoadCourses()
			{
				cboCourse->DataSource = nullptr;

				if (cboSemester->SelectedIndex == -1)
				{
					return;
				}

				MySqlCommand^ cmd = gcnew MySqlCommand(
					"SELECT c.id, "
					"CONCAT(c.CourseCode, ' - ', "
					"c.CourseTitle) AS CourseDisplay "
					"FROM courses c "
					"INNER JOIN course_assignments ca "
					"ON c.id = ca.CourseId "
					"WHERE ca.StaffId = @staffId "
					"AND ca.AcademicSemesterId = @semesterId "
					"ORDER BY c.CourseCode");

				cmd->Parameters->AddWithValue(
					"@staffId", staffId);

				cmd->Parameters->AddWithValue(
					"@semesterId", cboSemester->SelectedValue);

				cboCourse->DisplayMember = "CourseDisplay";
				cboCourse->ValueMember = "id";

				cboCourse->DataSource = GetData(cmd);

				cboCourse->SelectedIndex = -1;
			}

			void ClearGradeFields()
			{
				selectedRegistrationCourseId = 0;

				txtScore->Clear();
				txtLetterGrade->Clear();
				txtGradePoint->Clear();

				dgvStudents->ClearSelection();

				btnSaveGrade->Enabled = false;
				btnUpdateGrade->Enabled = false;
				btnPublish->Enabled = false;

				txtScore->ReadOnly = false;
			}

			void LoadStudents()
			{
				ClearGradeFields();

				dgvStudents->DataSource = nullptr;

				if (cboSemester->SelectedIndex == -1 ||
					cboCourse->SelectedIndex == -1)
				{
					return;
				}

				MySqlCommand^ cmd = gcnew MySqlCommand(
					"SELECT rc.id AS RegistrationCourseId, "
					"s.IndexNumber, "
					"CONCAT(p.FirstName, ' ', p.LastName) "
					"AS StudentName, "
					"g.Score, g.LetterGrade, g.GradePoint, "
					"COALESCE(g.GradeStatus, 'Pending') "
					"AS GradeStatus "
					"FROM registration_courses rc "
					"INNER JOIN registrations r "
					"ON rc.RegistrationId = r.id "
					"INNER JOIN student s "
					"ON r.StudentId = s.id "
					"INNER JOIN person p "
					"ON s.PersonId = p.id "
					"INNER JOIN course_assignments ca "
					"ON ca.CourseId = rc.CourseId "
					"AND ca.AcademicSemesterId = r.AcademicSemesterId "
					"LEFT JOIN student_grades g "
					"ON rc.id = g.RegistrationCourseId "
					"WHERE ca.StaffId = @staffId "
					"AND rc.CourseId = @courseId "
					"AND r.AcademicSemesterId = @semesterId "
					"AND r.Status = 'Submitted' "
					"ORDER BY s.IndexNumber");

				cmd->Parameters->AddWithValue(
					"@staffId", staffId);

				cmd->Parameters->AddWithValue(
					"@courseId", cboCourse->SelectedValue);

				cmd->Parameters->AddWithValue(
					"@semesterId", cboSemester->SelectedValue);

				dgvStudents->DataSource = GetData(cmd);

				dgvStudents->Columns["RegistrationCourseId"]
					->Visible = false;

				dgvStudents->Columns["IndexNumber"]
					->HeaderText = "Index Number";

				dgvStudents->Columns["StudentName"]
					->HeaderText = "Student Name";

				dgvStudents->Columns["LetterGrade"]
					->HeaderText = "Letter Grade";

				dgvStudents->Columns["GradePoint"]
					->HeaderText = "Grade Point";

				dgvStudents->Columns["GradeStatus"]
					->HeaderText = "Status";

				dgvStudents->ClearSelection();
			}
	private: System::Void frmGrades_Load(System::Object^ sender, System::EventArgs^ e) {
		try
		{
			isLoading = true;

			txtScore->ReadOnly = false;
			txtLetterGrade->ReadOnly = true;
			txtGradePoint->ReadOnly = true;

			dgvStudents->AutoGenerateColumns = true;
			dgvStudents->AllowUserToAddRows = false;
			dgvStudents->AllowUserToDeleteRows = false;
			dgvStudents->ReadOnly = true;

			btnSaveGrade->Enabled = false;
			btnUpdateGrade->Enabled = false;
			btnPublish->Enabled = false;

			if (!LoadFacultyIdentity())
			{
				MessageBox::Show(
					"Access denied. Faculty members only.");

				this->Close();

				return;
			}

			LoadSemesters();
		}
		catch (Exception^ ex)
		{
			MessageBox::Show(
				"Failed to load faculty data: " + ex->Message);

			this->Close();
		}
		finally
		{
			isLoading = false;
		}
	}
private: System::Void cboSemester_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
	if (isLoading || staffId == 0)
	{
		return;
	}

	try
	{
		isLoading = true;

		ClearGradeFields();

		dgvStudents->DataSource = nullptr;

		LoadCourses();
	}
	catch (Exception^ ex)
	{
		MessageBox::Show(
			"Failed to load courses: " + ex->Message);
	}
	finally
	{
		isLoading = false;
	}
}
private: System::Void cboCourse_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
	if (isLoading || staffId == 0)
	{
		return;
	}

	try
	{
		LoadStudents();
	}
	catch (Exception^ ex)
	{
		MessageBox::Show(
			"Failed to load students: " + ex->Message);
	}
}
private: System::Void dgvStudents_CellClick(
	System::Object^ sender,
	System::Windows::Forms::DataGridViewCellEventArgs^ e)
{
	if (e->RowIndex < 0 ||
		dgvStudents->Rows[e->RowIndex]->IsNewRow)
	{
		return;
	}

	DataGridViewRow^ row =
		dgvStudents->Rows[e->RowIndex];

	selectedRegistrationCourseId =
		Convert::ToInt32(
			row->Cells["RegistrationCourseId"]->Value);

	txtScore->Text =
		Convert::ToString(
			row->Cells["Score"]->Value);

	txtLetterGrade->Text =
		Convert::ToString(
			row->Cells["LetterGrade"]->Value);

	txtGradePoint->Text =
		Convert::ToString(
			row->Cells["GradePoint"]->Value);

	String^ status = Convert::ToString(
		row->Cells["GradeStatus"]->Value);

	bool hasGrade = !Convert::IsDBNull(
		row->Cells["Score"]->Value);

	bool isPublished = (status == "Published");

	btnSaveGrade->Enabled =
		!hasGrade && !isPublished;

	btnUpdateGrade->Enabled =
		hasGrade && !isPublished;

	btnPublish->Enabled =
		hasGrade && !isPublished;

	txtScore->ReadOnly = isPublished;
}

private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
	ClearGradeFields();
}
private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}
private: System::Void txtScore_TextChanged(System::Object^ sender, System::EventArgs^ e) {
	double score;

	if (Double::TryParse(txtScore->Text, score) &&
		GradeCalculator::IsValidScore(score))
	{
		txtLetterGrade->Text =
			GradeCalculator::GetLetterGrade(score);

		txtGradePoint->Text =
			GradeCalculator::GetGradePoint(score)
			.ToString("F2");
	}
	else
	{
		txtLetterGrade->Clear();
		txtGradePoint->Clear();
	}
}
private: System::Void btnSaveGrade_Click(System::Object^ sender, System::EventArgs^ e) {
	double score;

	if (!ValidateGrade(score))
	{
		return;
	}

	try
	{
		MySqlCommand^ cmd = gcnew MySqlCommand(
			"INSERT INTO student_grades "
			"(RegistrationCourseId, Score, LetterGrade, "
			"GradePoint, GradeStatus, GradedAt) "
			"SELECT rc.id, @score, @letterGrade, "
			"@gradePoint, 'Pending', NOW() "
			"FROM registration_courses rc "
			"INNER JOIN registrations r "
			"ON rc.RegistrationId = r.id "
			"INNER JOIN course_assignments ca "
			"ON ca.CourseId = rc.CourseId "
			"AND ca.AcademicSemesterId = r.AcademicSemesterId "
			"WHERE rc.id = @registrationCourseId "
			"AND ca.StaffId = @staffId "
			"AND rc.CourseId = @courseId "
			"AND r.AcademicSemesterId = @semesterId "
			"AND r.Status = 'Submitted'");

		AddGradeParameters(cmd, score);

		int affected = ExecuteCommand(cmd);

		if (affected == 0)
		{
			MessageBox::Show(
				"Unable to save grade. Check course assignment.");

			return;
		}

		MessageBox::Show(
			"Grade saved successfully.");

		LoadStudents();
	}
	catch (MySqlException^ ex)
	{
		if (ex->Number == 1062)
		{
			MessageBox::Show(
				"A grade already exists. Use Update Grade.");
		}
		else
		{
			MessageBox::Show(
				"Database Error: " + ex->Message);
		}
	}
	catch (Exception^ ex)
	{
		MessageBox::Show(ex->Message);
	}
}
private: System::Void btnUpdateGrade_Click(System::Object^ sender, System::EventArgs^ e) {
	double score;

	if (!ValidateGrade(score))
	{
		return;
	}

	try
	{
		MySqlCommand^ cmd = gcnew MySqlCommand(
			"UPDATE student_grades g "
			"INNER JOIN registration_courses rc "
			"ON g.RegistrationCourseId = rc.id "
			"INNER JOIN registrations r "
			"ON rc.RegistrationId = r.id "
			"INNER JOIN course_assignments ca "
			"ON ca.CourseId = rc.CourseId "
			"AND ca.AcademicSemesterId = r.AcademicSemesterId "
			"SET g.Score = @score, "
			"g.LetterGrade = @letterGrade, "
			"g.GradePoint = @gradePoint, "
			"g.GradedAt = NOW() "
			"WHERE g.RegistrationCourseId = "
			"@registrationCourseId "
			"AND ca.StaffId = @staffId "
			"AND rc.CourseId = @courseId "
			"AND r.AcademicSemesterId = @semesterId "
			"AND r.Status = 'Submitted' "
			"AND g.GradeStatus = 'Pending'");

		AddGradeParameters(cmd, score);

		int affected = ExecuteCommand(cmd);

		if (affected == 0)
		{
			MessageBox::Show(
				"No grade updated. Check the selected record.");

			return;
		}

		MessageBox::Show(
			"Grade updated successfully.");

		LoadStudents();
	}
	catch (Exception^ ex)
	{
		MessageBox::Show(
			"Failed to update grade: " + ex->Message);
	}
}
private: System::Void btnPublish_Click(System::Object^ sender, System::EventArgs^ e) {
	if (selectedRegistrationCourseId == 0)
	{
		MessageBox::Show(
			"Please select a student.");

		return;
	}

	String^ finalStatus =
		GetFinalRegistrationStatus();

	if (String::IsNullOrWhiteSpace(finalStatus))
	{
		MessageBox::Show(
			"Publication is unavailable until "
			"the registration workflow is confirmed.");

		return;
	}

	if (MessageBox::Show(
		"Are you sure you want to publish "
		"the student's saved grade?",
		"Confirm Publication",
		MessageBoxButtons::YesNo,
		MessageBoxIcon::Warning)
		!= System::Windows::Forms::DialogResult::Yes)
	{
		return;
	}

	try
	{
		MySqlCommand^ cmd = gcnew MySqlCommand(
			"UPDATE student_grades g "
			"INNER JOIN registration_courses rc "
			"ON g.RegistrationCourseId = rc.id "
			"INNER JOIN registrations r "
			"ON rc.RegistrationId = r.id "
			"INNER JOIN course_assignments ca "
			"ON ca.CourseId = rc.CourseId "
			"AND ca.AcademicSemesterId = r.AcademicSemesterId "
			"SET g.GradeStatus = 'Published' "
			"WHERE rc.id = @registrationCourseId "
			"AND ca.StaffId = @staffId "
			"AND rc.CourseId = @courseId "
			"AND r.AcademicSemesterId = @semesterId "
			"AND r.Status = @finalStatus "
			"AND g.GradeStatus = 'Pending' "
			"AND g.Score IS NOT NULL "
			"AND g.LetterGrade IS NOT NULL "
			"AND g.GradePoint IS NOT NULL");

		cmd->Parameters->AddWithValue(
			"@registrationCourseId",
			selectedRegistrationCourseId);

		cmd->Parameters->AddWithValue(
			"@staffId", staffId);

		cmd->Parameters->AddWithValue(
			"@courseId", cboCourse->SelectedValue);

		cmd->Parameters->AddWithValue(
			"@semesterId", cboSemester->SelectedValue);

		cmd->Parameters->AddWithValue(
			"@finalStatus", finalStatus);

		int affected = ExecuteCommand(cmd);

		if (affected == 0)
		{
			MessageBox::Show(
				"Unable to publish grade. "
				"Check the registration and grade status.");

			return;
		}

		MessageBox::Show(
			"Grade published successfully.");

		LoadStudents();
	}
	catch (Exception^ ex)
	{
		MessageBox::Show(
			"Failed to publish grade: " + ex->Message);
	}
}
};
}
