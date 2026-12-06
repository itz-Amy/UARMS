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
	/// Summary for frmStaff
	/// </summary>
	public ref class frmStaff : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataAdapter^ sqlDA = gcnew MySqlDataAdapter();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		
		int globalStaffID = 0;
	private: System::Windows::Forms::Label^ label13;
	private: System::Windows::Forms::ComboBox^ cboStaffType;
		   int globalPersonID = 0;

	public:
		frmStaff(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
			cboGender->Items->AddRange(gcnew array<Object^>{ "Male", "Female", "Other" });
			cboStaffType->Items->AddRange(gcnew array<Object^>{ "Admin", "Faculty" });
			LoadDepartments();
			LoadData();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmStaff()
		{
			if (components)
			{
				delete components;
			}
		}

		void LoadDepartments() {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			DataTable^ dt = gcnew DataTable();
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
				"SELECT id, Department FROM department ORDER BY Department", sqlConn);
			da->Fill(dt);
			cboDepartment->DisplayMember = "Department";
			cboDepartment->ValueMember = "id";
			cboDepartment->DataSource = dt;
			cboDepartment->SelectedIndex = -1;
		}

		void LoadData() {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			DataTable^ dt = gcnew DataTable();
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
				"SELECT s.id, s.StaffNumber, p.FirstName, p.LastName, p.Email, "
				"s.StaffType, d.Department, s.Position "
				"FROM staff s JOIN person p ON s.PersonId = p.id "
				"LEFT JOIN department d ON s.DepartmentId = d.id ORDER BY s.id DESC", sqlConn);
			da->Fill(dt);
			dataGridView1->DataSource = dt;
		}

		void ClearForm() {
			txtFName->Text = "";
			txtLName->Text = "";
			txtEmail->Text = "";
			txtPhone->Text = "";
			txtAddress->Text = "";
			txtStaffNumber->Text = "";
			txtPosition->Text = "";
			cboGender->SelectedIndex = -1;
			cboStaffType->SelectedIndex = -1;
			cboDepartment->SelectedIndex = -1;
			globalStaffID = 0;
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

		bool ValidateFields() {
			if (txtFName->Text->Trim() == "" || txtLName->Text->Trim() == "" ||
				txtEmail->Text->Trim() == "" || txtStaffNumber->Text->Trim() == "" ||
				cboGender->SelectedIndex < 0 || cboStaffType->SelectedIndex < 0) {
				MessageBox::Show("Please complete all required fields", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (!txtEmail->Text->Contains("@")) {
				MessageBox::Show("Enter a valid email address", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (cboStaffType->Text == "Faculty" && cboDepartment->SelectedIndex < 0) {
				MessageBox::Show("Faculty must belong to a department", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		// department is optional for Admin: store NULL when none is chosen
		void AddDepartmentParam(String^ name) {
			if (cboDepartment->SelectedIndex < 0) {
				sqlCmd->Parameters->AddWithValue(name, DBNull::Value);
			}
			else {
				sqlCmd->Parameters->AddWithValue(name, Convert::ToInt32(cboDepartment->SelectedValue));
			}
		}


	private: System::Windows::Forms::Label^ label12;
	protected:
	private: System::Windows::Forms::ComboBox^ cboGender;
	private: System::Windows::Forms::Button^ btnFind;
	private: System::Windows::Forms::Label^ label11;
	private: System::Windows::Forms::Label^ label10;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label9;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::ComboBox^ cboDepartment;
	private: System::Windows::Forms::TextBox^ txtFind;
	private: System::Windows::Forms::TextBox^ txtStaffNumber;
	private: System::Windows::Forms::TextBox^ txtPosition;
	private: System::Windows::Forms::TextBox^ txtAddress;
	private: System::Windows::Forms::TextBox^ txtPhone;
	private: System::Windows::Forms::TextBox^ txtEmail;
	private: System::Windows::Forms::DateTimePicker^ dtpDOB;
	private: System::Windows::Forms::TextBox^ txtLName;
	private: System::Windows::Forms::TextBox^ txtFName;
	private: System::Windows::Forms::Label^ label1;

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
			this->label12 = (gcnew System::Windows::Forms::Label());
			this->cboGender = (gcnew System::Windows::Forms::ComboBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->label11 = (gcnew System::Windows::Forms::Label());
			this->label10 = (gcnew System::Windows::Forms::Label());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label9 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->cboDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->txtStaffNumber = (gcnew System::Windows::Forms::TextBox());
			this->txtPosition = (gcnew System::Windows::Forms::TextBox());
			this->txtAddress = (gcnew System::Windows::Forms::TextBox());
			this->txtPhone = (gcnew System::Windows::Forms::TextBox());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->dtpDOB = (gcnew System::Windows::Forms::DateTimePicker());
			this->txtLName = (gcnew System::Windows::Forms::TextBox());
			this->txtFName = (gcnew System::Windows::Forms::TextBox());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label13 = (gcnew System::Windows::Forms::Label());
			this->cboStaffType = (gcnew System::Windows::Forms::ComboBox());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// label12
			// 
			this->label12->AutoSize = true;
			this->label12->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label12->Location = System::Drawing::Point(301, 133);
			this->label12->Name = L"label12";
			this->label12->Size = System::Drawing::Size(100, 29);
			this->label12->TabIndex = 59;
			this->label12->Text = L"Gender:";
			// 
			// cboGender
			// 
			this->cboGender->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboGender->FormattingEnabled = true;
			this->cboGender->Location = System::Drawing::Point(406, 134);
			this->cboGender->Name = L"cboGender";
			this->cboGender->Size = System::Drawing::Size(165, 28);
			this->cboGender->TabIndex = 58;
			// 
			// btnFind
			// 
			this->btnFind->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnFind->Location = System::Drawing::Point(977, 686);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(124, 42);
			this->btnFind->TabIndex = 57;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmStaff::btnFind_Click);
			// 
			// label11
			// 
			this->label11->AutoSize = true;
			this->label11->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label11->Location = System::Drawing::Point(650, 692);
			this->label11->Name = L"label11";
			this->label11->Size = System::Drawing::Size(149, 29);
			this->label11->TabIndex = 56;
			this->label11->Text = L"Find Staff ID:";
			// 
			// label10
			// 
			this->label10->AutoSize = true;
			this->label10->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label10->Location = System::Drawing::Point(331, -6);
			this->label10->Name = L"label10";
			this->label10->Size = System::Drawing::Size(323, 37);
			this->label10->TabIndex = 55;
			this->label10->Text = L"Student Registeration";
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(55, 509);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersWidth = 62;
			this->dataGridView1->RowTemplate->Height = 28;
			this->dataGridView1->Size = System::Drawing::Size(1011, 169);
			this->dataGridView1->TabIndex = 54;
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label8->Location = System::Drawing::Point(47, 268);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(108, 29);
			this->label8->TabIndex = 53;
			this->label8->Text = L"Address:";
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label7->Location = System::Drawing::Point(559, 194);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(182, 29);
			this->label7->TabIndex = 52;
			this->label7->Text = L"Phone Number:";
			// 
			// label9
			// 
			this->label9->AutoSize = true;
			this->label9->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label9->Location = System::Drawing::Point(47, 406);
			this->label9->Name = L"label9";
			this->label9->Size = System::Drawing::Size(146, 29);
			this->label9->TabIndex = 51;
			this->label9->Text = L"Programme:";
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label6->Location = System::Drawing::Point(622, 401);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(106, 29);
			this->label6->TabIndex = 50;
			this->label6->Text = L"Position:";
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label5->Location = System::Drawing::Point(47, 329);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(159, 29);
			this->label5->TabIndex = 49;
			this->label5->Text = L"Staff Number:";
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label4->Location = System::Drawing::Point(54, 195);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(80, 29);
			this->label4->TabIndex = 48;
			this->label4->Text = L"Email:";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label3->Location = System::Drawing::Point(50, 130);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(71, 29);
			this->label3->TabIndex = 47;
			this->label3->Text = L"DOB:";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->Location = System::Drawing::Point(542, 82);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(134, 29);
			this->label2->TabIndex = 46;
			this->label2->Text = L"Last Name:";
			// 
			// btnUpdate
			// 
			this->btnUpdate->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnUpdate->Location = System::Drawing::Point(269, 440);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(132, 47);
			this->btnUpdate->TabIndex = 45;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmStaff::btnUpdate_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnCancel->Location = System::Drawing::Point(673, 438);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(161, 48);
			this->btnCancel->TabIndex = 44;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmStaff::btnCancel_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDelete->Location = System::Drawing::Point(472, 438);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(149, 49);
			this->btnDelete->TabIndex = 43;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmStaff::btnDelete_Click);
			// 
			// btnSave
			// 
			this->btnSave->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnSave->Location = System::Drawing::Point(59, 440);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(141, 48);
			this->btnSave->TabIndex = 42;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmStaff::btnSave_Click);
			// 
			// cboDepartment
			// 
			this->cboDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboDepartment->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboDepartment->FormattingEnabled = true;
			this->cboDepartment->Location = System::Drawing::Point(217, 398);
			this->cboDepartment->Name = L"cboDepartment";
			this->cboDepartment->Size = System::Drawing::Size(327, 34);
			this->cboDepartment->TabIndex = 41;
			// 
			// txtFind
			// 
			this->txtFind->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtFind->Location = System::Drawing::Point(849, 696);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(106, 32);
			this->txtFind->TabIndex = 40;
			// 
			// txtStaffNumber
			// 
			this->txtStaffNumber->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtStaffNumber->Location = System::Drawing::Point(215, 323);
			this->txtStaffNumber->Name = L"txtStaffNumber";
			this->txtStaffNumber->Size = System::Drawing::Size(356, 32);
			this->txtStaffNumber->TabIndex = 39;
			// 
			// txtPosition
			// 
			this->txtPosition->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtPosition->Location = System::Drawing::Point(809, 400);
			this->txtPosition->Name = L"txtPosition";
			this->txtPosition->Size = System::Drawing::Size(121, 32);
			this->txtPosition->TabIndex = 38;
			// 
			// txtAddress
			// 
			this->txtAddress->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtAddress->Location = System::Drawing::Point(188, 262);
			this->txtAddress->Name = L"txtAddress";
			this->txtAddress->Size = System::Drawing::Size(466, 32);
			this->txtAddress->TabIndex = 37;
			// 
			// txtPhone
			// 
			this->txtPhone->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtPhone->Location = System::Drawing::Point(747, 192);
			this->txtPhone->Name = L"txtPhone";
			this->txtPhone->Size = System::Drawing::Size(305, 32);
			this->txtPhone->TabIndex = 36;
			// 
			// txtEmail
			// 
			this->txtEmail->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtEmail->Location = System::Drawing::Point(151, 193);
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->Size = System::Drawing::Size(393, 32);
			this->txtEmail->TabIndex = 35;
			// 
			// dtpDOB
			// 
			this->dtpDOB->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->dtpDOB->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpDOB->Location = System::Drawing::Point(151, 134);
			this->dtpDOB->Name = L"dtpDOB";
			this->dtpDOB->Size = System::Drawing::Size(136, 32);
			this->dtpDOB->TabIndex = 34;
			// 
			// txtLName
			// 
			this->txtLName->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtLName->Location = System::Drawing::Point(685, 81);
			this->txtLName->Name = L"txtLName";
			this->txtLName->Size = System::Drawing::Size(326, 32);
			this->txtLName->TabIndex = 33;
			// 
			// txtFName
			// 
			this->txtFName->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtFName->Location = System::Drawing::Point(188, 81);
			this->txtFName->Name = L"txtFName";
			this->txtFName->Size = System::Drawing::Size(305, 32);
			this->txtFName->TabIndex = 32;
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(47, 82);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(137, 29);
			this->label1->TabIndex = 31;
			this->label1->Text = L"First Name:";
			// 
			// label13
			// 
			this->label13->AutoSize = true;
			this->label13->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label13->Location = System::Drawing::Point(641, 323);
			this->label13->Name = L"label13";
			this->label13->Size = System::Drawing::Size(127, 29);
			this->label13->TabIndex = 61;
			this->label13->Text = L"Staff Type:";
			// 
			// cboStaffType
			// 
			this->cboStaffType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStaffType->FormattingEnabled = true;
			this->cboStaffType->Location = System::Drawing::Point(746, 324);
			this->cboStaffType->Name = L"cboStaffType";
			this->cboStaffType->Size = System::Drawing::Size(165, 28);
			this->cboStaffType->TabIndex = 60;
			// 
			// frmStaff
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1149, 722);
			this->Controls->Add(this->label13);
			this->Controls->Add(this->cboStaffType);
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
			this->Controls->Add(this->cboDepartment);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->txtStaffNumber);
			this->Controls->Add(this->txtPosition);
			this->Controls->Add(this->txtAddress);
			this->Controls->Add(this->txtPhone);
			this->Controls->Add(this->txtEmail);
			this->Controls->Add(this->dtpDOB);
			this->Controls->Add(this->txtLName);
			this->Controls->Add(this->txtFName);
			this->Controls->Add(this->label1);
			this->Name = L"frmStaff";
			this->Text = L"frmStaff";
			this->Load += gcnew System::EventHandler(this, &frmStaff::frmStaff_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void frmStaff_Load(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
	if (!ValidateFields()) { return; }

	String^ email = txtEmail->Text->Trim();
	String^ staffNumber = txtStaffNumber->Text->Trim();
	String^ dob = dtpDOB->Value.ToString("yyyy-MM-dd");
	int role = (cboStaffType->Text == "Admin") ? 1 : 2;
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
			"(SELECT COUNT(*) FROM staff WHERE StaffNumber = @num) AS n";
		sqlCmd->Parameters->AddWithValue("@email", email);
		sqlCmd->Parameters->AddWithValue("@num", staffNumber);
		sqlDR = sqlCmd->ExecuteReader();
		sqlDR->Read();
		bool exists = Convert::ToInt32(sqlDR["e"]) > 0 || Convert::ToInt32(sqlDR["n"]) > 0;
		sqlDR->Close();
		if (exists) {
			sqlConn->Close();
			MessageBox::Show("That email or staff number already exists", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}

		step = "saving person";
		createdPerson = true;   // set before the insert so a failure can be cleaned up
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

		step = "saving staff";
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText =
			"INSERT INTO staff (PersonId, StaffNumber, DepartmentId, Position, StaffType) "
			"VALUES ((SELECT id FROM person WHERE Email = @email), @num, @dept, @pos, @type)";
		sqlCmd->Parameters->AddWithValue("@email", email);
		sqlCmd->Parameters->AddWithValue("@num", staffNumber);
		AddDepartmentParam("@dept");
		sqlCmd->Parameters->AddWithValue("@pos", txtPosition->Text->Trim());
		sqlCmd->Parameters->AddWithValue("@type", cboStaffType->Text);
		sqlCmd->ExecuteNonQuery();

		step = "saving login account";
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText =
			"INSERT INTO users (PersonId, PasswordHash, Role) "
			"VALUES ((SELECT id FROM person WHERE Email = @email), @pwd, @role)";
		sqlCmd->Parameters->AddWithValue("@email", email);
		sqlCmd->Parameters->AddWithValue("@pwd", PasswordHasher::HashPassword(staffNumber));
		sqlCmd->Parameters->AddWithValue("@role", role);
		sqlCmd->ExecuteNonQuery();

		createdPerson = false;   // all three rows saved
		sqlConn->Close();

		MessageBox::Show("Staff member saved successfully");
		LoadData();
		ClearForm();
	}
	catch (MySqlException^ mex) {
		if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
		if (createdPerson) { RemovePerson(email); }
		if (mex->Number == 1062) {
			MessageBox::Show("That email or staff number already exists", "Data Entry Error",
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

private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
	if (globalStaffID == 0 || globalPersonID == 0) {
		MessageBox::Show("Find a staff member first", "Select Staff",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}
	if (!ValidateFields()) { return; }

	String^ email = txtEmail->Text->Trim();
	String^ staffNumber = txtStaffNumber->Text->Trim();
	String^ dob = dtpDOB->Value.ToString("yyyy-MM-dd");
	int role = (cboStaffType->Text == "Admin") ? 1 : 2;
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
			"(SELECT COUNT(*) FROM staff WHERE StaffNumber = @num AND id <> @sid) AS n";
		sqlCmd->Parameters->AddWithValue("@email", email);
		sqlCmd->Parameters->AddWithValue("@pid", globalPersonID);
		sqlCmd->Parameters->AddWithValue("@num", staffNumber);
		sqlCmd->Parameters->AddWithValue("@sid", globalStaffID);
		sqlDR = sqlCmd->ExecuteReader();
		sqlDR->Read();
		bool exists = Convert::ToInt32(sqlDR["e"]) > 0 || Convert::ToInt32(sqlDR["n"]) > 0;
		sqlDR->Close();
		if (exists) {
			sqlConn->Close();
			MessageBox::Show("That email or staff number belongs to someone else", "Data Entry Error",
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

		step = "updating staff";
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText =
			"UPDATE staff SET StaffNumber=@num, DepartmentId=@dept, Position=@pos, "
			"StaffType=@type WHERE id=@sid";
		sqlCmd->Parameters->AddWithValue("@num", staffNumber);
		AddDepartmentParam("@dept");
		sqlCmd->Parameters->AddWithValue("@pos", txtPosition->Text->Trim());
		sqlCmd->Parameters->AddWithValue("@type", cboStaffType->Text);
		sqlCmd->Parameters->AddWithValue("@sid", globalStaffID);
		sqlCmd->ExecuteNonQuery();

		step = "updating login role";
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText = "UPDATE users SET Role=@role WHERE PersonId=@pid";
		sqlCmd->Parameters->AddWithValue("@role", role);
		sqlCmd->Parameters->AddWithValue("@pid", globalPersonID);
		sqlCmd->ExecuteNonQuery();

		sqlConn->Close();
		MessageBox::Show("Staff member updated successfully");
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
		MessageBox::Show("Find a staff member first", "Select Staff",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}
	if (txtEmail->Text->Trim()->ToLower() == "admin@ashesi.edu.gh") {
		MessageBox::Show("The main administrator account cannot be deleted", "Not Allowed",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
		return;
	}
	if (MessageBox::Show("Delete this staff member and their login account?", "Confirm Delete",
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
		MessageBox::Show("Staff member deleted successfully");
		LoadData();
		ClearForm();
	}
	catch (Exception^ ex) {
		if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
		MessageBox::Show("Could not delete: " + ex->Message, "Data Entry Error",
			MessageBoxButtons::OK, MessageBoxIcon::Warning);
	}
}


private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}


private: System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
	String^ num = txtFind->Text->Trim();
	if (num == "") {
		MessageBox::Show("Enter a staff number to find", "Data Entry Error",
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
			"SELECT s.id AS StaffId, p.id AS PersonId, p.FirstName, p.LastName, p.DOB, "
			"p.Gender, p.Email, p.Phone, p.Address, s.StaffNumber, s.DepartmentId, "
			"s.Position, s.StaffType "
			"FROM staff s JOIN person p ON s.PersonId = p.id WHERE s.StaffNumber = @num";
		sqlCmd->Parameters->AddWithValue("@num", num);
		sqlDR = sqlCmd->ExecuteReader();
		if (sqlDR->Read()) {
			globalStaffID = Convert::ToInt32(sqlDR["StaffId"]);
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
			txtStaffNumber->Text = Convert::ToString(sqlDR["StaffNumber"]);
			txtPosition->Text = Convert::ToString(sqlDR["Position"]);
			cboStaffType->Text = Convert::ToString(sqlDR["StaffType"]);
			if (sqlDR["DepartmentId"] == DBNull::Value) {
				cboDepartment->SelectedIndex = -1;
			}
			else {
				cboDepartment->SelectedValue = Convert::ToInt32(sqlDR["DepartmentId"]);
			}
		}
		else {
			MessageBox::Show("No staff member with that staff number", "Data Entry Error",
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
};
}
