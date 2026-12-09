#include "Form_Menu.h"
#include "Form_Game2.h"
#include "Form_Game3.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<String^>^ args)
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	Application::Run(gcnew Multiverse::Form_Game3());
}
