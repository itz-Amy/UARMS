#pragma once
#include "DatabaseConfig.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Summary for frmCourseAssignment
	/// </summary>
	public ref class frmCourseAssignment : public System::Windows::Forms::Form
	{
	private:
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		int selectedAssignmentId = 0;
	public:
		frmCourseAssignment(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmCourseAssignment()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblTitle;
	private: System::Windows::Forms::Label^ lblSemester;
	protected:

	protected:

	private: System::Windows::Forms::Label^ lblFaculty;

	private: System::Windows::Forms::Label^ lblCourse;
	private: System::Windows::Forms::ComboBox^ cboSemester;


	private: System::Windows::Forms::ComboBox^ cboFaculty;

	private: System::Windows::Forms::ComboBox^ cboCourse;
	private: System::Windows::Forms::Button^ btnAssign;


	private: System::Windows::Forms::Button^ btnUpdate;

	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnClear;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::DataGridView^ dgvAssignments;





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
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->lblFaculty = (gcnew System::Windows::Forms::Label());
			this->lblCourse = (gcnew System::Windows::Forms::Label());
			this->cboSemester = (gcnew System::Windows::Forms::ComboBox());
			this->cboFaculty = (gcnew System::Windows::Forms::ComboBox());
			this->cboCourse = (gcnew System::Windows::Forms::ComboBox());
			this->btnAssign = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->dgvAssignments = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAssignments))->BeginInit();
			this->SuspendLayout();
			// 
			// lblTitle
			// 
			this->lblTitle->AutoSize = true;
			this->lblTitle->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 20, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblTitle->Location = System::Drawing::Point(250, 25);
			this->lblTitle->Name = L"lblTitle";
			this->lblTitle->Size = System::Drawing::Size(508, 46);
			this->lblTitle->TabIndex = 0;
			this->lblTitle->Text = L"Faculty Course Assignment";
			// 
			// lblSemester
			// 
			this->lblSemester->AutoSize = true;
			this->lblSemester->Location = System::Drawing::Point(65, 100);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Size = System::Drawing::Size(235, 29);
			this->lblSemester->TabIndex = 1;
			this->lblSemester->Text = L"Academic Semester:";
			// 
			// lblFaculty
			// 
			this->lblFaculty->AutoSize = true;
			this->lblFaculty->Location = System::Drawing::Point(65, 160);
			this->lblFaculty->Name = L"lblFaculty";
			this->lblFaculty->Size = System::Drawing::Size(191, 29);
			this->lblFaculty->TabIndex = 2;
			this->lblFaculty->Text = L"Faculty Member:";
			// 
			// lblCourse
			// 
			this->lblCourse->AutoSize = true;
			this->lblCourse->Location = System::Drawing::Point(65, 220);
			this->lblCourse->Name = L"lblCourse";
			this->lblCourse->Size = System::Drawing::Size(97, 29);
			this->lblCourse->TabIndex = 3;
			this->lblCourse->Text = L"Course:";
			// 
			// cboSemester
			// 
			this->cboSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboSemester->FormattingEnabled = true;
			this->cboSemester->Location = System::Drawing::Point(310, 95);
			this->cboSemester->Name = L"cboSemester";
			this->cboSemester->Size = System::Drawing::Size(590, 37);
			this->cboSemester->TabIndex = 4;
			// 
			// cboFaculty
			// 
			this->cboFaculty->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboFaculty->FormattingEnabled = true;
			this->cboFaculty->Location = System::Drawing::Point(310, 155);
			this->cboFaculty->Name = L"cboFaculty";
			this->cboFaculty->Size = System::Drawing::Size(590, 37);
			this->cboFaculty->TabIndex = 5;
			// 
			// cboCourse
			// 
			this->cboCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboCourse->FormattingEnabled = true;
			this->cboCourse->Location = System::Drawing::Point(310, 215);
			this->cboCourse->Name = L"cboCourse";
			this->cboCourse->Size = System::Drawing::Size(590, 37);
			this->cboCourse->TabIndex = 6;
			// 
			// btnAssign
			// 
			this->btnAssign->Location = System::Drawing::Point(65, 280);
			this->btnAssign->Name = L"btnAssign";
			this->btnAssign->Size = System::Drawing::Size(124, 39);
			this->btnAssign->TabIndex = 7;
			this->btnAssign->Text = L"Assign";
			this->btnAssign->UseVisualStyleBackColor = true;
			this->btnAssign->Click += gcnew System::EventHandler(this, &frmCourseAssignment::btnAssign_Click);
			// 
			// btnUpdate
			// 
			this->btnUpdate->Location = System::Drawing::Point(239, 280);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(117, 39);
			this->btnUpdate->TabIndex = 8;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmCourseAssignment::btnUpdate_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Location = System::Drawing::Point(413, 280);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(126, 39);
			this->btnDelete->TabIndex = 9;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmCourseAssignment::btnDelete_Click);
			// 
			// btnClear
			// 
			this->btnClear->Location = System::Drawing::Point(587, 280);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(116, 39);
			this->btnClear->TabIndex = 10;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmCourseAssignment::btnClear_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(761, 280);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(139, 39);
			this->btnCancel->TabIndex = 11;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmCourseAssignment::btnCancel_Click);
			// 
			// dgvAssignments
			// 
			this->dgvAssignments->AllowUserToAddRows = false;
			this->dgvAssignments->AllowUserToDeleteRows = false;
			this->dgvAssignments->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvAssignments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvAssignments->Location = System::Drawing::Point(35, 360);
			this->dgvAssignments->MultiSelect = false;
			this->dgvAssignments->Name = L"dgvAssignments";
			this->dgvAssignments->ReadOnly = true;
			this->dgvAssignments->RowHeadersVisible = false;
			this->dgvAssignments->RowHeadersWidth = 62;
			this->dgvAssignments->RowTemplate->Height = 28;
			this->dgvAssignments->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvAssignments->Size = System::Drawing::Size(920, 230);
			this->dgvAssignments->TabIndex = 12;
			this->dgvAssignments->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmCourseAssignment::dgvAssignments_CellContentClick);
			// 
			// frmCourseAssignment
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(14, 29);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1521, 905);
			this->Controls->Add(this->dgvAssignments);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAssign);
			this->Controls->Add(this->cboCourse);
			this->Controls->Add(this->cboFaculty);
			this->Controls->Add(this->cboSemester);
			this->Controls->Add(this->lblCourse);
			this->Controls->Add(this->lblFaculty);
			this->Controls->Add(this->lblSemester);
			this->Controls->Add(this->lblTitle);
			this->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Margin = System::Windows::Forms::Padding(5, 4, 5, 4);
			this->MaximizeBox = false;
			this->Name = L"frmCourseAssignment";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Faculty Course Assignment";
			this->Load += gcnew System::EventHandler(this, &frmCourseAssignment::frmCourseAssignment_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAssignments))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
		private:

			DataTable^ GetData(String^ query)
			{
				sqlConn->ConnectionString =
					DatabaseConfig::GetConnectionString();

				DataTable^ dt = gcnew DataTable();

				MySqlDataAdapter^ da =
					gcnew MySqlDataAdapter(query, sqlConn);

				da->Fill(dt);

				return dt;
			}

			void LoadSemesters()
			{
				cboSemester->DisplayMember = "SemesterDisplay";
				cboSemester->ValueMember = "id";

				cboSemester->DataSource = GetData(
					"SELECT id, "
					"CONCAT(AcademicYear, ' - ', SemesterName) "
					"AS SemesterDisplay "
					"FROM academic_semesters "
					"ORDER BY StartDate DESC"
				);

				cboSemester->SelectedIndex = -1;
			}

			void LoadFaculty()
			{
				cboFaculty->DisplayMember = "FacultyName";
				cboFaculty->ValueMember = "id";

				cboFaculty->DataSource = GetData(
					"SELECT s.id, "
					"CONCAT(p.FirstName, ' ', p.LastName, "
					"' (', s.StaffNumber, ')') AS FacultyName "
					"FROM staff s "
					"INNER JOIN person p ON s.PersonId = p.id "
					"WHERE s.StaffType = 'Faculty' "
					"ORDER BY p.FirstName, p.LastName"
				);

				cboFaculty->SelectedIndex = -1;
			}

			void LoadCourses()
			{
				cboCourse->DisplayMember = "CourseDisplay";
				cboCourse->ValueMember = "id";

				cboCourse->DataSource = GetData(
					"SELECT id, "
					"CONCAT(CourseCode, ' - ', CourseTitle) "
					"AS CourseDisplay "
					"FROM courses "
					"ORDER BY CourseCode"
				);

				cboCourse->SelectedIndex = -1;
			}

			void LoadAssignments()
			{
				dgvAssignments->DataSource = GetData(
					"SELECT ca.id, "
					"ca.StaffId, ca.CourseId, "
					"ca.AcademicSemesterId, "
					"CONCAT(p.FirstName, ' ', p.LastName) "
					"AS FacultyName, "
					"c.CourseCode, c.CourseTitle, "
					"CONCAT(a.AcademicYear, ' - ', "
					"a.SemesterName) AS AcademicSemester "
					"FROM course_assignments ca "
					"INNER JOIN staff s ON ca.StaffId = s.id "
					"INNER JOIN person p ON s.PersonId = p.id "
					"INNER JOIN courses c ON ca.CourseId = c.id "
					"INNER JOIN academic_semesters a "
					"ON ca.AcademicSemesterId = a.id "
					"ORDER BY a.StartDate DESC, c.CourseCode"
				);

				dgvAssignments->Columns["id"]->Visible = false;

				dgvAssignments->Columns["StaffId"]->Visible = false;

				dgvAssignments->Columns["CourseId"]->Visible = false;

				dgvAssignments->Columns["AcademicSemesterId"]
					->Visible = false;

				dgvAssignments->Columns["FacultyName"]
					->HeaderText = "Faculty Member";

				dgvAssignments->Columns["CourseCode"]
					->HeaderText = "Course Code";

				dgvAssignments->Columns["CourseTitle"]
					->HeaderText = "Course Title";

				dgvAssignments->Columns["AcademicSemester"]
					->HeaderText = "Academic Semester";

				dgvAssignments->ClearSelection();
			}

			bool ValidateFields()
			{
				if (cboSemester->SelectedIndex == -1 ||
					cboFaculty->SelectedIndex == -1 ||
					cboCourse->SelectedIndex == -1)
				{
					MessageBox::Show(
						"Please select a semester, faculty member and course.",
						"Validation Error",
						MessageBoxButtons::OK,
						MessageBoxIcon::Warning);

					return false;
				}

				return true;
			}

			void ClearFields()
			{
				cboSemester->SelectedIndex = -1;
				cboFaculty->SelectedIndex = -1;
				cboCourse->SelectedIndex = -1;

				selectedAssignmentId = 0;

				dgvAssignments->ClearSelection();
			}
	private: System::Void frmCourseAssignment_Load(System::Object^ sender, System::EventArgs^ e) {
		try
		{
			LoadSemesters();
			LoadFaculty();
			LoadCourses();
			LoadAssignments();
		}
		catch (Exception^ ex)
		{

			MessageBox::Show(
				"Failed to load assignment data: " + ex->Message,
				"Database Error",
				MessageBoxButtons::OK,
				MessageBoxIcon::Error);
		}
	}
