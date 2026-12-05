
#pragma once

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace MySql::Data::MySqlClient;
using namespace System::Globalization;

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
                "datasource=localhost;port=3306;username=root;password=mysql;database=uarms;SslMode=none;";

            connection = gcnew MySqlConnection(connectionString);

            InitializeComponent();
            LoadStudentID();
            LoadFees();
            LoadPayments();
        }

    protected:
        ~StudentFees()
        {
            if (components)
                delete components;

            if (connection != nullptr)
                delete connection;
        }

    private:
        Container^ components;

        void InitializeComponent()
        {
            this->Text = "Student Fees";
            this->Size = Drawing::Size(1050, 700);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::White;

            lblTitle = gcnew Label();
            lblTitle->Text = "MY FEES";
            lblTitle->Font = gcnew Drawing::Font("Segoe UI", 18, FontStyle::Bold);
            lblTitle->Location = Point(25, 20);
            lblTitle->AutoSize = true;

            lblTotalDue = gcnew Label();
            lblTotalDue->Text = "Total Fees Due: GHS 0.00";
            lblTotalDue->Location = Point(30, 75);
            lblTotalDue->AutoSize = true;

            lblTotalPaid = gcnew Label();
            lblTotalPaid->Text = "Total Paid: GHS 0.00";
            lblTotalPaid->Location = Point(330, 75);
            lblTotalPaid->AutoSize = true;

            lblBalance = gcnew Label();
            lblBalance->Text = "Outstanding Balance: GHS 0.00";
            lblBalance->Location = Point(630, 75);
            lblBalance->AutoSize = true;

            dgvFees = gcnew DataGridView();
            dgvFees->Location = Point(25, 115);
            dgvFees->Size = Drawing::Size(980, 250);
            dgvFees->ReadOnly = true;
            dgvFees->AllowUserToAddRows = false;
            dgvFees->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgvFees->SelectionMode = DataGridViewSelectionMode::FullRowSelect;

            dgvPayments = gcnew DataGridView();
            dgvPayments->Location = Point(25, 420);
            dgvPayments->Size = Drawing::Size(980, 170);
            dgvPayments->ReadOnly = true;
            dgvPayments->AllowUserToAddRows = false;
            dgvPayments->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgvPayments->SelectionMode = DataGridViewSelectionMode::FullRowSelect;

            Label^ lblPayments = gcnew Label();
            lblPayments->Text = "PAYMENT HISTORY";
            lblPayments->Font = gcnew Drawing::Font("Segoe UI", 11, FontStyle::Bold);
            lblPayments->Location = Point(25, 385);
            lblPayments->AutoSize = true;

            btnRefresh = gcnew Button();
            btnRefresh->Text = "Refresh";
            btnRefresh->Location = Point(780, 610);
            btnRefresh->Size = Drawing::Size(100, 35);
            btnRefresh->Click += gcnew EventHandler(this, &StudentFees::btnRefresh_Click);

            btnClose = gcnew Button();
            btnClose->Text = "Close";
            btnClose->Location = Point(890, 610);
            btnClose->Size = Drawing::Size(100, 35);
            btnClose->Click += gcnew EventHandler(this, &StudentFees::btnClose_Click);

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
                    "SELECT id FROM student WHERE PersonId = @personID";

                MySqlCommand^ command =
                    gcnew MySqlCommand(query, connection);

                command->Parameters->AddWithValue(
                    "@personID", loggedInPersonID);

                Object^ result = command->ExecuteScalar();

                if (result != nullptr && result != DBNull::Value)
                    studentID = Convert::ToInt32(result);
                else
                    MessageBox::Show(
                        "No student record was found for this account.",
                        "Student Not Found",
                        MessageBoxButtons::OK,
                        MessageBoxIcon::Warning);
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(
                    "Error loading student information: " + ex->Message);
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
                    "SELECT sf.id AS FeeID, "
                    "sf.FeeName AS Fee, "
                    "a.AcademicYear AS AcademicYear, "
                    "a.SemesterName AS Semester, "
                    "sf.AmountDue AS AmountDue, "
                    "COALESCE(SUM(fp.AmountPaid), 0) AS AmountPaid, "
                    "(sf.AmountDue - COALESCE(SUM(fp.AmountPaid), 0)) AS Balance, "
                    "sf.DueDate AS DueDate "
                    "FROM student_fees sf "
                    "INNER JOIN academic_semesters a "
                    "ON sf.AcademicSemesterId = a.id "
                    "LEFT JOIN fee_payments fp ON sf.id = fp.FeeId "
                    "WHERE sf.StudentId = @studentID "
                    "GROUP BY sf.id, sf.FeeName, a.AcademicYear, "
                    "a.SemesterName, sf.AmountDue, sf.DueDate "
                    "ORDER BY sf.id DESC";

                MySqlCommand^ command =
                    gcnew MySqlCommand(query, connection);

                command->Parameters->AddWithValue(
                    "@studentID", studentID);

                MySqlDataAdapter^ adapter =
                    gcnew MySqlDataAdapter(command);

                DataTable^ table = gcnew DataTable();
                adapter->Fill(table);

                dgvFees->DataSource = table;

                Decimal totalDue = 0;
                Decimal totalPaid = 0;
                Decimal balance = 0;

                for each (DataRow ^ row in table->Rows)
                {
                    totalDue += Convert::ToDecimal(row["AmountDue"]);
                    totalPaid += Convert::ToDecimal(row["AmountPaid"]);
                    balance += Convert::ToDecimal(row["Balance"]);
                }

                lblTotalDue->Text =
                    "Total Fees Due: GHS " + totalDue.ToString("N2");

                lblTotalPaid->Text =
                    "Total Paid: GHS " + totalPaid.ToString("N2");

                lblBalance->Text =
                    "Outstanding Balance: GHS " + balance.ToString("N2");
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(
                    "Error loading fees: " + ex->Message);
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
                    "SELECT sf.FeeName AS Fee, "
                    "fp.AmountPaid AS AmountPaid, "
                    "fp.PaymentDate AS PaymentDate, "
                    "fp.PaymentMethod AS PaymentMethod, "
                    "fp.ReferenceNumber AS ReferenceNumber "
                    "FROM fee_payments fp "
                    "INNER JOIN student_fees sf ON fp.FeeId = sf.id "
                    "WHERE sf.StudentId = @studentID "
                    "ORDER BY fp.PaymentDate DESC";

                MySqlCommand^ command =
                    gcnew MySqlCommand(query, connection);

                command->Parameters->AddWithValue(
                    "@studentID", studentID);

                MySqlDataAdapter^ adapter =
                    gcnew MySqlDataAdapter(command);

                DataTable^ table = gcnew DataTable();
                adapter->Fill(table);

                dgvPayments->DataSource = table;
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(
                    "Error loading payment history: " + ex->Message);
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
