#include "newfrmLogin.h"
#include "frmMain.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThread]
int main(array<System::String^>^ args)
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);

	UARMS::LoginForm frmlogin;
	frmlogin.ShowDialog();

	if (frmlogin.currentUser != nullptr) {
		UARMS::frmMain frmmain(frmlogin.currentUser);
		Application::Run(% frmmain);
	}
	else {
		MessageBox::Show("Login failed. Exiting application.");
	}
	return 0;
}