private: System::Void btnAssign_Click(System::Object^ sender, System::EventArgs^ e) {
	if (!ValidateFields())
	{
		return;
	}

	try
	{
		sqlConn->ConnectionString =
			DatabaseConfig::GetConnectionString();

		sqlConn->Open();

		MySqlCommand^ cmd = gcnew MySqlCommand(
			"INSERT INTO course_assignments "
			"(StaffId, CourseId, AcademicSemesterId) "
			"VALUES (@staffId, @courseId, @semesterId)",
			sqlConn);

		cmd->Parameters->AddWithValue(
			"@staffId", cboFaculty->SelectedValue);

		cmd->Parameters->AddWithValue(
			"@courseId", cboCourse->SelectedValue);

		cmd->Parameters->AddWithValue(
			"@semesterId", cboSemester->SelectedValue);

		cmd->ExecuteNonQuery();

		sqlConn->Close();

		MessageBox::Show(
			"Course assigned successfully.",
			"Success",
			MessageBoxButtons::OK,
			MessageBoxIcon::Information);

		LoadAssignments();
		ClearFields();
	}
	catch (MySqlException^ ex)
	{
		if (ex->Number == 1062)
		{
			MessageBox::Show(
				"This course has already been assigned "
				"to this faculty member for the selected semester.");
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
	finally
	{
		if (sqlConn->State == ConnectionState::Open)
		{
			sqlConn->Close();
		}
	}
}
private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
	ClearFields();
}
private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}
private: System::Void dgvAssignments_CellContentClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
	if (e->RowIndex < 0)
	{
		return;
	}

	DataGridViewRow^ row =
		dgvAssignments->Rows[e->RowIndex];

	selectedAssignmentId =
		Convert::ToInt32(row->Cells["id"]->Value);

	cboFaculty->SelectedValue =
		row->Cells["StaffId"]->Value;

	cboCourse->SelectedValue =
		row->Cells["CourseId"]->Value;

	cboSemester->SelectedValue =
		row->Cells["AcademicSemesterId"]->Value;
}
private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
	if (selectedAssignmentId == 0)
	{
		MessageBox::Show(
			"Please select an assignment to update.");
		return;
	}

	if (!ValidateFields())
	{
		return;
	}

	try
	{
		sqlConn->ConnectionString =
			DatabaseConfig::GetConnectionString();

		sqlConn->Open();

		MySqlCommand^ cmd = gcnew MySqlCommand(
			"UPDATE course_assignments SET "
			"StaffId = @staffId, "
			"CourseId = @courseId, "
			"AcademicSemesterId = @semesterId "
			"WHERE id = @id",
			sqlConn);

		cmd->Parameters->AddWithValue(
			"@staffId", cboFaculty->SelectedValue);

		cmd->Parameters->AddWithValue(
			"@courseId", cboCourse->SelectedValue);

		cmd->Parameters->AddWithValue(
			"@semesterId", cboSemester->SelectedValue);

		cmd->Parameters->AddWithValue(
			"@id", selectedAssignmentId);

		cmd->ExecuteNonQuery();

		sqlConn->Close();

		MessageBox::Show(
			"Assignment updated successfully.");

		LoadAssignments();
		ClearFields();
	}
	catch (MySqlException^ ex)
	{
		if (ex->Number == 1062)
		{
			MessageBox::Show(
				"This course assignment already exists.");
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
	finally
	{
		if (sqlConn->State == ConnectionState::Open)
		{
			sqlConn->Close();
		}
	}
}
private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
	if (selectedAssignmentId == 0)
	{
		MessageBox::Show(
			"Please select an assignment to delete.");
		return;
	}

	System::Windows::Forms::DialogResult result =
		MessageBox::Show(
			"Are you sure you want to delete "
			"this course assignment?",
			"Confirm Delete",
			MessageBoxButtons::YesNo,
			MessageBoxIcon::Warning);

	if (result != System::Windows::Forms::DialogResult::Yes)
	{
		return;
	}

	try
	{
		sqlConn->ConnectionString =
			DatabaseConfig::GetConnectionString();

		sqlConn->Open();

		MySqlCommand^ cmd = gcnew MySqlCommand(
			"DELETE FROM course_assignments "
			"WHERE id = @id",
			sqlConn);

		cmd->Parameters->AddWithValue(
			"@id", selectedAssignmentId);

		cmd->ExecuteNonQuery();

		sqlConn->Close();

		MessageBox::Show(
			"Assignment deleted successfully.");

		LoadAssignments();
		ClearFields();
	}
	catch (Exception^ ex)
	{
		MessageBox::Show(
			"Failed to delete assignment: "
			+ ex->Message);
	}
	finally
	{
		if (sqlConn->State == ConnectionState::Open)
		{
			sqlConn->Close();
		}
	}
}
};
}
