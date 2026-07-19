#pragma once

namespace Graphsproject {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::IO;
    using namespace System::Collections::Generic;

    public ref class LoginForm : public System::Windows::Forms::Form
    {
    public:
        property String^ LoggedUser;
        property String^ LoggedRole;

        LoginForm(void)
        {
            InitializeComponent();
            EnsureAdminExists();
            InitLanguageDictionaries();
            SaveOriginalTexts(this);

            // ВАЖНО: Устанавливаем индексы для списков
            // 0 - Русский
            cmbLanguage->SelectedIndex = 0;

            // 0 - Обычная тема
            cmbTheme->SelectedIndex = 0;

            SwitchLanguage(L"ru");   // язык по умолчанию
        }

    protected:
        ~LoginForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private: System::Windows::Forms::Label^ label1;
    private: System::Windows::Forms::Label^ label2;
    private: System::Windows::Forms::TextBox^ txtLogin;
    private: System::Windows::Forms::TextBox^ txtPassword;
    private: System::Windows::Forms::Button^ btnLogin;
    private: System::Windows::Forms::Button^ btnCreateAccount;
    private: System::Windows::Forms::Label^ label3;
    private: System::Windows::Forms::TextBox^ txtConfirmPassword;
    private: System::Windows::Forms::Button^ btnBackToLogin;
    private: System::Windows::Forms::Button^ btnRegisterConfirm;
    private: System::Windows::Forms::ComboBox^ cmbLanguage;   // выпадающий список для выбора языка
    private: System::Windows::Forms::ComboBox^ cmbTheme;      // выпадающий список для выбора темы

    private:
        System::ComponentModel::Container^ components;

        // Поля для локализации
        Dictionary<String^, String^>^ dictRU = gcnew Dictionary<String^, String^>();
        Dictionary<String^, String^>^ dictEN = gcnew Dictionary<String^, String^>();
        Dictionary<String^, String^>^ dictBE = gcnew Dictionary<String^, String^>();
        String^ currentLanguage = L"ru";
        Dictionary<Control^, String^>^ originalTexts = gcnew Dictionary<Control^, String^>();

        // Методы локализации
        void InitLanguageDictionaries()
        {
            // Надписи на форме входа
            dictRU[L"Логин"] = L"Логин"; dictEN[L"Логин"] = L"Login"; dictBE[L"Логин"] = L"Лагін";
            dictRU[L"Пароль"] = L"Пароль"; dictEN[L"Пароль"] = L"Password"; dictBE[L"Пароль"] = L"Пароль";
            dictRU[L"Подтверждение пароля"] = L"Подтверждение пароля"; dictEN[L"Подтверждение пароля"] = L"Confirm password"; dictBE[L"Подтверждение пароля"] = L"Пацверджанне пароля";
            dictRU[L"Войти"] = L"Войти"; dictEN[L"Войти"] = L"Log in"; dictBE[L"Войти"] = L"Увайсці";
            dictRU[L"Создать аккаунт"] = L"Создать аккаунт"; dictEN[L"Создать аккаунт"] = L"Create account"; dictBE[L"Создать аккаунт"] = L"Стварыць акаўнт";
            dictRU[L"Назад"] = L"Назад"; dictEN[L"Назад"] = L"Back"; dictBE[L"Назад"] = L"Назад";
            dictRU[L"Зарегистрироваться"] = L"Зарегистрироваться"; dictEN[L"Зарегистрироваться"] = L"Register"; dictBE[L"Зарегистрироваться"] = L"Зарэгістравацца";
            dictRU[L"Регистрация нового пользователя"] = L"Регистрация нового пользователя"; dictEN[L"Регистрация нового пользователя"] = L"New user registration"; dictBE[L"Регистрация нового пользователя"] = L"Рэгістрацыя новага карыстальніка";
            dictRU[L"Вход в систему"] = L"Вход в систему"; dictEN[L"Вход в систему"] = L"Login"; dictBE[L"Вход в систему"] = L"Уваход у сістэму";

            // Локализация элементов выбора темы
            dictRU[L"Обычная тема"] = L"Обычная тема"; dictEN[L"Обычная тема"] = L"Default theme"; dictBE[L"Обычная тема"] = L"Звычайная тэма";
            dictRU[L"Ярко-синяя тема"] = L"Ярко-синяя тема"; dictEN[L"Ярко-синяя тема"] = L"Bright blue theme"; dictBE[L"Ярко-синяя тема"] = L"Ярка-сіняя тэма";
            dictRU[L"Ярко-розовая тема"] = L"Ярко-розовая тема"; dictEN[L"Ярко-розовая тема"] = L"Bright pink theme"; dictBE[L"Ярко-розовая тема"] = L"Ярка-ружовая тэма";

            // Сообщения
            dictRU[L"Заполните все поля."] = L"Заполните все поля."; dictEN[L"Заполните все поля."] = L"Fill in all fields."; dictBE[L"Заполните все поля."] = L"Запоўніце ўсе палі.";
            dictRU[L"Неверный логин или пароль."] = L"Неверный логин или пароль."; dictEN[L"Неверный логин или пароль."] = L"Wrong login or password."; dictBE[L"Неверный логин или пароль."] = L"Няправільны лагін або пароль.";
            dictRU[L"Пароли не совпадают."] = L"Пароли не совпадают."; dictEN[L"Пароли не совпадают."] = L"Passwords do not match."; dictBE[L"Пароли не совпадают."] = L"Паролі не супадаюць.";
            dictRU[L"Пробелы запрещены."] = L"Пробелы запрещены."; dictEN[L"Пробелы запрещены."] = L"Spaces are not allowed."; dictBE[L"Пробелы запрещены."] = L"Прабелы забаронены.";
            dictRU[L"Пользователь уже существует."] = L"Пользователь уже существует."; dictEN[L"Пользователь уже существует."] = L"User already exists."; dictBE[L"Пользователь уже существует."] = L"Карыстальнік ужо існуе.";
            dictRU[L"Аккаунт создан!"] = L"Аккаунт создан!"; dictEN[L"Аккаунт создан!"] = L"Account created!"; dictBE[L"Аккаунт создан!"] = L"Акаўнт створаны!";
            dictRU[L"Ошибка"] = L"Ошибка"; dictEN[L"Ошибка"] = L"Error"; dictBE[L"Ошибка"] = L"Памылка";
            dictRU[L"Успех"] = L"Успех"; dictEN[L"Успех"] = L"Success"; dictBE[L"Успех"] = L"Поспех";
        }

        //Рекурсивно сохраняет исходные (русские) тексты всех контролов для последующего восстановления при смене языка.
        void SaveOriginalTexts(Control^ ctrl)
        {
            if (!originalTexts->ContainsKey(ctrl))
                originalTexts->Add(ctrl, ctrl->Text);
            for each(Control ^ child in ctrl->Controls)
                SaveOriginalTexts(child);
        }

        // Восстанавливает исходные русские тексты контролов перед переключением на другой язык.
        void RestoreOriginalTexts(Control^ ctrl)
        {
            if (originalTexts->ContainsKey(ctrl))
                ctrl->Text = originalTexts[ctrl];
            for each(Control ^ child in ctrl->Controls)
                RestoreOriginalTexts(child);
        }

        // Рекурсивно заменяет тексты контролов согласно выбранному словарю.
        void ApplyLanguageToControl(Control^ ctrl, Dictionary<String^, String^>^ dict)
        {
            if (dict->ContainsKey(ctrl->Text))
                ctrl->Text = dict[ctrl->Text];
            for each(Control ^ child in ctrl->Controls)
                ApplyLanguageToControl(child, dict);
        }

        // Переключает язык интерфейса на указанный (ru, en, be).
        // Восстанавливает исходные русские надписи и применяет нужный словарь.
        void SwitchLanguage(String^ lang)
        {
            RestoreOriginalTexts(this);
            Dictionary<String^, String^>^ dict;
            if (lang == L"en") dict = dictEN;
            else if (lang == L"be") dict = dictBE;
            else dict = dictRU;
            currentLanguage = lang;
            ApplyLanguageToControl(this, dict);

            // Динамический перевод элементов выпадающего списка тем
            if (cmbTheme->Items->Count == 3) {
                cmbTheme->Items[0] = GetText(L"Обычная тема");
                cmbTheme->Items[1] = GetText(L"Ярко-синяя тема");
                cmbTheme->Items[2] = GetText(L"Ярко-розовая тема");
            }
        }

        // Вспомогательный метод для динамического перевода строк сообщений
        String^ GetText(String^ key)
        {
            Dictionary<String^, String^>^ dict;
            if (currentLanguage == L"en") dict = dictEN;
            else if (currentLanguage == L"be") dict = dictBE;
            else dict = dictRU;

            return dict->ContainsKey(key) ? dict[key] : key;
        }

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(LoginForm::typeid));
            this->label1 = (gcnew System::Windows::Forms::Label());
            this->label2 = (gcnew System::Windows::Forms::Label());
            this->txtLogin = (gcnew System::Windows::Forms::TextBox());
            this->txtPassword = (gcnew System::Windows::Forms::TextBox());
            this->btnLogin = (gcnew System::Windows::Forms::Button());
            this->btnCreateAccount = (gcnew System::Windows::Forms::Button());
            this->label3 = (gcnew System::Windows::Forms::Label());
            this->txtConfirmPassword = (gcnew System::Windows::Forms::TextBox());
            this->btnBackToLogin = (gcnew System::Windows::Forms::Button());
            this->btnRegisterConfirm = (gcnew System::Windows::Forms::Button());
            this->cmbLanguage = (gcnew System::Windows::Forms::ComboBox());
            this->cmbTheme = (gcnew System::Windows::Forms::ComboBox());
            this->SuspendLayout();
            // 
            // label1
            // 
            this->label1->AutoSize = true;
            this->label1->Location = System::Drawing::Point(57, 88);
            this->label1->Name = L"label1";
            this->label1->Size = System::Drawing::Size(55, 20);
            this->label1->TabIndex = 0;
            this->label1->Text = L"Логин";
            // 
            // label2
            // 
            this->label2->AutoSize = true;
            this->label2->Location = System::Drawing::Point(57, 161);
            this->label2->Name = L"label2";
            this->label2->Size = System::Drawing::Size(67, 20);
            this->label2->TabIndex = 1;
            this->label2->Text = L"Пароль";
            // 
            // txtLogin
            // 
            this->txtLogin->Location = System::Drawing::Point(325, 88);
            this->txtLogin->Name = L"txtLogin";
            this->txtLogin->Size = System::Drawing::Size(271, 26);
            this->txtLogin->TabIndex = 2;
            // 
            // txtPassword
            // 
            this->txtPassword->Location = System::Drawing::Point(325, 177);
            this->txtPassword->Name = L"txtPassword";
            this->txtPassword->PasswordChar = '*';
            this->txtPassword->Size = System::Drawing::Size(271, 26);
            this->txtPassword->TabIndex = 3;
            // 
            // btnLogin
            // 
            this->btnLogin->Location = System::Drawing::Point(61, 365);
            this->btnLogin->Name = L"btnLogin";
            this->btnLogin->Size = System::Drawing::Size(185, 50);
            this->btnLogin->TabIndex = 4;
            this->btnLogin->Text = L"Войти";
            this->btnLogin->UseVisualStyleBackColor = true;
            this->btnLogin->Click += gcnew System::EventHandler(this, &LoginForm::btnLogin_Click);
            // 
            // btnCreateAccount
            // 
            this->btnCreateAccount->Location = System::Drawing::Point(397, 365);
            this->btnCreateAccount->Name = L"btnCreateAccount";
            this->btnCreateAccount->Size = System::Drawing::Size(199, 50);
            this->btnCreateAccount->TabIndex = 5;
            this->btnCreateAccount->Text = L"Создать аккаунт";
            this->btnCreateAccount->UseVisualStyleBackColor = true;
            this->btnCreateAccount->Click += gcnew System::EventHandler(this, &LoginForm::btnCreateAccount_Click);
            // 
            // label3
            // 
            this->label3->AutoSize = true;
            this->label3->Location = System::Drawing::Point(57, 248);
            this->label3->Name = L"label3";
            this->label3->Size = System::Drawing::Size(194, 20);
            this->label3->TabIndex = 6;
            this->label3->Text = L"Подтверждение пароля";
            this->label3->Visible = false;
            // 
            // txtConfirmPassword
            // 
            this->txtConfirmPassword->Location = System::Drawing::Point(325, 248);
            this->txtConfirmPassword->Name = L"txtConfirmPassword";
            this->txtConfirmPassword->PasswordChar = '*';
            this->txtConfirmPassword->Size = System::Drawing::Size(271, 26);
            this->txtConfirmPassword->TabIndex = 7;
            this->txtConfirmPassword->Visible = false;
            // 
            // btnBackToLogin
            // 
            this->btnBackToLogin->Location = System::Drawing::Point(61, 470);
            this->btnBackToLogin->Name = L"btnBackToLogin";
            this->btnBackToLogin->Size = System::Drawing::Size(179, 46);
            this->btnBackToLogin->TabIndex = 8;
            this->btnBackToLogin->Text = L"Назад";
            this->btnBackToLogin->UseVisualStyleBackColor = true;
            this->btnBackToLogin->Visible = false;
            this->btnBackToLogin->Click += gcnew System::EventHandler(this, &LoginForm::btnBackToLogin_Click);
            // 
            // btnRegisterConfirm
            // 
            this->btnRegisterConfirm->Location = System::Drawing::Point(397, 470);
            this->btnRegisterConfirm->Name = L"btnRegisterConfirm";
            this->btnRegisterConfirm->Size = System::Drawing::Size(199, 45);
            this->btnRegisterConfirm->TabIndex = 9;
            this->btnRegisterConfirm->Text = L"Зарегистрироваться";
            this->btnRegisterConfirm->UseVisualStyleBackColor = true;
            this->btnRegisterConfirm->Visible = false;
            this->btnRegisterConfirm->Click += gcnew System::EventHandler(this, &LoginForm::btnRegisterConfirm_Click);
            // 
            // cmbLanguage
            // 
            this->cmbLanguage->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbLanguage->FormattingEnabled = true;
            this->cmbLanguage->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"Русский", L"English", L"Беларуская" });
            this->cmbLanguage->Location = System::Drawing::Point(61, 25);
            this->cmbLanguage->Name = L"cmbLanguage";
            this->cmbLanguage->Size = System::Drawing::Size(150, 28);
            this->cmbLanguage->TabIndex = 10;
            this->cmbLanguage->SelectedIndexChanged += gcnew System::EventHandler(this, &LoginForm::cmbLanguage_SelectedIndexChanged);
            // 
            // cmbTheme
            // 
            this->cmbTheme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbTheme->FormattingEnabled = true;
            this->cmbTheme->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"Обычная тема", L"Ярко-синяя тема", L"Ярко-розовая тема" });
            this->cmbTheme->Location = System::Drawing::Point(416, 25);
            this->cmbTheme->Name = L"cmbTheme";
            this->cmbTheme->Size = System::Drawing::Size(180, 28);
            this->cmbTheme->TabIndex = 11;
            this->cmbTheme->SelectedIndexChanged += gcnew System::EventHandler(this, &LoginForm::cmbTheme_SelectedIndexChanged);
            // 
            // LoginForm
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(721, 610);
            this->Controls->Add(this->cmbTheme);
            this->Controls->Add(this->cmbLanguage);
            this->Controls->Add(this->btnRegisterConfirm);
            this->Controls->Add(this->btnBackToLogin);
            this->Controls->Add(this->txtConfirmPassword);
            this->Controls->Add(this->label3);
            this->Controls->Add(this->btnCreateAccount);
            this->Controls->Add(this->btnLogin);
            this->Controls->Add(this->txtPassword);
            this->Controls->Add(this->txtLogin);
            this->Controls->Add(this->label2);
            this->Controls->Add(this->label1);
            this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->Name = L"LoginForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"Вход в систему";
            this->ResumeLayout(false);
            this->PerformLayout();

        }
