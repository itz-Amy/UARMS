
#pragma once

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace MySql::Data::MySqlClient;

namespace UARMS {

    public ref class StudentFees : public Form
    {
    private:
        int loggedInPersonID;
        int studentID;

        MySqlConnection^ connection;
        String^ connectionString;

        Label^ lblTitle;
        Label^ lblTotalDue;
        Label^ lblTotalPaid;
        Label^ lblBalance;
        Label^ lblPayments;

        DataGridView^ dgvFees;
        DataGridView^ dgvPayments;

        Button^ btnRefresh;
        Button^ btnClose;

    public:
        StudentFees(int loggedInPersonID)
        {
            this->loggedInPersonID = loggedInPersonID;
            this->studentID = 0;

            connectionString =
                L"datasource=localhost;port=3306;username=root;password=mysql;database=uarms;SslMode=none;";

            connection = gcnew MySqlConnection(connectionString);

            InitializeComponent();

            LoadStudentID();
            LoadFees();
            LoadPayments();
        }

    protected:
        ~StudentFees()
        {
            if (components != nullptr)
                delete components;

            if (connection != nullptr)
                delete connection;
        }

    private:
        System::ComponentModel::Container^ components;

        void InitializeComponent()
        {
            this->Text = L"Student Fees";
            this->Size = Drawing::Size(1050, 700);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::White;

            lblTitle = gcnew Label();
            lblTitle->Text = L"MY FEES";
            lblTitle->Font =
                gcnew Drawing::Font(L"Segoe UI", 18, FontStyle::Bold);
            lblTitle->Location = Point(25, 20);
            lblTitle->AutoSize = true;

            lblTotalDue = gcnew Label();
            lblTotalDue->Text = L"Total Fees Due: GHS 0.00";
            lblTotalDue->Location = Point(30, 75);
            lblTotalDue->AutoSize = true;

            lblTotalPaid = gcnew Label();
            lblTotalPaid->Text = L"Total Paid: GHS 0.00";
            lblTotalPaid->Location = Point(330, 75);
            lblTotalPaid->AutoSize = true;

            lblBalance = gcnew Label();
            lblBalance->Text = L"Outstanding Balance: GHS 0.00";
            lblBalance->Location = Point(630, 75);
            lblBalance->AutoSize = true;

            dgvFees = gcnew DataGridView();
            dgvFees->Location = Point(25, 115);
            dgvFees->Size = Drawing::Size(980, 250);
            dgvFees->ReadOnly = true;
            dgvFees->AllowUserToAddRows = false;
            dgvFees->AutoSizeColumnsMode =
                DataGridViewAutoSizeColumnsMode::Fill;
            dgvFees->SelectionMode =
                DataGridViewSelectionMode::FullRowSelect;

            lblPayments = gcnew Label();
            lblPayments->Text = L"PAYMENT HISTORY";
            lblPayments->Font =
                gcnew Drawing::Font(L"Segoe UI", 11, FontStyle::Bold);
            lblPayments->Location = Point(25, 385);
            lblPayments->AutoSize = true;

            dgvPayments = gcnew DataGridView();
            dgvPayments->Location = Point(25, 420);
            dgvPayments->Size = Drawing::Size(980, 170);
            dgvPayments->ReadOnly = true;
            dgvPayments->AllowUserToAddRows = false;
            dgvPayments->AutoSizeColumnsMode =
                DataGridViewAutoSizeColumnsMode::Fill;
            dgvPayments->SelectionMode =
                DataGridViewSelectionMode::FullRowSelect;

            btnRefresh = gcnew Button();
            btnRefresh->Text = L"Refresh";
            btnRefresh->Location = Point(780, 610);
            btnRefresh->Size = Drawing::Size(100, 35);
            btnRefresh->Click +=
                gcnew EventHandler(this, &StudentFees::btnRefresh_Click);

            btnClose = gcnew Button();
            btnClose->Text = L"Close";
            btnClose->Location = Point(890, 610);
            btnClose->Size = Drawing::Size(100, 35);
            btnClose->Click +=
                gcnew EventHandler(this, &StudentFees::btnClose_Click);

            this->Controls->Add(lblTitle);
            this->Controls->Add(lblTotalDue);
            this->Controls->Add(lblTotalPaid);
            this->Controls->Add(lblBalance);
            this->Controls->Add(dgvFees);
            this->Controls->Add(lblPayments);
            this->Controls->Add(dgvPayments);
            this->Controls->Add(btnRefresh);
            this->Controls->Add(btnClose);
        }

        void LoadStudentID()
        {
            try
            {
                connection->Open();

                String^ query =
                    L"SELECT id FROM student WHERE PersonId = @personID";

                MySqlCommand^ command =
                    gcnew MySqlCommand(query, connection);

                command->Parameters->AddWithValue(
                    L"@personID", loggedInPersonID);

                Object^ result = command->ExecuteScalar();

                if (result != nullptr && result != DBNull::Value)
                {
                    studentID = Convert::ToInt32(result);
                }
                else
                {
                    MessageBox::Show(
                        L"No student record was found for this account.",
                        L"Student Not Found",
                        MessageBoxButtons::OK,
                        MessageBoxIcon::Warning);
                }
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(
                    String::Concat(
                        L"Error loading student information: ",
                        ex->Message));
            }
            finally
            {
                if (connection->State == ConnectionState::Open)
                    connection->Close();
            }
        }

        void LoadFees()
        {
            if (studentID <= 0)
                return;

            try
            {
                connection->Open();

                String^ query =
                    L"SELECT sf.id AS FeeID, "
                    L"sf.FeeName AS Fee, "
                    L"a.AcademicYear AS AcademicYear, "
                    L"a.SemesterName AS Semester, "
                    L"sf.AmountDue AS AmountDue, "
                    L"COALESCE(SUM(fp.AmountPaid), 0) AS AmountPaid, "
                    L"(sf.AmountDue - COALESCE(SUM(fp.AmountPaid), 0)) AS Balance, "
                    L"sf.DueDate AS DueDate "
                    L"FROM student_fees sf "
                    L"INNER JOIN academic_semesters a "
                    L"ON sf.AcademicSemesterId = a.id "
                    L"LEFT JOIN fee_payments fp ON sf.id = fp.FeeId "
                    L"WHERE sf.StudentId = @studentID "
                    L"GROUP BY sf.id, sf.FeeName, a.AcademicYear, "
                    L"a.SemesterName, sf.AmountDue, sf.DueDate "
                    L"ORDER BY sf.id DESC";

                MySqlCommand^ command =
                    gcnew MySqlCommand(query, connection);

                command->Parameters->AddWithValue(
                    L"@studentID", studentID);

                MySqlDataAdapter^ adapter =
                    gcnew MySqlDataAdapter(command);

                DataTable^ table = gcnew DataTable();
                adapter->Fill(table);

                dgvFees->DataSource = table;

                Decimal totalDue = Decimal::Zero;
                Decimal totalPaid = Decimal::Zero;
                Decimal balance = Decimal::Zero;

                for each (DataRow ^ row in table->Rows)
                {
                    totalDue = Decimal::Add(
                        totalDue,
                        Convert::ToDecimal(row[L"AmountDue"]));

                    totalPaid = Decimal::Add(
                        totalPaid,
                        Convert::ToDecimal(row[L"AmountPaid"]));

                    balance = Decimal::Add(
                        balance,
                        Convert::ToDecimal(row[L"Balance"]));
                }

                lblTotalDue->Text = String::Concat(
                    L"Total Fees Due: GHS ",
                    totalDue.ToString(L"N2"));

                lblTotalPaid->Text = String::Concat(
                    L"Total Paid: GHS ",
                    totalPaid.ToString(L"N2"));

                lblBalance->Text = String::Concat(
                    L"Outstanding Balance: GHS ",
                    balance.ToString(L"N2"));
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(
                    String::Concat(L"Error loading fees: ", ex->Message));
            }
            finally
            {
                if (connection->State == ConnectionState::Open)
                    connection->Close();
            }
        }

        void LoadPayments()
        {
            if (studentID <= 0)
                return;

            try
            {
                connection->Open();

                String^ query =
                    L"SELECT sf.FeeName AS Fee, "
                    L"fp.AmountPaid AS AmountPaid, "
                    L"fp.PaymentDate AS PaymentDate, "
                    L"fp.PaymentMethod AS PaymentMethod, "
                    L"fp.ReferenceNumber AS ReferenceNumber "
                    L"FROM fee_payments fp "
                    L"INNER JOIN student_fees sf ON fp.FeeId = sf.id "
                    L"WHERE sf.StudentId = @studentID "
                    L"ORDER BY fp.PaymentDate DESC";

                MySqlCommand^ command =
                    gcnew MySqlCommand(query, connection);

                command->Parameters->AddWithValue(
                    L"@studentID", studentID);

                MySqlDataAdapter^ adapter =
                    gcnew MySqlDataAdapter(command);

                DataTable^ table = gcnew DataTable();
                adapter->Fill(table);

                dgvPayments->DataSource = table;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(
                    String::Concat(
                        L"Error loading payment history: ",
                        ex->Message));
            }
            finally
            {
                if (connection->State == ConnectionState::Open)
                    connection->Close();
            }
        }

        void btnRefresh_Click(Object^ sender, EventArgs^ e)
        {
            LoadFees();
            LoadPayments();
        }

        void btnClose_Click(Object^ sender, EventArgs^ e)
        {
            this->Close();
        }
    };
}
