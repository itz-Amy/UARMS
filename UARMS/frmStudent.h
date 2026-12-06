#pragma once
#include "PasswordHasher.h"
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
	/// Summary for frmStudent
	/// </summary>
	public ref class frmStudent : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataAdapter^ sqlDA = gcnew MySqlDataAdapter();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		
		int globalStudentID = 0;
	
		 int globalPersonID = 0;

	public:
		frmStudent(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
			cboGender->Items->AddRange(gcnew array<Object^>{ "Male", "Female", "Other" });
			LoadProgrammes();
			LoadData();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmStudent()
		{
			if (components)
			{
				delete components;
			}
		}
		void LoadProgrammes() {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			DataTable^ dt = gcnew DataTable();
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
				"SELECT id, Programme FROM programmes ORDER BY Programme", sqlConn);
			da->Fill(dt);
			cboProgramme->DisplayMember = "Programme";
			cboProgramme->ValueMember = "id";
			cboProgramme->DataSource = dt;
			cboProgramme->SelectedIndex = -1;
		}

		void LoadData() {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			DataTable^ dt = gcnew DataTable();
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
				"SELECT s.id, s.IndexNumber, p.FirstName, p.LastName, p.Email, "
				"pr.Programme, s.YearAdmitted "
				"FROM student s JOIN person p ON s.PersonId = p.id "
				"JOIN programmes pr ON s.ProgrammeId = pr.id ORDER BY s.id DESC", sqlConn);
			da->Fill(dt);
			dataGridView1->DataSource = dt;
		}

		void ClearForm() {
			txtFName->Text = "";
			txtLName->Text = "";
			txtEmail->Text = "";
			txtPhone->Text = "";
			txtAddress->Text = "";
			txtIndexNumber->Text = "";
			txtYearAdmitted->Text = "";
			cboGender->SelectedIndex = -1;
			cboProgramme->SelectedIndex = -1;
			globalStudentID = 0;
			globalPersonID = 0;
		}

		void RemovePerson(String^ email) {
			try {
				MySqlConnection^ c = gcnew MySqlConnection(
					DatabaseConfig::GetConnectionString());
				c->Open();
				MySqlCommand^ d = gcnew MySqlCommand("DELETE FROM person WHERE Email = @email", c);
				d->Parameters->AddWithValue("@email", email);
				d->ExecuteNonQuery();
				c->Close();
			}
			catch (Exception^) {}
		}

		bool ValidateFields(int% year) {
			int y = 0;
			if (txtFName->Text->Trim() == "" || txtLName->Text->Trim() == "" ||
				txtEmail->Text->Trim() == "" || txtIndexNumber->Text->Trim() == "" ||
				cboProgramme->SelectedIndex < 0 || cboGender->SelectedIndex < 0 ||
				!Int32::TryParse(txtYearAdmitted->Text->Trim(), y)) {
				MessageBox::Show("Please complete all required fields (year must be a number)",
					"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (!txtEmail->Text->Contains("@")) {
				MessageBox::Show("Enter a valid email address", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			year = y;
			return true;
		}


	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::TextBox^ txtFName;
	private: System::Windows::Forms::TextBox^ txtLName;
	private: System::Windows::Forms::DateTimePicker^ dtpDOB;
	private: System::Windows::Forms::TextBox^ txtEmail;
	private: System::Windows::Forms::TextBox^ txtPhone;
	private: System::Windows::Forms::TextBox^ txtAddress;
	private: System::Windows::Forms::TextBox^ txtYearAdmitted;
	private: System::Windows::Forms::TextBox^ txtIndexNumber;
	private: System::Windows::Forms::ComboBox^ cboGender;
	private: System::Windows::Forms::Label^ label12;





	private: System::Windows::Forms::TextBox^ txtFind;
	private: System::Windows::Forms::ComboBox^ cboProgramme;


	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Label^ label6;





	private: System::Windows::Forms::Label^ label9;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Label^ label10;
	private: System::Windows::Forms::Label^ label11;
	private: System::Windows::Forms::Button^ btnFind;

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
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->txtFName = (gcnew System::Windows::Forms::TextBox());
			this->txtLName = (gcnew System::Windows::Forms::TextBox());
			this->dtpDOB = (gcnew System::Windows::Forms::DateTimePicker());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->txtPhone = (gcnew System::Windows::Forms::TextBox());
			this->txtAddress = (gcnew System::Windows::Forms::TextBox());
			this->txtYearAdmitted = (gcnew System::Windows::Forms::TextBox());
			this->txtIndexNumber = (gcnew System::Windows::Forms::TextBox());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->cboProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label9 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->label10 = (gcnew System::Windows::Forms::Label());
			this->label11 = (gcnew System::Windows::Forms::Label());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->cboGender = (gcnew System::Windows::Forms::ComboBox());
			this->label12 = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(46, 141);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(137, 29);
			this->label1->TabIndex = 0;
			this->label1->Text = L"First Name:";
			this->label1->Click += gcnew System::EventHandler(this, &frmStudent::label1_Click);
			// 
			// txtFName
			// 
			this->txtFName->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtFName->Location = System::Drawing::Point(187, 140);
			this->txtFName->Name = L"txtFName";
			this->txtFName->Size = System::Drawing::Size(305, 32);
			this->txtFName->TabIndex = 1;
			// 
			// txtLName
			// 
			this->txtLName->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtLName->Location = System::Drawing::Point(684, 140);
			this->txtLName->Name = L"txtLName";
			this->txtLName->Size = System::Drawing::Size(326, 32);
			this->txtLName->TabIndex = 2;
			// 
			// dtpDOB
			// 
			this->dtpDOB->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->dtpDOB->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpDOB->Location = System::Drawing::Point(150, 193);
			this->dtpDOB->Name = L"dtpDOB";
			this->dtpDOB->Size = System::Drawing::Size(136, 32);
			this->dtpDOB->TabIndex = 3;
			// 
			// txtEmail
			// 
			this->txtEmail->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtEmail->Location = System::Drawing::Point(150, 252);
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->Size = System::Drawing::Size(393, 32);
			this->txtEmail->TabIndex = 4;
			// 
			// txtPhone
			// 
			this->txtPhone->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtPhone->Location = System::Drawing::Point(746, 251);
			this->txtPhone->Name = L"txtPhone";
			this->txtPhone->Size = System::Drawing::Size(305, 32);
			this->txtPhone->TabIndex = 5;
			// 
			// txtAddress
			// 
			this->txtAddress->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtAddress->Location = System::Drawing::Point(187, 321);
			this->txtAddress->Name = L"txtAddress";
			this->txtAddress->Size = System::Drawing::Size(466, 32);
			this->txtAddress->TabIndex = 6;
			// 
			// txtYearAdmitted
			// 
			this->txtYearAdmitted->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtYearAdmitted->Location = System::Drawing::Point(808, 459);
			this->txtYearAdmitted->Name = L"txtYearAdmitted";
			this->txtYearAdmitted->Size = System::Drawing::Size(121, 32);
			this->txtYearAdmitted->TabIndex = 7;
			// 
			// txtIndexNumber
			// 
			this->txtIndexNumber->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtIndexNumber->Location = System::Drawing::Point(214, 382);
			this->txtIndexNumber->Name = L"txtIndexNumber";
			this->txtIndexNumber->Size = System::Drawing::Size(356, 32);
			this->txtIndexNumber->TabIndex = 8;
			// 
			// txtFind
			// 
			this->txtFind->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtFind->Location = System::Drawing::Point(848, 755);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(106, 32);
			this->txtFind->TabIndex = 9;
			// 
			// cboProgramme
			// 
			this->cboProgramme->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboProgramme->FormattingEnabled = true;
			this->cboProgramme->Location = System::Drawing::Point(216, 457);
			this->cboProgramme->Name = L"cboProgramme";
			this->cboProgramme->Size = System::Drawing::Size(327, 34);
			this->cboProgramme->TabIndex = 10;
			// 
			// btnUpdate
			// 
			this->btnUpdate->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnUpdate->Location = System::Drawing::Point(268, 499);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(132, 47);
			this->btnUpdate->TabIndex = 14;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmStudent::btnUpdate_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnCancel->Location = System::Drawing::Point(672, 497);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(161, 48);
			this->btnCancel->TabIndex = 13;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmStudent::btnCancel_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDelete->Location = System::Drawing::Point(471, 497);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(149, 49);
			this->btnDelete->TabIndex = 12;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmStudent::btnDelete_Click);
			// 
			// btnSave
			// 
			this->btnSave->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnSave->Location = System::Drawing::Point(58, 499);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(141, 48);
			this->btnSave->TabIndex = 11;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmStudent::btnSave_Click);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->Location = System::Drawing::Point(541, 141);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(134, 29);
			this->label2->TabIndex = 15;
			this->label2->Text = L"Last Name:";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label3->Location = System::Drawing::Point(49, 189);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(71, 29);
			this->label3->TabIndex = 16;
			this->label3->Text = L"DOB:";
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label4->Location = System::Drawing::Point(53, 254);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(80, 29);
			this->label4->TabIndex = 17;
			this->label4->Text = L"Email:";
			this->label4->Click += gcnew System::EventHandler(this, &frmStudent::label4_Click);
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label5->Location = System::Drawing::Point(46, 388);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(170, 29);
			this->label5->TabIndex = 18;
			this->label5->Text = L"Index Number:";
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label6->Location = System::Drawing::Point(621, 460);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(171, 29);
			this->label6->TabIndex = 19;
			this->label6->Text = L"Year Admitted:";
			// 
			// label9
			// 
			this->label9->AutoSize = true;
			this->label9->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label9->Location = System::Drawing::Point(46, 465);
			this->label9->Name = L"label9";
			this->label9->Size = System::Drawing::Size(140, 29);
			this->label9->TabIndex = 22;
			this->label9->Text = L"Programme";
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label7->Location = System::Drawing::Point(558, 253);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(182, 29);
			this->label7->TabIndex = 23;
			this->label7->Text = L"Phone Number:";
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label8->Location = System::Drawing::Point(46, 327);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(108, 29);
			this->label8->TabIndex = 24;
			this->label8->Text = L"Address:";
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(54, 568);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersWidth = 62;
			this->dataGridView1->RowTemplate->Height = 28;
			this->dataGridView1->Size = System::Drawing::Size(1011, 169);
			this->dataGridView1->TabIndex = 25;
			// 
			// label10
			// 
			this->label10->AutoSize = true;
			this->label10->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label10->Location = System::Drawing::Point(330, 53);
			this->label10->Name = L"label10";
			this->label10->Size = System::Drawing::Size(323, 37);
			this->label10->TabIndex = 26;
			this->label10->Text = L"Student Registeration";
			// 
			// label11
			// 
			this->label11->AutoSize = true;
			this->label11->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label11->Location = System::Drawing::Point(649, 751);
			this->label11->Name = L"label11";
			this->label11->Size = System::Drawing::Size(184, 29);
			this->label11->TabIndex = 27;
			this->label11->Text = L"Find Student ID:";
			// 
			// btnFind
			// 
			this->btnFind->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnFind->Location = System::Drawing::Point(976, 745);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(124, 42);
			this->btnFind->TabIndex = 28;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmStudent::btnFind_Click);
			// 
			// cboGender
			// 
			this->cboGender->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboGender->FormattingEnabled = true;
			this->cboGender->Location = System::Drawing::Point(405, 193);
			this->cboGender->Name = L"cboGender";
			this->cboGender->Size = System::Drawing::Size(165, 28);
			this->cboGender->TabIndex = 29;
			// 
			// label12
			// 
			this->label12->AutoSize = true;
			this->label12->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label12->Location = System::Drawing::Point(300, 192);
			this->label12->Name = L"label12";
			this->label12->Size = System::Drawing::Size(100, 29);
			this->label12->TabIndex = 30;
			this->label12->Text = L"Gender:";
			// 
			// frmStudent
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1180, 789);
			this->Controls->Add(this->label12);
			this->Controls->Add(this->cboGender);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->label11);
			this->Controls->Add(this->label10);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->label8);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->label9);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->cboProgramme);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->txtIndexNumber);
			this->Controls->Add(this->txtYearAdmitted);
			this->Controls->Add(this->txtAddress);
			this->Controls->Add(this->txtPhone);
			this->Controls->Add(this->txtEmail);
			this->Controls->Add(this->dtpDOB);
			this->Controls->Add(this->txtLName);
			this->Controls->Add(this->txtFName);
			this->Controls->Add(this->label1);
			this->Name = L"frmStudent";
			this->Text = L"Student Registration";
			this->Load += gcnew System::EventHandler(this, &frmStudent::frmStudent_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void frmStudent_Load(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void label4_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
	int year;
	if (txtFName->Text->Trim() == "" || txtLName->Text->Trim() == "" ||
		txtEmail->Text->Trim() == "" || txtIndexNumber->Text->Trim() == "" ||
		cboProgramme->SelectedIndex < 0 || cboGender->SelectedIndex < 0 ||
		!Int32::TryParse(txtYearAdmitted->Text->Trim(), year)) {
		MessageBox::Show("Please complete all required fields (year must be a number)",
			"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}
	if (!txtEmail->Text->Contains("@")) {
		MessageBox::Show("Enter a valid email address", "Data Entry Error",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}

	String^ email = txtEmail->Text->Trim();
	String^ indexNumber = txtIndexNumber->Text->Trim();
	String^ dob = dtpDOB->Value.ToString("yyyy-MM-dd");   // date only, no time part
	bool createdPerson = false;
	String^ step = "connecting";

	try {
		if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
		sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
		sqlConn->Open();
		sqlCmd->Connection = sqlConn;

		step = "checking duplicates";
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText =
			"SELECT (SELECT COUNT(*) FROM person WHERE Email = @email) AS e, "
			"(SELECT COUNT(*) FROM student WHERE IndexNumber = @idx) AS i";
		sqlCmd->Parameters->AddWithValue("@email", email);
		sqlCmd->Parameters->AddWithValue("@idx", indexNumber);
		sqlDR = sqlCmd->ExecuteReader();
		sqlDR->Read();
		bool exists = Convert::ToInt32(sqlDR["e"]) > 0 || Convert::ToInt32(sqlDR["i"]) > 0;
		sqlDR->Close();
		if (exists) {
			sqlConn->Close();
			MessageBox::Show("That email or index number already exists", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		step = "saving person";
		createdPerson = true;   // set BEFORE the insert: the row may exist even if the driver throws
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText =
			"INSERT INTO person (FirstName, LastName, DOB, Gender, Email, Phone, Address) "
			"VALUES (@fn, @ln, @dob, @gender, @email, @phone, @addr)";
		sqlCmd->Parameters->AddWithValue("@fn", txtFName->Text->Trim());
		sqlCmd->Parameters->AddWithValue("@ln", txtLName->Text->Trim());
		sqlCmd->Parameters->AddWithValue("@dob", dob);
		sqlCmd->Parameters->AddWithValue("@gender", cboGender->Text);
		sqlCmd->Parameters->AddWithValue("@email", email);
		sqlCmd->Parameters->AddWithValue("@phone", txtPhone->Text->Trim());
		sqlCmd->Parameters->AddWithValue("@addr", txtAddress->Text->Trim());
		sqlCmd->ExecuteNonQuery();

		step = "saving student";
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText =
			"INSERT INTO student (PersonId, IndexNumber, ProgrammeId, YearAdmitted) "
			"VALUES ((SELECT id FROM person WHERE Email = @email), @idx, @prog, @year)";
		sqlCmd->Parameters->AddWithValue("@email", email);
		sqlCmd->Parameters->AddWithValue("@idx", indexNumber);
		sqlCmd->Parameters->AddWithValue("@prog", Convert::ToInt32(cboProgramme->SelectedValue));
		sqlCmd->Parameters->AddWithValue("@year", year);
		sqlCmd->ExecuteNonQuery();

		step = "saving login account";
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText =
			"INSERT INTO users (PersonId, PasswordHash, Role) "
			"VALUES ((SELECT id FROM person WHERE Email = @email), @pwd, 3)";
		sqlCmd->Parameters->AddWithValue("@email", email);
		sqlCmd->Parameters->AddWithValue("@pwd", PasswordHasher::HashPassword(indexNumber));
		sqlCmd->ExecuteNonQuery();

		createdPerson = false;   // all three rows saved, nothing to undo
		sqlConn->Close();

		MessageBox::Show("Student saved successfully");
		LoadData();
		ClearForm();
	}
	catch (MySqlException^ mex) {
		if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
		if (createdPerson) { RemovePerson(email); }
		if (mex->Number == 1062) {
			MessageBox::Show("That email or index number already exists", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
		else {
			MessageBox::Show("Failed while " + step + ":\n" + mex->Message, "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}
	catch (Exception^ ex) {
		if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
		if (createdPerson) { RemovePerson(email); }
		MessageBox::Show("Failed while " + step + ":\n" + ex->Message, "Data Entry Error",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
	}
}
private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}
private: System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
	String^ idx = txtFind->Text->Trim();
	if (idx == "") {
		MessageBox::Show("Enter an index number to find", "Data Entry Error",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}
	try {
		if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
		sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
		sqlConn->Open();
		sqlCmd->Connection = sqlConn;
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText =
			"SELECT s.id AS StudentId, p.id AS PersonId, p.FirstName, p.LastName, p.DOB, "
			"p.Gender, p.Email, p.Phone, p.Address, s.IndexNumber, s.ProgrammeId, s.YearAdmitted "
			"FROM student s JOIN person p ON s.PersonId = p.id WHERE s.IndexNumber = @idx";
		sqlCmd->Parameters->AddWithValue("@idx", idx);
		sqlDR = sqlCmd->ExecuteReader();
		if (sqlDR->Read()) {
			globalStudentID = Convert::ToInt32(sqlDR["StudentId"]);
			globalPersonID = Convert::ToInt32(sqlDR["PersonId"]);
			txtFName->Text = Convert::ToString(sqlDR["FirstName"]);
			txtLName->Text = Convert::ToString(sqlDR["LastName"]);
			if (sqlDR["DOB"] != DBNull::Value) {
				dtpDOB->Value = Convert::ToDateTime(sqlDR["DOB"]);
			}
			cboGender->Text = Convert::ToString(sqlDR["Gender"]);
			txtEmail->Text = Convert::ToString(sqlDR["Email"]);
			txtPhone->Text = Convert::ToString(sqlDR["Phone"]);
			txtAddress->Text = Convert::ToString(sqlDR["Address"]);
			txtIndexNumber->Text = Convert::ToString(sqlDR["IndexNumber"]);
			cboProgramme->SelectedValue = Convert::ToInt32(sqlDR["ProgrammeId"]);
			txtYearAdmitted->Text = Convert::ToString(sqlDR["YearAdmitted"]);
		}
		else {
			MessageBox::Show("No student with that index number", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
		sqlDR->Close();
		sqlConn->Close();
	}
	catch (Exception^ ex) {
		if (sqlDR != nullptr && !sqlDR->IsClosed) { sqlDR->Close(); }
		if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
		MessageBox::Show("Error: " + ex->Message, "Data Entry Error",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
	}
}
private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
	if (globalStudentID == 0 || globalPersonID == 0) {
		MessageBox::Show("Find a student first", "Select Student",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}
	int year;
	if (!ValidateFields(year)) { return; }

	String^ email = txtEmail->Text->Trim();
	String^ indexNumber = txtIndexNumber->Text->Trim();
	String^ dob = dtpDOB->Value.ToString("yyyy-MM-dd");
	String^ step = "connecting";

	try {
		if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
		sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
		sqlConn->Open();
		sqlCmd->Connection = sqlConn;

		step = "checking duplicates";
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText =
			"SELECT (SELECT COUNT(*) FROM person WHERE Email = @email AND id <> @pid) AS e, "
			"(SELECT COUNT(*) FROM student WHERE IndexNumber = @idx AND id <> @sid) AS i";
		sqlCmd->Parameters->AddWithValue("@email", email);
		sqlCmd->Parameters->AddWithValue("@pid", globalPersonID);
		sqlCmd->Parameters->AddWithValue("@idx", indexNumber);
		sqlCmd->Parameters->AddWithValue("@sid", globalStudentID);
		sqlDR = sqlCmd->ExecuteReader();
		sqlDR->Read();
		bool exists = Convert::ToInt32(sqlDR["e"]) > 0 || Convert::ToInt32(sqlDR["i"]) > 0;
		sqlDR->Close();
		if (exists) {
			sqlConn->Close();
			MessageBox::Show("That email or index number belongs to another student", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		step = "updating person";
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText =
			"UPDATE person SET FirstName=@fn, LastName=@ln, DOB=@dob, Gender=@gender, "
			"Email=@email, Phone=@phone, Address=@addr WHERE id=@pid";
		sqlCmd->Parameters->AddWithValue("@fn", txtFName->Text->Trim());
		sqlCmd->Parameters->AddWithValue("@ln", txtLName->Text->Trim());
		sqlCmd->Parameters->AddWithValue("@dob", dob);
		sqlCmd->Parameters->AddWithValue("@gender", cboGender->Text);
		sqlCmd->Parameters->AddWithValue("@email", email);
		sqlCmd->Parameters->AddWithValue("@phone", txtPhone->Text->Trim());
		sqlCmd->Parameters->AddWithValue("@addr", txtAddress->Text->Trim());
		sqlCmd->Parameters->AddWithValue("@pid", globalPersonID);
		sqlCmd->ExecuteNonQuery();

		step = "updating student";
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText =
			"UPDATE student SET IndexNumber=@idx, ProgrammeId=@prog, YearAdmitted=@year WHERE id=@sid";
		sqlCmd->Parameters->AddWithValue("@idx", indexNumber);
		sqlCmd->Parameters->AddWithValue("@prog", Convert::ToInt32(cboProgramme->SelectedValue));
		sqlCmd->Parameters->AddWithValue("@year", year);
		sqlCmd->Parameters->AddWithValue("@sid", globalStudentID);
		sqlCmd->ExecuteNonQuery();

		sqlConn->Close();
		MessageBox::Show("Student updated successfully");
		LoadData();
		ClearForm();
	}
	catch (Exception^ ex) {
		if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
		MessageBox::Show("Failed while " + step + ":\n" + ex->Message, "Data Entry Error",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
	}
}

private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
	if (globalPersonID == 0) {
		MessageBox::Show("Find a student first", "Select Student",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}
	if (MessageBox::Show("Delete this student and their login account?", "Confirm Delete",
		MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::No) {
		return;
	}
	try {
		if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
		sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
		sqlConn->Open();
		sqlCmd->Connection = sqlConn;
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText = "DELETE FROM person WHERE id = @pid";
		sqlCmd->Parameters->AddWithValue("@pid", globalPersonID);
		sqlCmd->ExecuteNonQuery();
		sqlConn->Close();
		MessageBox::Show("Student deleted successfully");
		LoadData();
		ClearForm();
	}
	catch (Exception^ ex) {
		if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
		MessageBox::Show("Could not delete: " + ex->Message, "Data Entry Error",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
	}
}

};
}
