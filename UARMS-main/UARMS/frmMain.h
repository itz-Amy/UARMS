
#pragma once

#include "Person.h"
#include "frmDepartment.h"
#include "frmProgrammes.h"
#include "frmCourses.h"
#include "frmStudent.h"
#include "frmStaff.h"
#include "frmCourseRegistration.h"
#include "frmViewRegisteredCourses.h"

namespace UARMS {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class frmMain : public System::Windows::Forms::Form
    {
    public:
        Person^ currentUser = nullptr;

        frmMain(Person^ user)
        {
            InitializeComponent();
            currentUser = user;
            ApplyRole();
        }

    protected:
        ~frmMain()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        System::Windows::Forms::MenuStrip^ menuStrip1;

        System::Windows::Forms::ToolStripMenuItem^ studentMenu;
        System::Windows::Forms::ToolStripMenuItem^ registerCourseMenu;
        System::Windows::Forms::ToolStripMenuItem^ viewGradesMenu;

        System::Windows::Forms::ToolStripMenuItem^ facultyMenu;
        System::Windows::Forms::ToolStripMenuItem^ enterGradesMenu;
        System::Windows::Forms::ToolStripMenuItem^ generateReportMenu;

        System::Windows::Forms::ToolStripMenuItem^ administrationMenu;
        System::Windows::Forms::ToolStripMenuItem^ registerStudentMenu;
        System::Windows::Forms::ToolStripMenuItem^ registerFacultyMenu;

        System::Windows::Forms::ToolStripMenuItem^ systemSetupMenu;
        System::Windows::Forms::ToolStripMenuItem^ addDepartmentMenu;
        System::Windows::Forms::ToolStripMenuItem^ addProgrammeMenu;
        System::Windows::Forms::ToolStripMenuItem^ addCourseMenu;

        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code

