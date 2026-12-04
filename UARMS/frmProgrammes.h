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
	/// Summary for frmProgrammes
	/// </summary>
	public ref class frmProgrammes : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataAdapter^ sqlDA = gcnew MySqlDataAdapter();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		
		int globalProgID = 0;
	public:
		frmProgrammes(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
			LoadDepartments();
			cboProgrammeType->Items->Clear();
			cboProgrammeType->Items->AddRange(gcnew array<Object^>{ "BSc", "BA", "MSc", "MA", "PhD" });
			LoadData();

		}
		void LoadDepartments() {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			DataTable^ dt = gcnew DataTable();
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter("SELECT id, Department FROM department ORDER BY Department", sqlConn);
			da->Fill(dt);
			cboDepartment->DataSource = dt;
			cboDepartment->DisplayMember = "Department";
			cboDepartment->ValueMember = "id";
			cboDepartment->SelectedIndex = -1;
		}

		void LoadData() {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			DataTable^ dt = gcnew DataTable();
			MySqlDataAdapter^ da = gcnew MySqlDataAdapter(
				"SELECT p.id, d.Department, p.Programme, p.Programmetype "
				"FROM programmes p JOIN department d ON p.Department = d.id ORDER BY p.id DESC", sqlConn);
			da->Fill(dt);
			dataGridView1->DataSource = dt;
		}

		void ClearForm() {
			cboDepartment->SelectedIndex = -1;
			cboProgrammeType->SelectedIndex = -1;
			txtProgramme->Text = "";
			globalProgID = 0;
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmProgrammes()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	protected:
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::ComboBox^ cboDepartment;

	private: System::Windows::Forms::ComboBox^ cboProgrammeType;
	private: System::Windows::Forms::TextBox^ txtProgramme;




	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::TextBox^ txtFind;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Button^ btnFind;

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
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->cboDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->cboProgrammeType = (gcnew System::Windows::Forms::ComboBox());
			this->txtProgramme = (gcnew System::Windows::Forms::TextBox());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(303, 26);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(410, 40);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Academic Programmes";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->Location = System::Drawing::Point(37, 91);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(144, 29);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Department:";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label3->Location = System::Drawing::Point(37, 149);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(158, 29);
			this->label3->TabIndex = 2;
			this->label3->Text = L"Programmes:";
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label4->Location = System::Drawing::Point(37, 212);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(219, 29);
			this->label4->TabIndex = 3;
			this->label4->Text = L"Programmes Type:";
			this->label4->Click += gcnew System::EventHandler(this, &frmProgrammes::label4_Click);
			// 
			// cboDepartment
			// 
			this->cboDepartment->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboDepartment->FormattingEnabled = true;
			this->cboDepartment->Location = System::Drawing::Point(232, 85);
			this->cboDepartment->Name = L"cboDepartment";
			this->cboDepartment->Size = System::Drawing::Size(434, 37);
			this->cboDepartment->TabIndex = 4;
			// 
			// cboProgrammeType
			// 
			this->cboProgrammeType->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboProgrammeType->FormattingEnabled = true;
			this->cboProgrammeType->Location = System::Drawing::Point(273, 216);
			this->cboProgrammeType->Name = L"cboProgrammeType";
			this->cboProgrammeType->Size = System::Drawing::Size(231, 37);
			this->cboProgrammeType->TabIndex = 5;
			// 
			// txtProgramme
			// 
			this->txtProgramme->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtProgramme->Location = System::Drawing::Point(251, 154);
			this->txtProgramme->Name = L"txtProgramme";
			this->txtProgramme->Size = System::Drawing::Size(414, 35);
			this->txtProgramme->TabIndex = 6;
			// 
			// btnUpdate
			// 
			this->btnUpdate->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnUpdate->Location = System::Drawing::Point(384, 286);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(113, 35);
			this->btnUpdate->TabIndex = 14;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmProgrammes::btnUpdate_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnCancel->Location = System::Drawing::Point(728, 287);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(142, 36);
			this->btnCancel->TabIndex = 13;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmProgrammes::btnCancel_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDelete->Location = System::Drawing::Point(544, 286);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(130, 37);
			this->btnDelete->TabIndex = 12;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmProgrammes::btnDelete_Click);
			// 
			// btnSave
			// 
			this->btnSave->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnSave->Location = System::Drawing::Point(208, 286);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(122, 36);
			this->btnSave->TabIndex = 11;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmProgrammes::btnSave_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(209, 341);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersWidth = 62;
			this->dataGridView1->Size = System::Drawing::Size(756, 206);
			this->dataGridView1->TabIndex = 15;
			// 
			// txtFind
			// 
			this->txtFind->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtFind->Location = System::Drawing::Point(569, 573);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(284, 35);
			this->txtFind->TabIndex = 18;
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label5->Location = System::Drawing::Point(351, 579);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(212, 29);
			this->label5->TabIndex = 17;
			this->label5->Text = L"Find Programmes:";
			// 
			// btnFind
			// 
			this->btnFind->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnFind->Location = System::Drawing::Point(859, 573);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(132, 35);
			this->btnFind->TabIndex = 16;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmProgrammes::btnFind_Click);
			// 
			// frmProgrammes
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1022, 679);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->txtProgramme);
			this->Controls->Add(this->cboProgrammeType);
			this->Controls->Add(this->cboDepartment);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Name = L"frmProgrammes";
			this->Text = L"Programmes";
			this->Load += gcnew System::EventHandler(this, &frmProgrammes::frmProgrammes_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void label4_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalProgID == 0) {
			MessageBox::Show("Find a programme first", "Select Programme");
			return;
		}
		if (cboDepartment->SelectedIndex < 0 || cboProgrammeType->SelectedIndex < 0 || txtProgramme->Text->Trim() == "") {
			MessageBox::Show("Please complete all fields", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "UPDATE programmes SET Department=@dept, Programme=@prog, Programmetype=@type WHERE id=@id";
			sqlCmd->Parameters->AddWithValue("@dept", Convert::ToInt32(cboDepartment->SelectedValue));
			sqlCmd->Parameters->AddWithValue("@prog", txtProgramme->Text->Trim());
			sqlCmd->Parameters->AddWithValue("@type", cboProgrammeType->Text);
			sqlCmd->Parameters->AddWithValue("@id", globalProgID);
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
	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cboDepartment->SelectedIndex < 0 || cboProgrammeType->SelectedIndex < 0 || txtProgramme->Text->Trim() == "") {
			MessageBox::Show("Please select a department, enter a programme and select a programme type",
				"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "SELECT * FROM programmes WHERE Department = @dept AND Programme = @prog";
			sqlCmd->Parameters->AddWithValue("@dept", Convert::ToInt32(cboDepartment->SelectedValue));
			sqlCmd->Parameters->AddWithValue("@prog", txtProgramme->Text->Trim());
			sqlDR = sqlCmd->ExecuteReader();
			if (sqlDR->Read()) {
				sqlDR->Close();
				sqlConn->Close();
				MessageBox::Show("Programme already exists in this department", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			sqlDR->Close();

			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "INSERT INTO programmes(Department, Programme, Programmetype) VALUES (@dept, @prog, @type)";
			sqlCmd->Parameters->AddWithValue("@dept", Convert::ToInt32(cboDepartment->SelectedValue));
			sqlCmd->Parameters->AddWithValue("@prog", txtProgramme->Text->Trim());
			sqlCmd->Parameters->AddWithValue("@type", cboProgrammeType->Text);
			sqlCmd->ExecuteNonQuery();
			sqlConn->Close();
			MessageBox::Show("Programme is saved successfully");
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
		int progID;
		if (!Int32::TryParse(txtFind->Text->Trim(), progID) || progID <= 0) {
			MessageBox::Show("Please enter a valid Programme ID", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "SELECT * FROM programmes WHERE id = @id";
			sqlCmd->Parameters->AddWithValue("@id", progID);
			sqlDR = sqlCmd->ExecuteReader();
			if (sqlDR->Read()) {
				globalProgID = Convert::ToInt32(sqlDR["id"]);
				cboDepartment->SelectedValue = Convert::ToInt32(sqlDR["Department"]);
				txtProgramme->Text = sqlDR["Programme"]->ToString();
				cboProgrammeType->Text = sqlDR["Programmetype"]->ToString();
			}
			else {
				MessageBox::Show("The Programme ID does not exist", "Data Entry Error",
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
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalProgID == 0) {
			MessageBox::Show("Find a programme first", "Select Programme");
			return;
		}
		try {
			if (sqlConn->State == ConnectionState::Open) { sqlConn->Close(); }
			sqlConn->ConnectionString = DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "DELETE FROM programmes WHERE id = @id";
			sqlCmd->Parameters->AddWithValue("@id", globalProgID);
			sqlCmd->ExecuteNonQuery();
			sqlConn->Close();
			MessageBox::Show("The programme is deleted successfully");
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
	private: System::Void frmProgrammes_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	};
}
