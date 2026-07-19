#include "MyForm.h"
#include "LoginForm.h"
#include "Windows.h"

using namespace Graphsproject;

[STAThreadAttribute]
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // Запускаем форму входа
    LoginForm^ loginForm = gcnew LoginForm();
    if (loginForm->ShowDialog() == System::Windows::Forms::DialogResult::OK)
    {
        // Если вход успешен — создаём главное окно
        MyForm^ mainForm = gcnew MyForm();

        // Показываем в заголовке, кто вошёл и его роль
        mainForm->Text = mainForm->Text
            + L" | Пользователь: " + loginForm->LoggedUser
            + L" (" + loginForm->LoggedRole + L")";

        mainForm->SetUserRole(loginForm->LoggedRole);
        Application::Run(mainForm);
    }
    return 0;
}