        void InitializeComponent(void)
        {
            this->menuStrip1 = gcnew System::Windows::Forms::MenuStrip();

            this->studentMenu = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->registerCourseMenu = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->viewGradesMenu = gcnew System::Windows::Forms::ToolStripMenuItem();

            this->facultyMenu = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->enterGradesMenu = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->generateReportMenu = gcnew System::Windows::Forms::ToolStripMenuItem();

            this->administrationMenu = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->registerStudentMenu = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->registerFacultyMenu = gcnew System::Windows::Forms::ToolStripMenuItem();

            this->systemSetupMenu = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->addDepartmentMenu = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->addProgrammeMenu = gcnew System::Windows::Forms::ToolStripMenuItem();
            this->addCourseMenu = gcnew System::Windows::Forms::ToolStripMenuItem();

            this->menuStrip1->SuspendLayout();
            this->SuspendLayout();

            // MenuStrip
            this->menuStrip1->GripMargin = System::Windows::Forms::Padding(2, 2, 0, 2);
            this->menuStrip1->ImageScalingSize = System::Drawing::Size(24, 24);

            this->menuStrip1->Items->AddRange(
                gcnew cli::array<System::Windows::Forms::ToolStripItem^>(4)
            {
                this->studentMenu,
                    this->facultyMenu,
                    this->administrationMenu,
                    this->systemSetupMenu
            });

            this->menuStrip1->Location = System::Drawing::Point(0, 0);
            this->menuStrip1->Name = L"menuStrip1";
            this->menuStrip1->Size = System::Drawing::Size(1083, 33);
            this->menuStrip1->TabIndex = 1;
            this->menuStrip1->Text = L"menuStrip1";

            // Student Menu
            this->studentMenu->DropDownItems->AddRange(
                gcnew cli::array<System::Windows::Forms::ToolStripItem^>(2)
            {
                this->registerCourseMenu,
                    this->viewGradesMenu
            });

            this->studentMenu->Name = L"studentMenu";
            this->studentMenu->Size = System::Drawing::Size(89, 29);
            this->studentMenu->Text = L"Student";

            // Register Course
            this->registerCourseMenu->Name = L"registerCourseMenu";
            this->registerCourseMenu->Size = System::Drawing::Size(270, 34);
            this->registerCourseMenu->Text = L"Register Course";
            this->registerCourseMenu->Click +=
                gcnew System::EventHandler(this, &frmMain::registerCourseMenu_Click);

            // View Registered Courses
            this->viewGradesMenu->Name = L"viewGradesMenu";
            this->viewGradesMenu->Size = System::Drawing::Size(270, 34);
            this->viewGradesMenu->Text = L"View Registered Courses";
            this->viewGradesMenu->Click +=
                gcnew System::EventHandler(this, &frmMain::viewRegisteredCoursesMenu_Click);

            // Faculty Menu
            this->facultyMenu->DropDownItems->AddRange(
                gcnew cli::array<System::Windows::Forms::ToolStripItem^>(2)
            {
                this->enterGradesMenu,
                    this->generateReportMenu
            });

            this->facultyMenu->Name = L"facultyMenu";
            this->facultyMenu->Size = System::Drawing::Size(82, 29);
            this->facultyMenu->Text = L"Faculty";

            // Enter Grades
            this->enterGradesMenu->Name = L"enterGradesMenu";
            this->enterGradesMenu->Size = System::Drawing::Size(242, 34);
            this->enterGradesMenu->Text = L"Enter Grades";

            // Generate Report
            this->generateReportMenu->Name = L"generateReportMenu";
            this->generateReportMenu->Size = System::Drawing::Size(242, 34);
            this->generateReportMenu->Text = L"Generate Report";

            // Administration Menu
            this->administrationMenu->DropDownItems->AddRange(
                gcnew cli::array<System::Windows::Forms::ToolStripItem^>(2)
            {
                this->registerStudentMenu,
                    this->registerFacultyMenu
            });

            this->administrationMenu->Name = L"administrationMenu";
            this->administrationMenu->Size = System::Drawing::Size(145, 29);
            this->administrationMenu->Text = L"Administration";

            // Register Student
            this->registerStudentMenu->Name = L"registerStudentMenu";
            this->registerStudentMenu->Size = System::Drawing::Size(243, 34);
            this->registerStudentMenu->Text = L"Register Student";
            this->registerStudentMenu->Click +=
                gcnew System::EventHandler(this, &frmMain::registerStudentMenu_Click);

            // Register Faculty
            this->registerFacultyMenu->Name = L"registerFacultyMenu";
            this->registerFacultyMenu->Size = System::Drawing::Size(243, 34);
            this->registerFacultyMenu->Text = L"Register Faculty";
            this->registerFacultyMenu->Click +=
                gcnew System::EventHandler(this, &frmMain::registerFacultyMenu_Click);

            // System Setup Menu
            this->systemSetupMenu->DropDownItems->AddRange(
                gcnew cli::array<System::Windows::Forms::ToolStripItem^>(3)
            {
                this->addDepartmentMenu,
                    this->addProgrammeMenu,
                    this->addCourseMenu
            });

            this->systemSetupMenu->Name = L"systemSetupMenu";
            this->systemSetupMenu->Size = System::Drawing::Size(136, 29);
            this->systemSetupMenu->Text = L"System Setup";

            // Add Department
            this->addDepartmentMenu->Name = L"addDepartmentMenu";
            this->addDepartmentMenu->Size = System::Drawing::Size(248, 34);
            this->addDepartmentMenu->Text = L"Add Department";
            this->addDepartmentMenu->Click +=
                gcnew System::EventHandler(this, &frmMain::addDepartmentMenu_Click);

            // Add Programme
            this->addProgrammeMenu->Name = L"addProgrammeMenu";
            this->addProgrammeMenu->Size = System::Drawing::Size(248, 34);
            this->addProgrammeMenu->Text = L"Add Programme";
            this->addProgrammeMenu->Click +=
                gcnew System::EventHandler(this, &frmMain::addProgrammeMenu_Click);

            // Add Course
            this->addCourseMenu->Name = L"addCourseMenu";
            this->addCourseMenu->Size = System::Drawing::Size(248, 34);
            this->addCourseMenu->Text = L"Add Course";
            this->addCourseMenu->Click +=
                gcnew System::EventHandler(this, &frmMain::addCourseMenu_Click);

            // frmMain
            this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(1083, 635);
            this->Controls->Add(this->menuStrip1);
            this->IsMdiContainer = true;
            this->MainMenuStrip = this->menuStrip1;
            this->Name = L"frmMain";
            this->Text = L"UARMS";
            this->WindowState = System::Windows::Forms::FormWindowState::Maximized;

            this->FormClosing +=
                gcnew System::Windows::Forms::FormClosingEventHandler(
                    this, &frmMain::frmMain_FormClosing);

            this->menuStrip1->ResumeLayout(false);
            this->menuStrip1->PerformLayout();
            this->ResumeLayout(false);
            this->PerformLayout();
        }

#pragma endregion

