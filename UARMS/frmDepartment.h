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
	/// Summary for frmDepartment
	/// </summary>
	public ref class frmDepartment : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataAdapter^ sqlDA = gcnew MySqlDataAdapter();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		
		int globalDeptID = 0;
	

	public:
		frmDepartment(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
			sqlConn->ConnectionString =
				DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->CommandText = "SELECT * FROM department ORDER BY id DESC";
			sqlDR = sqlCmd->ExecuteReader();
			sqlDT->Load(sqlDR);
			sqlDR->Close();
			dataGridView1->DataSource = sqlDT;
			dataGridView1->Columns[0]->Width = 50;
			dataGridView1->Columns[1]->Width = 500;
			sqlCmd->Cancel();
			sqlConn->Close();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmDepartment()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::TextBox^ txtDepartment;
	protected:

	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnFind;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnCancel;

	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::TextBox^ txtFind;
	private: System::Windows::Forms::Button^ btnUpdate;






	protected:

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
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle1 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle2 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
			this->txtDepartment = (gcnew System::Windows::Forms::TextBox());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->panel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// txtDepartment
			// 
			this->txtDepartment->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtDepartment->Location = System::Drawing::Point(274, 88);
			this->txtDepartment->Name = L"txtDepartment";
			this->txtDepartment->Size = System::Drawing::Size(681, 35);
			this->txtDepartment->TabIndex = 0;
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(58, 81);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(181, 32);
			this->label1->TabIndex = 1;
			this->label1->Text = L"Department:";
			// 
			// btnSave
			// 
			this->btnSave->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnSave->Location = System::Drawing::Point(274, 143);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(141, 48);
			this->btnSave->TabIndex = 2;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmDepartment::btnSave_Click);
			// 
			// btnFind
			// 
			this->btnFind->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnFind->Location = System::Drawing::Point(890, 525);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(143, 47);
			this->btnFind->TabIndex = 3;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmDepartment::btnFind_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDelete->Location = System::Drawing::Point(610, 143);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(149, 49);
			this->btnDelete->TabIndex = 4;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmDepartment::btnDelete_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnCancel->Location = System::Drawing::Point(794, 144);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(161, 48);
			this->btnCancel->TabIndex = 5;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmDepartment::btnCancel_Click);
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->dataGridView1);
			this->panel1->Location = System::Drawing::Point(262, 210);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(748, 309);
			this->panel1->TabIndex = 7;
			// 
			// dataGridView1
			// 
			dataGridViewCellStyle1->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dataGridViewCellStyle1->BackColor = System::Drawing::SystemColors::Control;
			dataGridViewCellStyle1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			dataGridViewCellStyle1->ForeColor = System::Drawing::SystemColors::WindowText;
			dataGridViewCellStyle1->SelectionBackColor = System::Drawing::SystemColors::Highlight;
			dataGridViewCellStyle1->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
			dataGridViewCellStyle1->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
			this->dataGridView1->ColumnHeadersDefaultCellStyle = dataGridViewCellStyle1;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			dataGridViewCellStyle2->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
			dataGridViewCellStyle2->BackColor = System::Drawing::SystemColors::Window;
			dataGridViewCellStyle2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			dataGridViewCellStyle2->ForeColor = System::Drawing::SystemColors::ControlText;
			dataGridViewCellStyle2->SelectionBackColor = System::Drawing::SystemColors::Highlight;
			dataGridViewCellStyle2->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
			dataGridViewCellStyle2->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
			this->dataGridView1->DefaultCellStyle = dataGridViewCellStyle2;
			this->dataGridView1->Location = System::Drawing::Point(2, 7);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersWidth = 50;
			this->dataGridView1->RowTemplate->Height = 28;
			this->dataGridView1->Size = System::Drawing::Size(745, 301);
			this->dataGridView1->TabIndex = 0;
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->Location = System::Drawing::Point(568, 533);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(173, 29);
			this->label2->TabIndex = 8;
			this->label2->Text = L"Department ID:";
			// 
			// txtFind
			// 
			this->txtFind->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtFind->Location = System::Drawing::Point(735, 536);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(149, 35);
			this->txtFind->TabIndex = 9;
			this->txtFind->TextChanged += gcnew System::EventHandler(this, &frmDepartment::txtFind_TextChanged);
			// 
			// btnUpdate
			// 
			this->btnUpdate->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnUpdate->Location = System::Drawing::Point(450, 143);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(132, 47);
			this->btnUpdate->TabIndex = 10;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmDepartment::btnUpdate_Click);
			// 
			// frmDepartment
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::DarkSeaGreen;
			this->ClientSize = System::Drawing::Size(1082, 584);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->txtDepartment);
			this->Name = L"frmDepartment";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Department";
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ department = txtDepartment->Text->Trim();
		if (department == "") {
			MessageBox::Show("Please Enter Department", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			if (sqlConn->State == ConnectionState::Open) {
				sqlConn->Close();
			}
			sqlConn->ConnectionString =
				DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "SELECT * FROM department WHERE department = @dept";
			sqlCmd->Parameters->AddWithValue("@dept", department);
			sqlDR = sqlCmd->ExecuteReader();
			if (sqlDR->Read()) {
				MessageBox::Show("Department already exist", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				sqlDR->Close();
				sqlCmd->Cancel();
			}
			else {
				sqlDR->Close();
				sqlCmd->Cancel();
				sqlCmd->Parameters->Clear();
				sqlCmd->CommandText = "INSERT INTO department(Department) VALUES (@department)";
				sqlCmd->Parameters->AddWithValue("@department", department);
				sqlCmd->ExecuteNonQuery();
				sqlCmd->Cancel();
				MessageBox::Show("Department is saved successfully");

				// Load the data in the department table to the DataGridView control
				sqlCmd->CommandText = "SELECT * FROM department ORDER BY id DESC";
				sqlDT->Clear();
				sqlDR = sqlCmd->ExecuteReader();
				sqlDT->Load(sqlDR);
				sqlDR->Close();
				dataGridView1->DataSource = sqlDT;
				dataGridView1->Columns[0]->Width = 50;
				dataGridView1->Columns[1]->Width = 500;
				sqlCmd->Cancel();
			}
			txtDepartment->Text = "";
			sqlConn->Close();
		}
		catch (Exception^ ex) {
			if (sqlConn->State == ConnectionState::Open) {
				sqlConn->Close();
			}
			MessageBox::Show("Database Connection Error: " + ex->ToString(), "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}
	private: System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
		int departmentID;
		if (!Int32::TryParse(txtFind->Text->Trim(), departmentID) || departmentID <= 0) {
			MessageBox::Show("Please valid Department ID: ", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			if (sqlConn->State == ConnectionState::Open) {
				sqlConn->Close();
			}
			sqlConn->ConnectionString =
				DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "SELECT * FROM department WHERE id = @deptID";
			sqlCmd->Parameters->AddWithValue("@deptID", departmentID);
			sqlDR = sqlCmd->ExecuteReader();
			if (sqlDR->Read()) {
				txtDepartment->Text = sqlDR["Department"]->ToString();
				globalDeptID = Convert::ToInt32(sqlDR["id"]);
				sqlDR->Close();

				// Show only the found record in the grid
				sqlCmd->CommandText = "SELECT * FROM department WHERE id = @deptID";
				sqlDT->Clear();
				sqlDR = sqlCmd->ExecuteReader();
				sqlDT->Load(sqlDR);
				sqlDR->Close();
				dataGridView1->DataSource = nullptr;
				dataGridView1->DataSource = sqlDT;
				dataGridView1->Columns[0]->Width = 50;
				dataGridView1->Columns[1]->Width = 500;
				sqlCmd->Cancel();
				sqlConn->Close();
			}
			else {
				MessageBox::Show("The Department ID does not exist", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				sqlDR->Close();
				sqlCmd->Cancel();
				sqlConn->Close();
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show("Database Connection Error: " + ex->ToString(), "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			if (sqlDR != nullptr && !sqlDR->IsClosed) {
				sqlDR->Close();
			}
			sqlCmd->Cancel();
			if (sqlConn->State == ConnectionState::Open) {
				sqlConn->Close();
			}
			return;
		}
	}
	private: System::Void txtFind_TextChanged(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalDeptID == 0 || txtDepartment->Text->Trim() == "") {
			MessageBox::Show("No Department Selected for update", "Select Department");
			return;
		}
		String^ department = txtDepartment->Text->Trim();
		try {
			if (sqlConn->State == ConnectionState::Open) {
				sqlConn->Close();
			}
			sqlConn->ConnectionString =
				DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "UPDATE department SET Department = @department WHERE id = @deptID";
			sqlCmd->Parameters->AddWithValue("@department", department);
			sqlCmd->Parameters->AddWithValue("@deptID", globalDeptID);
			sqlCmd->ExecuteNonQuery();
			MessageBox::Show("Update is successful");

			// Reload the DataGridView
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "SELECT * FROM department ORDER BY id DESC";
			sqlDT->Clear();
			sqlDR = sqlCmd->ExecuteReader();
			sqlDT->Load(sqlDR);
			sqlDR->Close();
			dataGridView1->DataSource = sqlDT;
			dataGridView1->Columns[0]->Width = 50;
			dataGridView1->Columns[1]->Width = 500;
			sqlCmd->Cancel();
			txtDepartment->Text = "";
			globalDeptID = 0;
			sqlConn->Close();
		}
		catch (Exception^ ex) {
			if (sqlConn->State == ConnectionState::Open) {
				sqlConn->Close();
			}
			MessageBox::Show("Database Connection Error: " + ex->ToString(), "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

		   void LoadData() {
			   if (sqlConn->State == ConnectionState::Open) {
				   sqlConn->Close();
			   }
			   sqlConn->ConnectionString =
				   DatabaseConfig::GetConnectionString();
			   sqlConn->Open();

			   DataTable^ dt = gcnew DataTable();
			   MySqlDataAdapter^ da = gcnew MySqlDataAdapter("SELECT * FROM department ORDER BY id DESC", sqlConn);
			   da->Fill(dt);

			   dataGridView1->DataSource = dt;
			   dataGridView1->Columns[0]->Width = 50;
			   dataGridView1->Columns[1]->Width = 500;
			   sqlConn->Close();
		   }

	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {

		if (globalDeptID == 0 || txtDepartment->Text->Trim() == "") {
			MessageBox::Show("No Department Selected for delete", "Select or Find Department");
			return;
		}
		try {
			if (sqlConn->State == ConnectionState::Open) {
				sqlConn->Close();
			}
			sqlConn->ConnectionString =
				DatabaseConfig::GetConnectionString();
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "DELETE FROM department WHERE id = @deptID";
			sqlCmd->Parameters->AddWithValue("@deptID", globalDeptID);
			sqlCmd->ExecuteNonQuery();
			sqlConn->Close();
			MessageBox::Show("The department is deleted successfully");

			LoadData();   // refresh the DataGridView
			txtDepartment->Text = "";
			globalDeptID = 0;
		}
		catch (Exception^ ex) {
			if (sqlConn->State == ConnectionState::Open) {
				sqlConn->Close();
			}
			MessageBox::Show("Database Connection Error: " + ex->ToString(), "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}
	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
