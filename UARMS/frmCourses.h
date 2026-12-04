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
	/// Summary for frmCourses
	/// </summary>
	public ref class frmCourses : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataAdapter^ sqlDA = gcnew MySqlDataAdapter();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		
		int globalCourseID = 0;

	public:
		frmCourses(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
			LoadProgrammes();
			cboLevel->Items->Clear();
			cboLevel->Items->AddRange(gcnew array<Object^>{ "100", "200", "300", "400", "500", "600", "700" });
			cboSemester->Items->Clear();
			cboSemester->Items->AddRange(gcnew array<Object^>{ "Semester 1", "Semester 2", "Summer" });
			cboCredit->Items->Clear();
			cboCredit->Items->AddRange(gcnew array<Object^>{ "1", "2", "3", "4" });
			LoadData();
		}
		void LoadProgrammes() {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			DataTable^ dt = gcnew DataTable();
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter("SELECT id, Programme FROM programmes ORDER BY Programme", sqlConn);
			da->Fill(dt);
			cboProgramme->DataSource = dt;
			cboProgramme->DisplayMember = "Programme";
			cboProgramme->ValueMember = "id";
			cboProgramme->SelectedIndex = -1;
		}

		void LoadData() {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			DataTable^ dt = gcnew DataTable();
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
				"SELECT c.id, p.Programme, c.`Level`, c.Semester, c.CourseCode, c.CourseTitle, c.CourseCredit "
				"FROM courses c JOIN programmes p ON c.Programme = p.id ORDER BY c.id DESC", sqlConn);
			da->Fill(dt);
			dataGridView1->DataSource = dt;
		}

		void ClearForm() {
			cboProgramme->SelectedIndex = -1;
			cboLevel->SelectedIndex = -1;
			cboSemester->SelectedIndex = -1;
			cboCredit->SelectedIndex = -1;
			txtCourseCode->Text = "";
			txtCourseTitle->Text = "";
			globalCourseID = 0;
		}

		bool FieldsValid() {
			if (cboProgramme->SelectedIndex < 0 || cboLevel->SelectedIndex < 0 || cboSemester->SelectedIndex < 0 ||
				cboCredit->SelectedIndex < 0 || txtCourseCode->Text->Trim() == "" || txtCourseTitle->Text->Trim() == "") {
				MessageBox::Show("Please complete all fields", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}


	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmCourses()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::TextBox^ txtFind;
	protected:
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Button^ btnFind;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::ComboBox^ cboSemester;


	private: System::Windows::Forms::ComboBox^ cboProgramme;

	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::TextBox^ txtCourseCode;
	private: System::Windows::Forms::ComboBox^ cboCredit;





	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::ComboBox^ cboLevel;
	private: System::Windows::Forms::TextBox^ txtCourseTitle;



	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->cboSemester = (gcnew System::Windows::Forms::ComboBox());
			this->cboProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->txtCourseCode = (gcnew System::Windows::Forms::TextBox());
			this->cboCredit = (gcnew System::Windows::Forms::ComboBox());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->cboLevel = (gcnew System::Windows::Forms::ComboBox());
			this->txtCourseTitle = (gcnew System::Windows::Forms::TextBox());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// txtFind
			// 
			this->txtFind->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtFind->Location = System::Drawing::Point(716, 794);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(284, 35);
			this->txtFind->TabIndex = 33;
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label5->Location = System::Drawing::Point(498, 800);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(200, 29);
			this->label5->TabIndex = 32;
			this->label5->Text = L"Find Programme:";
			// 
			// btnFind
			// 
			this->btnFind->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnFind->Location = System::Drawing::Point(1006, 794);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(132, 35);
			this->btnFind->TabIndex = 31;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmCourses::btnFind_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(356, 562);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersWidth = 62;
			this->dataGridView1->Size = System::Drawing::Size(756, 206);
			this->dataGridView1->TabIndex = 30;
			// 
			// btnUpdate
			// 
			this->btnUpdate->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnUpdate->Location = System::Drawing::Point(531, 507);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(113, 35);
			this->btnUpdate->TabIndex = 29;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmCourses::btnUpdate_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnCancel->Location = System::Drawing::Point(875, 508);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(142, 36);
			this->btnCancel->TabIndex = 28;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmCourses::btnCancel_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDelete->Location = System::Drawing::Point(691, 507);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(130, 37);
			this->btnDelete->TabIndex = 27;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmCourses::btnDelete_Click);
			// 
			// btnSave
			// 
			this->btnSave->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnSave->Location = System::Drawing::Point(355, 507);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(122, 36);
			this->btnSave->TabIndex = 26;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmCourses::btnSave_Click);
			// 
			// cboSemester
			// 
			this->cboSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboSemester->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboSemester->FormattingEnabled = true;
			this->cboSemester->Location = System::Drawing::Point(233, 170);
			this->cboSemester->Name = L"cboSemester";
			this->cboSemester->Size = System::Drawing::Size(259, 37);
			this->cboSemester->TabIndex = 24;
			// 
			// cboProgramme
			// 
			this->cboProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboProgramme->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboProgramme->FormattingEnabled = true;
			this->cboProgramme->Location = System::Drawing::Point(233, 51);
			this->cboProgramme->Name = L"cboProgramme";
			this->cboProgramme->Size = System::Drawing::Size(539, 37);
			this->cboProgramme->TabIndex = 23;
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label4->Location = System::Drawing::Point(38, 178);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(123, 29);
			this->label4->TabIndex = 22;
			this->label4->Text = L"Semester:";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label3->Location = System::Drawing::Point(38, 115);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(77, 29);
			this->label3->TabIndex = 21;
			this->label3->Text = L"Level:";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->Location = System::Drawing::Point(38, 57);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(146, 29);
			this->label2->TabIndex = 20;
			this->label2->Text = L"Programme:";
			this->label2->Click += gcnew System::EventHandler(this, &frmCourses::label2_Click);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(336, 8);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(366, 40);
			this->label1->TabIndex = 19;
			this->label1->Text = L"Programme Courses";
			// 
			// txtCourseCode
			// 
			this->txtCourseCode->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtCourseCode->Location = System::Drawing::Point(233, 243);
			this->txtCourseCode->Name = L"txtCourseCode";
			this->txtCourseCode->Size = System::Drawing::Size(259, 35);
			this->txtCourseCode->TabIndex = 39;
			// 
			// cboCredit
			// 
			this->cboCredit->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboCredit->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboCredit->FormattingEnabled = true;
			this->cboCredit->Location = System::Drawing::Point(233, 362);
			this->cboCredit->Name = L"cboCredit";
			this->cboCredit->Size = System::Drawing::Size(150, 37);
			this->cboCredit->TabIndex = 38;
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label6->Location = System::Drawing::Point(37, 370);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(168, 29);
			this->label6->TabIndex = 36;
			this->label6->Text = L"Course Credit:";
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label7->Location = System::Drawing::Point(37, 307);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(151, 29);
			this->label7->TabIndex = 35;
			this->label7->Text = L"Course Title:";
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label8->Location = System::Drawing::Point(37, 249);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(162, 29);
			this->label8->TabIndex = 34;
			this->label8->Text = L"Course Code:";
			// 
			// cboLevel
			// 
			this->cboLevel->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboLevel->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboLevel->FormattingEnabled = true;
			this->cboLevel->Location = System::Drawing::Point(233, 112);
			this->cboLevel->Name = L"cboLevel";
			this->cboLevel->Size = System::Drawing::Size(259, 37);
			this->cboLevel->TabIndex = 40;
			// 
			// txtCourseTitle
			// 
			this->txtCourseTitle->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtCourseTitle->Location = System::Drawing::Point(233, 304);
			this->txtCourseTitle->Name = L"txtCourseTitle";
			this->txtCourseTitle->Size = System::Drawing::Size(698, 35);
			this->txtCourseTitle->TabIndex = 41;
			// 
			// frmCourses
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1151, 853);
			this->Controls->Add(this->txtCourseTitle);
			this->Controls->Add(this->cboLevel);
			this->Controls->Add(this->txtCourseCode);
			this->Controls->Add(this->cboCredit);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->label8);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->cboSemester);
			this->Controls->Add(this->cboProgramme);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Name = L"frmCourses";
			this->Text = L"Courses";
			this->Load += gcnew System::EventHandler(this, &frmCourses::frmCourses_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void label2_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!FieldsValid()) { return; }
		try {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "SELECT * FROM courses WHERE CourseCode = @code";
			sqlCmd->Parameters->AddWithValue("@code", txtCourseCode->Text->Trim());
			sqlDR = sqlCmd->ExecuteReader();
			if (sqlDR->Read()) {
				sqlDR->Close();
				sqlConn->Close();
				MessageBox::Show("Course code already exists", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			sqlDR->Close();

			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "INSERT INTO courses(Programme, `Level`, Semester, CourseCode, CourseTitle, CourseCredit) "
				"VALUES (@prog, @level, @sem, @code, @title, @credit)";
			sqlCmd->Parameters->AddWithValue("@prog", Convert::ToInt32(cboProgramme->SelectedValue));
			sqlCmd->Parameters->AddWithValue("@level", Convert::ToInt32(cboLevel->Text));
			sqlCmd->Parameters->AddWithValue("@sem", cboSemester->Text);
			sqlCmd->Parameters->AddWithValue("@code", txtCourseCode->Text->Trim());
			sqlCmd->Parameters->AddWithValue("@title", txtCourseTitle->Text->Trim());
			sqlCmd->Parameters->AddWithValue("@credit", Convert::ToInt32(cboCredit->Text));
			sqlCmd->ExecuteNonQuery();
			sqlConn->Close();
			MessageBox::Show("Course is saved successfully");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			MessageBox::Show("Database Connection Error: " + ex->Message, "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}
	private: System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
		int courseID;
		if (!Int32::TryParse(txtFind->Text->Trim(), courseID) || courseID <= 0) {
			MessageBox::Show("Please enter a valid Course ID", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "SELECT * FROM courses WHERE id = @id";
			sqlCmd->Parameters->AddWithValue("@id", courseID);
			sqlDR = sqlCmd->ExecuteReader();
			if (sqlDR->Read()) {
				globalCourseID = Convert::ToInt32(sqlDR["id"]);
				cboProgramme->SelectedValue = Convert::ToInt32(sqlDR["Programme"]);
				cboLevel->Text = sqlDR["Level"]->ToString();
				cboSemester->Text = sqlDR["Semester"]->ToString();
				txtCourseCode->Text = sqlDR["CourseCode"]->ToString();
				txtCourseTitle->Text = sqlDR["CourseTitle"]->ToString();
				cboCredit->Text = sqlDR["CourseCredit"]->ToString();
			}
			else {
				MessageBox::Show("The Course ID does not exist", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
			sqlDR->Close();
			sqlConn->Close();
		}
		catch (Exception^ ex) {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			MessageBox::Show("Database Connection Error: " + ex->Message, "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalCourseID == 0) {
			MessageBox::Show("Find a course first", "Select Course");
			return;
		}
		if (!FieldsValid()) { return; }
		try {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "UPDATE courses SET Programme=@prog, `Level`=@level, Semester=@sem, "
				"CourseCode=@code, CourseTitle=@title, CourseCredit=@credit WHERE id=@id";
			sqlCmd->Parameters->AddWithValue("@prog", Convert::ToInt32(cboProgramme->SelectedValue));
			sqlCmd->Parameters->AddWithValue("@level", Convert::ToInt32(cboLevel->Text));
			sqlCmd->Parameters->AddWithValue("@sem", cboSemester->Text);
			sqlCmd->Parameters->AddWithValue("@code", txtCourseCode->Text->Trim());
			sqlCmd->Parameters->AddWithValue("@title", txtCourseTitle->Text->Trim());
			sqlCmd->Parameters->AddWithValue("@credit", Convert::ToInt32(cboCredit->Text));
			sqlCmd->Parameters->AddWithValue("@id", globalCourseID);
			sqlCmd->ExecuteNonQuery();
			sqlConn->Close();
			MessageBox::Show("Update is successful");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			MessageBox::Show("Database Connection Error: " + ex->Message, "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalCourseID == 0) {
			MessageBox::Show("Find a course first", "Select Course");
			return;
		}
		try {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "DELETE FROM courses WHERE id = @id";
			sqlCmd->Parameters->AddWithValue("@id", globalCourseID);
			sqlCmd->ExecuteNonQuery();
			sqlConn->Close();
			MessageBox::Show("The course is deleted successfully");
			LoadData();
			ClearForm();
		}
		catch (Exception^ ex) {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			MessageBox::Show("Database Connection Error: " + ex->Message, "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}
	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	private: System::Void frmCourses_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	};
}