        // Display menus according to the logged-in user's role
        void ApplyRole()
        {
            if (currentUser == nullptr)
                return;

            String^ role = currentUser->GetRole();

            bool isAdmin = (role == "Admin");

            administrationMenu->Visible = isAdmin;
            systemSetupMenu->Visible = isAdmin;
            facultyMenu->Visible = (isAdmin || role == "Faculty");
            studentMenu->Visible = (isAdmin || role == "Student");

            this->Text = "UARMS - " +
                currentUser->GetFullName() + " (" + role + ")";
        }

        // Confirm before closing the application
    private:
        System::Void frmMain_FormClosing(
            System::Object^ sender,
            System::Windows::Forms::FormClosingEventArgs^ e)
        {
            if (MessageBox::Show(
                "Do you want to exit?",
                "Confirm Exit",
                MessageBoxButtons::YesNo,
                MessageBoxIcon::Question)
                == System::Windows::Forms::DialogResult::No)
            {
                e->Cancel = true;
            }
        }

        // Open Department form
    private:
        System::Void addDepartmentMenu_Click(
            System::Object^ sender,
            System::EventArgs^ e)
        {
            UARMS::frmDepartment frmDept;
            frmDept.ShowDialog();
        }

        // Open Programme form
    private:
        System::Void addProgrammeMenu_Click(
            System::Object^ sender,
            System::EventArgs^ e)
        {
            UARMS::frmProgrammes frmProg;
            frmProg.ShowDialog();
        }

        // Open Course form
    private:
        System::Void addCourseMenu_Click(
            System::Object^ sender,
            System::EventArgs^ e)
        {
            UARMS::frmCourses frmCourse;
            frmCourse.ShowDialog();
        }

        // Open Course Registration form
    private:
        System::Void registerCourseMenu_Click(
            System::Object^ sender,
            System::EventArgs^ e)
        {
            if (currentUser == nullptr)
            {
                MessageBox::Show("Unable to identify the logged-in user.");
                return;
            }

            frmCourseRegistration registrationForm(currentUser);
            registrationForm.ShowDialog();
        }

        // Open Registered Courses form
    private:
        System::Void viewRegisteredCoursesMenu_Click(
            System::Object^ sender,
            System::EventArgs^ e)
        {
            if (currentUser == nullptr)
            {
                MessageBox::Show("Unable to identify the logged-in user.");
                return;
            }

            frmViewRegisteredCourses viewForm(currentUser);
            viewForm.ShowDialog();
        }

        // Register a student (Admin only)
    private:
        System::Void registerStudentMenu_Click(
            System::Object^ sender,
            System::EventArgs^ e)
        {
            if (currentUser == nullptr || currentUser->GetRole() != "Admin")
            {
                MessageBox::Show(
                    "Access denied. Administrators only.",
                    "Access Denied",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Warning);
                return;
            }

            UARMS::frmStudent frmStud;
            frmStud.ShowDialog();
        }

        // Register a faculty member (Admin only)
    private:
        System::Void registerFacultyMenu_Click(
            System::Object^ sender,
            System::EventArgs^ e)
        {
            if (currentUser == nullptr || currentUser->GetRole() != "Admin")
            {
                MessageBox::Show(
                    "Access denied. Administrators only.",
                    "Access Denied",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Warning);
                return;
            }

            UARMS::frmStaff frmStf;
            frmStf.ShowDialog();
        }
    };
}