#pragma endregion

        // Проверяет, существует ли файл users.txt.
    private: System::Void EnsureAdminExists()
    {
        String^ path = "users.txt";
        if (!File::Exists(path))
        {
            File::WriteAllText(path, "admin admin admin\n");
        }
    }
    
           // Переключает форму между режимом входа и режимом регистрации.
    private: System::Void SetRegisterMode(bool isRegistering)
    {
        label3->Visible = isRegistering;
        txtConfirmPassword->Visible = isRegistering;
        btnBackToLogin->Visible = isRegistering;
        btnRegisterConfirm->Visible = isRegistering;

        btnLogin->Visible = !isRegistering;
        btnCreateAccount->Visible = !isRegistering;

        this->Text = isRegistering ? GetText(L"Регистрация нового пользователя") : GetText(L"Вход в систему");
    }



           // Смена языка интерфейса при выборе в выпадающем списке cmbLanguage.
    private: System::Void cmbLanguage_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
    {
        int idx = cmbLanguage->SelectedIndex;
        if (idx == 0) SwitchLanguage(L"ru");
        else if (idx == 1) SwitchLanguage(L"en");
        else if (idx == 2) SwitchLanguage(L"be");
    }

    private: System::Void cmbTheme_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e)
    {
        int idx = cmbTheme->SelectedIndex;
        if (idx == 0) {
            this->BackColor = SystemColors::Control; // Обычный (системный)
        }
        else if (idx == 1) {
            this->BackColor = Color::DeepSkyBlue; // Ярко-синий
        }
        else if (idx == 2) {
            this->BackColor = Color::HotPink; // Ярко-розовый
        }
    }

    private: System::Void btnLogin_Click(System::Object^ sender, System::EventArgs^ e)
    {
        String^ login = txtLogin->Text->Trim();
        String^ password = txtPassword->Text;

        if (login == "" || password == "") {
            MessageBox::Show(GetText(L"Заполните все поля."), GetText(L"Ошибка"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        if (File::Exists("users.txt")) {
            cli::array<String^>^ lines = File::ReadAllLines("users.txt");
            for (int i = 0; i < lines->Length; i++) {
                cli::array<String^>^ parts = lines[i]->Split(' ');

                if (parts->Length >= 3 && parts[0] == login && parts[1] == password) {
                    LoggedUser = login;
                    LoggedRole = parts[2];
                    this->DialogResult = System::Windows::Forms::DialogResult::OK;
                    this->Close();
                    return;
                }
            }
        }
        MessageBox::Show(GetText(L"Неверный логин или пароль."), GetText(L"Ошибка"), MessageBoxButtons::OK, MessageBoxIcon::Error);
    }

    private: System::Void btnCreateAccount_Click(System::Object^ sender, System::EventArgs^ e)
    {
        SetRegisterMode(true);
    }

    private: System::Void btnBackToLogin_Click(System::Object^ sender, System::EventArgs^ e)
    {
        SetRegisterMode(false);
    }

     //Обработчик кнопки "Зарегистрироваться". Проверяет введённые данные, отсутствие пробелов и уникальность логина, затем добавляет нового пользователя.
    private: System::Void btnRegisterConfirm_Click(System::Object^ sender, System::EventArgs^ e)
    {
        String^ login = txtLogin->Text->Trim();
        String^ password = txtPassword->Text;

        if (login == "" || password == "" || txtConfirmPassword->Text == "") {
            MessageBox::Show(GetText(L"Заполните все поля."), GetText(L"Ошибка"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        if (password != txtConfirmPassword->Text) {
            MessageBox::Show(GetText(L"Пароли не совпадают."), GetText(L"Ошибка"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        if (login->Contains(" ") || password->Contains(" ")) {
            MessageBox::Show(GetText(L"Пробелы запрещены."), GetText(L"Ошибка"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        if (File::Exists("users.txt")) {
            cli::array<String^>^ lines = File::ReadAllLines("users.txt");
            for (int i = 0; i < lines->Length; i++) {
                cli::array<String^>^ parts = lines[i]->Split(' ');
                if (parts->Length > 0 && parts[0] == login) {
                    MessageBox::Show(GetText(L"Пользователь уже существует."), GetText(L"Ошибка"), MessageBoxButtons::OK, MessageBoxIcon::Error);
                    return;
                }
            }
        }

        File::AppendAllText("users.txt", login + " " + password + " user\n");
        MessageBox::Show(GetText(L"Аккаунт создан!"), GetText(L"Успех"), MessageBoxButtons::OK, MessageBoxIcon::Information);

        txtLogin->Clear();
        txtPassword->Clear();
        txtConfirmPassword->Clear();
        SetRegisterMode(false);
    }
    };
}