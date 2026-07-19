#pragma once
#include <msclr/marshal_cppstd.h> // Для преобразования строк между string и System::String
#include "Graph.h"
#include "PathFinder.h"
#include "DataManager.h"
#using <Microsoft.VisualBasic.dll> // // Для использования InputBox в управлении скоростью

namespace Graphsproject {
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Collections::Generic;
    using namespace System::IO;

    public ref class MyForm : public System::Windows::Forms::Form
    {
    public:
        MyForm(void)
        {
            InitializeComponent();
            graph = new Graph();
            currentFilePath = nullptr;
            InitLanguageDictionaries(); // заполнение словарей переводов
            walkSpeed = 83.33; // та самая стартовая скорость 5 км/ч
            menuCalcSpeed->Click += gcnew EventHandler(this, &MyForm::menuCalcSpeed_Click);
            dgvResults->SelectionChanged += gcnew EventHandler(this, &MyForm::dgvResults_SelectionChanged);
            menuUsers = gcnew ToolStripMenuItem(L"Пользователи");
            menuUsersManage = gcnew ToolStripMenuItem(L"Управление...");
            menuUsersManage->Click += gcnew EventHandler(this, &MyForm::menuUsersManage_Click);
            menuUsers->DropDownItems->Add(menuUsersManage);
            menuUsers->Visible = false;
            menuStrip1->Items->Add(menuUsers);
            русскийToolStripMenuItem1->Click += gcnew EventHandler(this, &MyForm::SwitchToRussian);
            русскийToolStripMenuItem->Click += gcnew EventHandler(this, &MyForm::SwitchToEnglish);
            белорусскийToolStripMenuItem->Click += gcnew EventHandler(this, &MyForm::SwitchToBelarusian);
            // Сохраняем исходные русские тексты всех элементов (контролов, меню, тулбара)
            SaveOriginalTexts(this);
            // Устанавливаем русский язык интерфейса
            SwitchLanguage(L"ru");
            обычнаяТемаToolStripMenuItem->Click += gcnew EventHandler(this, &MyForm::SetDefaultTheme);
            яркосToolStripMenuItem->Click += gcnew EventHandler(this, &MyForm::SetBlueTheme);
            яркорозоваяТемаToolStripMenuItem->Click += gcnew EventHandler(this, &MyForm::SetPinkTheme);
        }

        void SetUserRole(String^ role)
        {
            if (role == "admin")
                menuUsers->Visible = true;
        }

    protected:
        ~MyForm()
        {
            if (components)
            {
                delete graph;
                delete components;
            }
        }

    private: System::Windows::Forms::ToolStripMenuItem^ menuUsers;
    private: System::Windows::Forms::ToolStripMenuItem^ menuUsersManage;
    private: System::Windows::Forms::MenuStrip^ menuStrip1;
    private: System::Windows::Forms::ToolStripMenuItem^ файToolStripMenuItem;
    private: System::Windows::Forms::ToolStripMenuItem^ menuFileOpen;
    private: System::Windows::Forms::ToolStripMenuItem^ menuFileSave;
    private: System::Windows::Forms::ToolStripMenuItem^ menuFileExit;
    private: System::Windows::Forms::ToolStripMenuItem^ правкаToolStripMenuItem;
    private: System::Windows::Forms::ToolStripMenuItem^ menuEditAddVertex;
    private: System::Windows::Forms::ToolStripMenuItem^ menuEditAddEdge;
    private: System::Windows::Forms::ToolStripMenuItem^ menuEditAddObstacle;
    private: System::Windows::Forms::ToolStripMenuItem^ menuEditDeleteSelected;
    private: System::Windows::Forms::ToolStripMenuItem^ видToolStripMenuItem;
    private: System::Windows::Forms::ToolStripMenuItem^ menuViewBgColor;
    private: System::Windows::Forms::ToolStripMenuItem^ обычнаяТемаToolStripMenuItem;
    private: System::Windows::Forms::ToolStripMenuItem^ яркосToolStripMenuItem;
    private: System::Windows::Forms::ToolStripMenuItem^ яркорозоваяТемаToolStripMenuItem;
    private: System::Windows::Forms::ToolStripMenuItem^ menuViewLanguage;
    private: System::Windows::Forms::ToolStripMenuItem^ русскийToolStripMenuItem;
    private: System::Windows::Forms::ToolStripMenuItem^ русскийToolStripMenuItem1;
    private: System::Windows::Forms::ToolStripMenuItem^ белорусскийToolStripMenuItem;
    private: System::Windows::Forms::ToolStripMenuItem^ рассчетыToolStripMenuItem;
    private: System::Windows::Forms::ToolStripMenuItem^ menuCalcRun;
    private: System::Windows::Forms::ToolStripMenuItem^ menuCalcSpeed;
    private: System::Windows::Forms::ToolStripMenuItem^ справкаToolStripMenuItem;
    private: System::Windows::Forms::ToolStripMenuItem^ menuHelpAbout;
    private: System::Windows::Forms::ToolStrip^ toolStrip1;
    private: System::Windows::Forms::ToolStripButton^ tsBtnAddVertex;
    private: System::Windows::Forms::ToolStripButton^ tsBtnAddEdge;
    private: System::Windows::Forms::ToolStripButton^ tsBtnAddObstacle;
    private: System::Windows::Forms::ToolStripButton^ tsBtnCalculate;
    private: System::Windows::Forms::ToolStripButton^ tsBtnClearAll;
    private: System::Windows::Forms::SplitContainer^ splitContainer1;
    private: System::Windows::Forms::TabControl^ tabControlMain;
    private: System::Windows::Forms::TabPage^ tabVertices;
    private: System::Windows::Forms::TabPage^ tabEdges;
    private: System::Windows::Forms::TabPage^ tabObstacles;
    private: System::Windows::Forms::DataGridView^ dgvVertices;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colVertexName;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colVertexX;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colVertexY;
    private: System::Windows::Forms::GroupBox^ groupBoxAddVertex;
    private: System::Windows::Forms::Label^ label1;
    private: System::Windows::Forms::TextBox^ txtVertexName;
    private: System::Windows::Forms::Label^ label2;
    private: System::Windows::Forms::TextBox^ txtVertexX;
    private: System::Windows::Forms::Label^ label3;
    private: System::Windows::Forms::TextBox^ txtVertexY;
    private: System::Windows::Forms::Button^ btnAddVertex;
    private: System::Windows::Forms::Button^ btnDeleteVertex;
    private: System::Windows::Forms::DataGridView^ dgvEdges;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colEdgeFrom;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colEdgeTo;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colEdgeDistance;
    private: System::Windows::Forms::GroupBox^ groupBoxAddEdge;
    private: System::Windows::Forms::Label^ label4;
    private: System::Windows::Forms::TextBox^ txtEdgeFrom;
    private: System::Windows::Forms::Label^ label5;
    private: System::Windows::Forms::TextBox^ txtEdgeTo;
    private: System::Windows::Forms::Label^ label6;
    private: System::Windows::Forms::TextBox^ txtEdgeDistance;
    private: System::Windows::Forms::Button^ btnAddEdge;
    private: System::Windows::Forms::Button^ btnDeleteEdge;
    private: System::Windows::Forms::DataGridView^ dgvObstacles;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colObstacleX;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colObstacleY;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colObstacleWidth;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colObstacleHeight;
    private: System::Windows::Forms::GroupBox^ groupBoxAddObstacle;
    private: System::Windows::Forms::Label^ label7;
    private: System::Windows::Forms::TextBox^ txtObsX;
    private: System::Windows::Forms::Label^ label8;
    private: System::Windows::Forms::TextBox^ txtObsY;
    private: System::Windows::Forms::Label^ label9;
    private: System::Windows::Forms::TextBox^ txtObsWidth;
    private: System::Windows::Forms::Label^ label10;
    private: System::Windows::Forms::TextBox^ txtObsHeight;
    private: System::Windows::Forms::Button^ btnAddObstacle;
    private: System::Windows::Forms::Button^ btnDeleteObstacle;
    private: System::Windows::Forms::GroupBox^ groupBoxQueries;
    private: System::Windows::Forms::Label^ label11;
    private: System::Windows::Forms::Label^ label12;
    private: System::Windows::Forms::ComboBox^ cmbStartVertex;
    private: System::Windows::Forms::ComboBox^ cmbEndVertex;
    private: System::Windows::Forms::Button^ btnAddQuery;
    private: System::Windows::Forms::Button^ btnDeleteQuery;
    private: System::Windows::Forms::DataGridView^ dgvQueries;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colQueryStart;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colQueryEnd;
    private: System::Windows::Forms::GroupBox^ groupBoxResults;
    private: System::Windows::Forms::DataGridView^ dgvResults;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colResStart;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colResEnd;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colResPath;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colResLength;
    private: System::Windows::Forms::DataGridViewTextBoxColumn^ colResTime;
    private: System::Windows::Forms::Button^ btnCalculate;
    private: System::Windows::Forms::Panel^ canvasPanel;

    private:
        System::ComponentModel::Container^ components;
        Graph* graph;
        double walkSpeed;
        // Словари для локализации
        Dictionary<String^, String^>^ dictRU = gcnew Dictionary<String^, String^>();
        Dictionary<String^, String^>^ dictEN = gcnew Dictionary<String^, String^>();
        Dictionary<String^, String^>^ dictBE = gcnew Dictionary<String^, String^>();
        String^ currentLanguage = L"ru";
        // Словари для сохранения исходных русских текстов
        Dictionary<Control^, String^>^ originalTexts = gcnew Dictionary<Control^, String^>();
        Dictionary<ToolStripItem^, String^>^ originalItemTexts = gcnew Dictionary<ToolStripItem^, String^>();
        String^ currentFilePath;

        // Загружает список пользователей из файла в таблицу 
        void AdminLoadUsers(DataGridView^ dgvUsers) {
            dgvUsers->Rows->Clear();
            if (File::Exists("users.txt")) {
                for each(String ^ line in File::ReadAllLines("users.txt")) {
                    cli::array<String^>^ parts = line->Split(' ');
                    if (parts->Length >= 3) {
                        dgvUsers->Rows->Add(parts[0], parts[1], parts[2]);
                    }
                }
            }
        }

        
        void AdminAddUser(DataGridView^ dgvUsers) {
            String^ login = Microsoft::VisualBasic::Interaction::InputBox(GetText(L"Логин:"), GetText(L"Новый пользователь"), "", -1, -1);
            if (String::IsNullOrEmpty(login)) return;
            String^ password = Microsoft::VisualBasic::Interaction::InputBox(GetText(L"Пароль:"), GetText(L"Новый пользователь"), "", -1, -1);
            if (String::IsNullOrEmpty(password)) return;
            if (File::Exists("users.txt")) {
                for each(String ^ line in File::ReadAllLines("users.txt")) {
                    if (line->Split(' ')[0] == login) {
                        MessageBox::Show(GetText(L"Пользователь с таким логином уже существует."));
                        return;
                    }
                }
            }
            File::AppendAllText("users.txt", login + " " + password + " user\n");
            AdminLoadUsers(dgvUsers);
        }

        // Удаляет выбранного пользователя (кроме admin) из файла.
        void AdminDeleteUser(DataGridView^ dgvUsers) {
            if (dgvUsers->SelectedRows->Count == 0) {
                MessageBox::Show(GetText(L"Выберите пользователя для удаления."));
                return;
            }
            String^ login = dgvUsers->SelectedRows[0]->Cells[0]->Value->ToString();
            if (login == "admin") {
                MessageBox::Show(GetText(L"Нельзя удалить администратора."));
                return;
            }
            List<String^>^ linesToKeep = gcnew List<String^>();
            if (File::Exists("users.txt")) {
                for each(String ^ line in File::ReadAllLines("users.txt")) {
                    if (line->Split(' ')[0] != login) {
                        linesToKeep->Add(line);
                    }
                }
            }
            File::WriteAllLines("users.txt", linesToKeep->ToArray());
            AdminLoadUsers(dgvUsers);
        }

        void AdminChangePassword(DataGridView^ dgvUsers) {
            if (dgvUsers->SelectedRows->Count == 0) {
                MessageBox::Show(GetText(L"Выберите пользователя для смены пароля."));
                return;
            }
            String^ login = dgvUsers->SelectedRows[0]->Cells[0]->Value->ToString();
            String^ newPassword = Microsoft::VisualBasic::Interaction::InputBox(GetText(L"Введите новый пароль для ") + login + ":", GetText(L"Смена пароля"), "", -1, -1);
            if (String::IsNullOrEmpty(newPassword)) return;
            List<String^>^ updatedLines = gcnew List<String^>();
            if (File::Exists("users.txt")) {
                for each(String ^ line in File::ReadAllLines("users.txt")) {
                    cli::array<String^>^ parts = line->Split(' ');
                    if (parts->Length >= 3 && parts[0] == login) {
                        updatedLines->Add(login + " " + newPassword + " " + parts[2]);
                    }
                    else {
                        updatedLines->Add(line);
                    }
                }
            }
            File::WriteAllLines("users.txt", updatedLines->ToArray());
            AdminLoadUsers(dgvUsers);
        }

        System::Void AdminBtnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
            Button^ btn = safe_cast<Button^>(sender);
            DataGridView^ dgv = safe_cast<DataGridView^>(btn->Tag);
            AdminAddUser(dgv);
        }

        System::Void AdminBtnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
            Button^ btn = safe_cast<Button^>(sender);
            DataGridView^ dgv = safe_cast<DataGridView^>(btn->Tag);
            AdminDeleteUser(dgv);
        }

        System::Void AdminBtnChangePass_Click(System::Object^ sender, System::EventArgs^ e) {
            Button^ btn = safe_cast<Button^>(sender);
            DataGridView^ dgv = safe_cast<DataGridView^>(btn->Tag);
            AdminChangePassword(dgv);
        }

        System::Void AdminBtnRefresh_Click(System::Object^ sender, System::EventArgs^ e) {
            Button^ btn = safe_cast<Button^>(sender);
            DataGridView^ dgv = safe_cast<DataGridView^>(btn->Tag);
            AdminLoadUsers(dgv);
        }

        void SaveToFile(String^ path) {
            std::vector<std::string> results;
            for (int i = 0; i < dgvResults->Rows->Count; i++) {
                String^ managedLine = String::Format("{0};{1};{2};{3};{4}",
                    dgvResults->Rows[i]->Cells[0]->Value,
                    dgvResults->Rows[i]->Cells[1]->Value,
                    dgvResults->Rows[i]->Cells[2]->Value,
                    dgvResults->Rows[i]->Cells[3]->Value,
                    dgvResults->Rows[i]->Cells[4]->Value);
                results.push_back(msclr::interop::marshal_as<std::string>(managedLine));
            }
            DataManager dm;
            if (dm.saveToTxt(*graph, results, msclr::interop::marshal_as<std::string>(path), walkSpeed)) {
                currentFilePath = path;
                MessageBox::Show(GetText(L"Файл сохранён."), GetText(L"Сохранение"), MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
            else {
                MessageBox::Show(GetText(L"Ошибка при сохранении."), GetText(L"Ошибка"), MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void OpenFromFile(String^ path) {
            DataManager dm;
            std::vector<std::string> results;
            double loadedSpeed = 83.33;
            Graph loaded = dm.loadFromTxt(msclr::interop::marshal_as<std::string>(path), results, loadedSpeed);
            *graph = loaded;
            walkSpeed = loadedSpeed;
            dgvVertices->Rows->Clear();
            dgvEdges->Rows->Clear();
            dgvObstacles->Rows->Clear();
            dgvQueries->Rows->Clear();
            dgvResults->Rows->Clear();
            cmbStartVertex->Items->Clear();
            cmbEndVertex->Items->Clear();
            vector<Vertex>& vertices = graph->getVertices();
            for (size_t i = 0; i < vertices.size(); i++) {
                String^ name = msclr::interop::marshal_as<String^>(vertices[i].name);
                dgvVertices->Rows->Add(name, vertices[i].x.ToString(), vertices[i].y.ToString());
                cmbStartVertex->Items->Add(name);
                cmbEndVertex->Items->Add(name);
            }
            vector<Edge>& edges = graph->getEdges();
            for (size_t i = 0; i < edges.size(); i++) {
                dgvEdges->Rows->Add(edges[i].fromID.ToString(), edges[i].toID.ToString(), edges[i].distance.ToString("F1"));
            }
            vector<Obstacle>& obstacles = graph->getObstacles();
            for (size_t i = 0; i < obstacles.size(); i++) {
                dgvObstacles->Rows->Add(obstacles[i].x, obstacles[i].y, obstacles[i].width, obstacles[i].height);
            }
            for (size_t i = 0; i < results.size(); i++) {
                String^ managedLine = msclr::interop::marshal_as<String^>(results[i]);
                cli::array<String^>^ parts = managedLine->Split(';');
                if (parts->Length >= 5) {
                    dgvResults->Rows->Add(parts[0], parts[1], parts[2], parts[3], parts[4]);
                }
            }
            currentFilePath = path;
            canvasPanel->Invalidate();
            MessageBox::Show(GetText(L"Файл открыт."), GetText(L"Открытие"), MessageBoxButtons::OK, MessageBoxIcon::Information);
        }

        void InitLanguageDictionaries()
        {
            // Форма и админ-панель
            dictRU[L"FormTitle"] = L"Система расчетов кратчайшего пути. (c)Блахотин Глеб 2026"; dictEN[L"FormTitle"] = L"Shortest path calculation system. (c) Gleb Blakhotin 2026"; dictBE[L"FormTitle"] = L"Сістэма разлікаў найкароткага шляху. (c)Блахацін Глеб 2026";
            dictRU[L"Управление пользователями"] = L"Управление пользователями"; dictEN[L"Управление пользователями"] = L"User Management"; dictBE[L"Управление пользователями"] = L"Кіраванне карыстальнікамі";
            dictRU[L"Логин"] = L"Логин"; dictEN[L"Логин"] = L"Login"; dictBE[L"Логин"] = L"Лагін";
            dictRU[L"Пароль"] = L"Пароль"; dictEN[L"Пароль"] = L"Password"; dictBE[L"Пароль"] = L"Пароль";
            dictRU[L"Роль"] = L"Роль"; dictEN[L"Роль"] = L"Role"; dictBE[L"Роль"] = L"Роля";
            dictRU[L"Удалить"] = L"Удалить"; dictEN[L"Удалить"] = L"Delete"; dictBE[L"Удалить"] = L"Выдаліць";
            dictRU[L"Сменить пароль"] = L"Сменить пароль"; dictEN[L"Сменить пароль"] = L"Change password"; dictBE[L"Сменить пароль"] = L"Змяніць пароль";
            dictRU[L"Обновить"] = L"Обновить"; dictEN[L"Обновить"] = L"Refresh"; dictBE[L"Обновить"] = L"Абнавіць";

            // Сообщения
            dictRU[L"Логин:"] = L"Логин:"; dictEN[L"Логин:"] = L"Login:"; dictBE[L"Логин:"] = L"Лагін:";
            dictRU[L"Новый пользователь"] = L"Новый пользователь"; dictEN[L"Новый пользователь"] = L"New User"; dictBE[L"Новый пользователь"] = L"Новы карыстальнік";
            dictRU[L"Пароль:"] = L"Пароль:"; dictEN[L"Пароль:"] = L"Password:"; dictBE[L"Пароль:"] = L"Пароль:";
            dictRU[L"Пользователь с таким логином уже существует."] = L"Пользователь с таким логином уже существует."; dictEN[L"Пользователь с таким логином уже существует."] = L"User already exists."; dictBE[L"Пользователь с таким логином уже существует."] = L"Карыстальнік ужо існуе.";
            dictRU[L"Выберите пользователя для удаления."] = L"Выберите пользователя для удаления."; dictEN[L"Выберите пользователя для удаления."] = L"Select a user to delete."; dictBE[L"Выберите пользователя для удаления."] = L"Выберыце карыстальніка для выдалення.";
            dictRU[L"Нельзя удалить администратора."] = L"Нельзя удалить администратора."; dictEN[L"Нельзя удалить администратора."] = L"Cannot delete admin."; dictBE[L"Нельзя удалить администратора."] = L"Нельга выдаліць адміністратара.";
            dictRU[L"Выберите пользователя для смены пароля."] = L"Выберите пользователя для смены пароля."; dictEN[L"Выберите пользователя для смены пароля."] = L"Select a user to change password."; dictBE[L"Выберите пользователя для смены пароля."] = L"Выберыце карыстальніка для змены пароля.";
            dictRU[L"Введите новый пароль для "] = L"Введите новый пароль для "; dictEN[L"Введите новый пароль для "] = L"Enter a new password for "; dictBE[L"Введите новый пароль для "] = L"Увядзіце новы пароль для ";
            dictRU[L"Смена пароля"] = L"Смена пароля"; dictEN[L"Смена пароля"] = L"Change Password"; dictBE[L"Смена пароля"] = L"Змена пароля";
            dictRU[L"Файл сохранён."] = L"Файл сохранён."; dictEN[L"Файл сохранён."] = L"File saved."; dictBE[L"Файл сохранён."] = L"Файл захаваны.";
            dictRU[L"Сохранение"] = L"Сохранение"; dictEN[L"Сохранение"] = L"Save"; dictBE[L"Сохранение"] = L"Захаванне";
            dictRU[L"Ошибка при сохранении."] = L"Ошибка при сохранении."; dictEN[L"Ошибка при сохранении."] = L"Save error."; dictBE[L"Ошибка при сохранении."] = L"Памылка пры захаванні.";
            dictRU[L"Ошибка"] = L"Ошибка"; dictEN[L"Ошибка"] = L"Error"; dictBE[L"Ошибка"] = L"Памылка";
            dictRU[L"Файл открыт."] = L"Файл открыт."; dictEN[L"Файл открыт."] = L"File opened."; dictBE[L"Файл открыт."] = L"Файл адкрыты.";
            dictRU[L"Открытие"] = L"Открытие"; dictEN[L"Открытие"] = L"Open"; dictBE[L"Открытие"] = L"Адкрыццё";
            dictRU[L"Пожалуйста, введите название здания и корректные числовые координаты."] = L"Пожалуйста, введите название здания и корректные числовые координаты."; dictEN[L"Пожалуйста, введите название здания и корректные числовые координаты."] = L"Please enter a valid building name and numeric coordinates."; dictBE[L"Пожалуйста, введите название здания и корректные числовые координаты."] = L"Калі ласка, увядзіце назву будынка і карэктныя лікавыя каардынаты.";
            dictRU[L"Ошибка ввода"] = L"Ошибка ввода"; dictEN[L"Ошибка ввода"] = L"Input error"; dictBE[L"Ошибка ввода"] = L"Памылка ўводу";
            dictRU[L"Выберите здание в таблице."] = L"Выберите здание в таблице."; dictEN[L"Выберите здание в таблице."] = L"Select a building in the table."; dictBE[L"Выберите здание в таблице."] = L"Выберыце будынак у табліцы.";
            dictRU[L"ID начала, ID конца и расстояние должны быть числами."] = L"ID начала, ID конца и расстояние должны быть числами."; dictEN[L"ID начала, ID конца и расстояние должны быть числами."] = L"Start ID, End ID, and Distance must be numbers."; dictBE[L"ID начала, ID конца и расстояние должны быть числами."] = L"ID пачатку, ID канца і адлегласць павінны быць лічбамі.";
            dictRU[L"Не удалось добавить дорогу."] = L"Не удалось добавить дорогу."; dictEN[L"Не удалось добавить дорогу."] = L"Failed to add road."; dictBE[L"Не удалось добавить дорогу."] = L"Не ўдалося дадаць дарогу.";
            dictRU[L"Выберите дорогу в таблице."] = L"Выберите дорогу в таблице."; dictEN[L"Выберите дорогу в таблице."] = L"Select a road in the table."; dictBE[L"Выберите дорогу в таблице."] = L"Выберыце дарогу ў табліцы.";
            dictRU[L"Введите положительные размеры."] = L"Введите положительные размеры."; dictEN[L"Введите положительные размеры."] = L"Enter positive dimensions."; dictBE[L"Введите положительные размеры."] = L"Увядзіце дадатныя памеры.";
            dictRU[L"Выберите препятствие."] = L"Выберите препятствие."; dictEN[L"Выберите препятствие."] = L"Select an obstacle."; dictBE[L"Выберите препятствие."] = L"Выберыце перашкоду.";
            dictRU[L"Выберите начальное и конечное здание."] = L"Выберите начальное и конечное здание."; dictEN[L"Выберите начальное и конечное здание."] = L"Select start and end buildings."; dictBE[L"Выберите начальное и конечное здание."] = L"Выберыце пачатковы і канцавы будынак.";
            dictRU[L"Выберите запрос."] = L"Выберите запрос."; dictEN[L"Выберите запрос."] = L"Select a query."; dictBE[L"Выберите запрос."] = L"Выберыце запыт.";
            dictRU[L"Скорость движения (км/ч):"] = L"Скорость движения (км/ч):"; dictEN[L"Скорость движения (км/ч):"] = L"Movement speed (km/h):"; dictBE[L"Скорость движения (км/ч):"] = L"Хуткасць руху (км/г):";
            dictRU[L"Настройка скорости"] = L"Настройка скорости"; dictEN[L"Настройка скорости"] = L"Speed Settings"; dictBE[L"Настройка скорости"] = L"Наладка хуткасці";
            dictRU[L"Введите положительное число."] = L"Введите положительное число."; dictEN[L"Введите положительное число."] = L"Enter a positive number."; dictBE[L"Введите положительное число."] = L"Увядзіце дадатны лік.";
            dictRU[L"Файл справки не найден."] = L"Файл справки не найден."; dictEN[L"Файл справки не найден."] = L"Help file not found."; dictBE[L"Файл справки не найден."] = L"Файл даведкі не знойдзены.";

            // Меню верхнего уровня
            dictRU[L"Файл"] = L"Файл"; dictEN[L"Файл"] = L"File"; dictBE[L"Файл"] = L"Файл";
            dictRU[L"Правка"] = L"Правка"; dictEN[L"Правка"] = L"Edit"; dictBE[L"Правка"] = L"Праўка";
            dictRU[L"Вид"] = L"Вид"; dictEN[L"Вид"] = L"View"; dictBE[L"Вид"] = L"Выгляд";
            dictRU[L"Рассчеты"] = L"Рассчеты"; dictEN[L"Рассчеты"] = L"Calculations"; dictBE[L"Рассчеты"] = L"Разлікі";
            dictRU[L"Справка"] = L"Справка"; dictEN[L"Справка"] = L"Help"; dictBE[L"Справка"] = L"Даведка";
            // Подменю Файл
            dictRU[L"Открыть"] = L"Открыть"; dictEN[L"Открыть"] = L"Open"; dictBE[L"Открыть"] = L"Адкрыць";
            dictRU[L"Сохранить"] = L"Сохранить"; dictEN[L"Сохранить"] = L"Save"; dictBE[L"Сохранить"] = L"Захаваць";
            dictRU[L"Выход"] = L"Выход"; dictEN[L"Выход"] = L"Exit"; dictBE[L"Выход"] = L"Выхад";
            // Подменю Правка
            dictRU[L"Добавить здание"] = L"Добавить здание"; dictEN[L"Добавить здание"] = L"Add building"; dictBE[L"Добавить здание"] = L"Дадаць будынак";
            dictRU[L"Добавить дорогу"] = L"Добавить дорогу"; dictEN[L"Добавить дорогу"] = L"Add road"; dictBE[L"Добавить дорогу"] = L"Дадаць дарогу";
            dictRU[L"Добавить препятствие"] = L"Добавить препятствие"; dictEN[L"Добавить препятствие"] = L"Add obstacle"; dictBE[L"Добавить препятствие"] = L"Дадаць перашкоду";
            dictRU[L"Очистить все"] = L"Очистить все"; dictEN[L"Очистить все"] = L"Clear all"; dictBE[L"Очистить все"] = L"Ачысціць усё";
            // Подменю Вид
            dictRU[L"Изменить цвет"] = L"Изменить цвет"; dictEN[L"Изменить цвет"] = L"Change color"; dictBE[L"Изменить цвет"] = L"Змяніць колер";
            dictRU[L"Изменить язык"] = L"Изменить язык"; dictEN[L"Изменить язык"] = L"Change language"; dictBE[L"Изменить язык"] = L"Змяніць мову";
            dictRU[L"Обычная тема"] = L"Обычная тема"; dictEN[L"Обычная тема"] = L"Default"; dictBE[L"Обычная тема"] = L"Звычайная";
            dictRU[L"Ярко-синняя тема"] = L"Ярко-синняя тема"; dictEN[L"Ярко-синняя тема"] = L"Blue"; dictBE[L"Ярко-синняя тема"] = L"Сіняя";
            dictRU[L"Ярко-розовая тема"] = L"Ярко-розовая тема"; dictEN[L"Ярко-розовая тема"] = L"Pink"; dictBE[L"Ярко-розовая тема"] = L"Ружовая";
            dictRU[L"Английский"] = L"Английский"; dictEN[L"Английский"] = L"English"; dictBE[L"Английский"] = L"Англійская";
            dictRU[L"Русский"] = L"Русский"; dictEN[L"Русский"] = L"Russian"; dictBE[L"Русский"] = L"Руская";
            dictRU[L"Белорусский"] = L"Белорусский"; dictEN[L"Белорусский"] = L"Belarusian"; dictBE[L"Белорусский"] = L"Беларуская";
            // Подменю Расчёты
            dictRU[L"Рассчитать значения"] = L"Рассчитать значения"; dictEN[L"Рассчитать значения"] = L"Calculate"; dictBE[L"Рассчитать значения"] = L"Разлічыць";
            dictRU[L"Настройка скорости"] = L"Настройка скорости"; dictEN[L"Настройка скорости"] = L"Speed settings"; dictBE[L"Настройка скорости"] = L"Наладка хуткасці";
            // Справка
            dictRU[L"О программе"] = L"О программе"; dictEN[L"О программе"] = L"About"; dictBE[L"О программе"] = L"Аб праграме";
            // Кнопки на ToolStrip
            dictRU[L"Рассчитать"] = L"Рассчитать"; dictEN[L"Рассчитать"] = L"Calculate"; dictBE[L"Рассчитать"] = L"Разлічыць";
            // Вкладки TabControl
            dictRU[L"Здания"] = L"Здания"; dictEN[L"Здания"] = L"Buildings"; dictBE[L"Здания"] = L"Будынкі";
            dictRU[L"Дороги"] = L"Дороги"; dictEN[L"Дороги"] = L"Roads"; dictBE[L"Дороги"] = L"Дарогі";
            dictRU[L"Препятствие"] = L"Препятствие"; dictEN[L"Препятствие"] = L"Obstacle"; dictBE[L"Препятствие"] = L"Перашкода";
            // Группы (GroupBox)
            dictRU[L"Добавление здания"] = L"Добавление здания"; dictEN[L"Добавление здания"] = L"Add building"; dictBE[L"Добавление здания"] = L"Дадаванне будынка";
            dictRU[L"Добавление дороги"] = L"Добавление дороги"; dictEN[L"Добавление дороги"] = L"Add road"; dictBE[L"Добавление дороги"] = L"Дадаванне дарогі";
            dictRU[L"Добавление препятствия"] = L"Добавление препятствия"; dictEN[L"Добавление препятствия"] = L"Add obstacle"; dictBE[L"Добавление препятствия"] = L"Дадаванне перашкоды";
            dictRU[L"Запрос на расчёт"] = L"Запрос на расчёт"; dictEN[L"Запрос на расчёт"] = L"Query"; dictBE[L"Запрос на расчёт"] = L"Запыт на разлік";
            dictRU[L"Результаты расчёта"] = L"Результаты расчёта"; dictEN[L"Результаты расчёта"] = L"Results"; dictBE[L"Результаты расчёта"] = L"Вынікі разліку";
            // Кнопки внутри GroupBox
            dictRU[L"Добавить"] = L"Добавить"; dictEN[L"Добавить"] = L"Add"; dictBE[L"Добавить"] = L"Дадаць";
            dictRU[L"Удалить выбранное"] = L"Удалить выбранное"; dictEN[L"Удалить выбранное"] = L"Delete selected"; dictBE[L"Удалить выбранное"] = L"Выдаліць выбранае";
            dictRU[L"Добавить запрос"] = L"Добавить запрос"; dictEN[L"Добавить запрос"] = L"Add query"; dictBE[L"Добавить запрос"] = L"Дадаць запыт";
            dictRU[L"Удалить запрос"] = L"Удалить запрос"; dictEN[L"Удалить запрос"] = L"Delete query"; dictBE[L"Удалить запрос"] = L"Выдаліць запыт";
            // Заголовки DataGridView
            dictRU[L"Название"] = L"Название"; dictEN[L"Название"] = L"Name"; dictBE[L"Название"] = L"Назва";
            dictRU[L"X"] = L"X"; dictEN[L"X"] = L"X"; dictBE[L"X"] = L"X";
            dictRU[L"Y"] = L"Y"; dictEN[L"Y"] = L"Y"; dictBE[L"Y"] = L"Y";
            dictRU[L"Откуда"] = L"Откуда"; dictEN[L"Откуда"] = L"From"; dictBE[L"Откуда"] = L"Адкуль";
            dictRU[L"Куда"] = L"Куда"; dictEN[L"Куда"] = L"To"; dictBE[L"Куда"] = L"Куды";
            dictRU[L"Расстояние"] = L"Расстояние"; dictEN[L"Расстояние"] = L"Distance"; dictBE[L"Расстояние"] = L"Адлегласць";
            dictRU[L"Ширина"] = L"Ширина"; dictEN[L"Ширина"] = L"Width"; dictBE[L"Ширина"] = L"Шырыня";
            dictRU[L"Высота"] = L"Высота"; dictEN[L"Высота"] = L"Height"; dictBE[L"Высота"] = L"Вышыня";
            dictRU[L"Начало"] = L"Начало"; dictEN[L"Начало"] = L"Start"; dictBE[L"Начало"] = L"Пачатак";
            dictRU[L"Конец"] = L"Конец"; dictEN[L"Конец"] = L"End"; dictBE[L"Конец"] = L"Канец";
            dictRU[L"Путь"] = L"Путь"; dictEN[L"Путь"] = L"Path"; dictBE[L"Путь"] = L"Шлях";
            dictRU[L"Длина"] = L"Длина"; dictEN[L"Длина"] = L"Length"; dictBE[L"Длина"] = L"Даўжыня";
            dictRU[L"Время"] = L"Время"; dictEN[L"Время"] = L"Time"; dictBE[L"Время"] = L"Час";
            // Надписи Label
            dictRU[L"Начальное здание:"] = L"Начальное здание:"; dictEN[L"Начальное здание:"] = L"Start building:"; dictBE[L"Начальное здание:"] = L"Пачатковы будынак:";
            dictRU[L"Конечное здание:"] = L"Конечное здание:"; dictEN[L"Конечное здание:"] = L"End building:"; dictBE[L"Конечное здание:"] = L"Канцавы будынак:";
            // Дополнительные
            dictRU[L"Пользователи"] = L"Пользователи"; dictEN[L"Пользователи"] = L"Users"; dictBE[L"Пользователи"] = L"Карыстальнікі";
            dictRU[L"Управление..."] = L"Управление..."; dictEN[L"Управление..."] = L"Manage..."; dictBE[L"Управление..."] = L"Кіраванне...";
        }

        String^ GetText(String^ key)
        {
            Dictionary<String^, String^>^ dict = dictRU;
            if (currentLanguage == L"en") dict = dictEN;
            else if (currentLanguage == L"be") dict = dictBE;

            if (dict->ContainsKey(key)) return dict[key];
            return key;
        }

        void ApplyLanguageToControl(Control^ ctrl, Dictionary<String^, String^>^ dict)
        {
            if (dict->ContainsKey(ctrl->Text))
                ctrl->Text = dict[ctrl->Text];
            if (ctrl->GetType() == System::Windows::Forms::MenuStrip::typeid)
            {
                MenuStrip^ menu = (MenuStrip^)ctrl;
                for each(ToolStripMenuItem ^ item in menu->Items)
                    ApplyLanguageToMenuItem(item, dict);
            }
            if (ctrl->GetType() == System::Windows::Forms::ToolStrip::typeid)
            {
                ToolStrip^ tool = (ToolStrip^)ctrl;
                for each(ToolStripItem ^ item in tool->Items)
                {
                    if (dict->ContainsKey(item->Text))
                        item->Text = dict[item->Text];
                }
            }
            if (ctrl->GetType() == System::Windows::Forms::TabControl::typeid)
            {
                TabControl^ tab = (TabControl^)ctrl;
                for each(TabPage ^ page in tab->TabPages)
                {
                    if (dict->ContainsKey(page->Text))
                        page->Text = dict[page->Text];
                }
            }
            if (ctrl->GetType() == System::Windows::Forms::DataGridView::typeid)
            {
                DataGridView^ dgv = (DataGridView^)ctrl;
                for each(DataGridViewColumn ^ col in dgv->Columns)
                {
                    if (dict->ContainsKey(col->HeaderText))
                        col->HeaderText = dict[col->HeaderText];
                }
            }
            for each(Control ^ child in ctrl->Controls)
                ApplyLanguageToControl(child, dict);
        }

        void ApplyLanguageToMenuItem(ToolStripMenuItem^ item, Dictionary<String^, String^>^ dict)
        {
            if (dict->ContainsKey(item->Text))
                item->Text = dict[item->Text];
            for each(ToolStripItem ^ child in item->DropDownItems)
            {
                ToolStripMenuItem^ childItem = dynamic_cast<ToolStripMenuItem^>(child);
                if (childItem != nullptr)
                    ApplyLanguageToMenuItem(childItem, dict);
                else
                    if (dict->ContainsKey(child->Text))
                        child->Text = dict[child->Text];
            }
        }

        void SaveOriginalTexts(Control^ ctrl)
        {
            if (!originalTexts->ContainsKey(ctrl))
                originalTexts->Add(ctrl, ctrl->Text);
            for each(Control ^ child in ctrl->Controls)
                SaveOriginalTexts(child);
            if (ctrl->GetType() == System::Windows::Forms::MenuStrip::typeid)
            {
                MenuStrip^ menu = (MenuStrip^)ctrl;
                for each(ToolStripMenuItem ^ item in menu->Items)
                    SaveOriginalMenuItemTexts(item);
            }
            if (ctrl->GetType() == System::Windows::Forms::ToolStrip::typeid)
            {
                ToolStrip^ tool = (ToolStrip^)ctrl;
                for each(ToolStripItem ^ item in tool->Items)
                {
                    if (!originalItemTexts->ContainsKey(item))
                        originalItemTexts->Add(item, item->Text);
                }
            }
        }

        void SaveOriginalMenuItemTexts(ToolStripMenuItem^ item)
        {
            if (!originalItemTexts->ContainsKey(item))
                originalItemTexts->Add(item, item->Text);
            for each(ToolStripItem ^ child in item->DropDownItems)
            {
                ToolStripMenuItem^ childItem = dynamic_cast<ToolStripMenuItem^>(child);
                if (childItem != nullptr)
                    SaveOriginalMenuItemTexts(childItem);
                else
                    if (!originalItemTexts->ContainsKey(child))
                        originalItemTexts->Add(child, child->Text);
            }
        }

        void RestoreOriginalTexts(Control^ ctrl)
        {
            if (originalTexts->ContainsKey(ctrl))
                ctrl->Text = originalTexts[ctrl];
            if (ctrl->GetType() == System::Windows::Forms::MenuStrip::typeid)
            {
                MenuStrip^ menu = (MenuStrip^)ctrl;
                for each(ToolStripMenuItem ^ item in menu->Items)
                    RestoreOriginalMenuItemTexts(item);
            }
            if (ctrl->GetType() == System::Windows::Forms::ToolStrip::typeid)
            {
                ToolStrip^ tool = (ToolStrip^)ctrl;
                for each(ToolStripItem ^ item in tool->Items)
                {
                    if (originalItemTexts->ContainsKey(item))
                        item->Text = originalItemTexts[item];
                }
            }
            for each(Control ^ child in ctrl->Controls)
                RestoreOriginalTexts(child);
        }

        void RestoreOriginalMenuItemTexts(ToolStripMenuItem^ item)
        {
            if (originalItemTexts->ContainsKey(item))
                item->Text = originalItemTexts[item];
            for each(ToolStripItem ^ child in item->DropDownItems)
            {
                ToolStripMenuItem^ childItem = dynamic_cast<ToolStripMenuItem^>(child);
                if (childItem != nullptr)
                    RestoreOriginalMenuItemTexts(childItem);
                else
                    if (originalItemTexts->ContainsKey(child))
                        child->Text = originalItemTexts[child];
            }
        }

        void SwitchLanguage(String^ lang)
        {
            RestoreOriginalTexts(this);
            Dictionary<String^, String^>^ dict;
            if (lang == L"en") dict = dictEN;
            else if (lang == L"be") dict = dictBE;
            else dict = dictRU;
            currentLanguage = lang;
            ApplyLanguageToControl(this, dict);

            // Динамическая смена требуемого названия формы
            this->Text = GetText(L"FormTitle");
        }

        void SwitchToRussian(Object^ sender, EventArgs^ e) { SwitchLanguage(L"ru"); }
        void SwitchToEnglish(Object^ sender, EventArgs^ e) { SwitchLanguage(L"en"); }
        void SwitchToBelarusian(Object^ sender, EventArgs^ e) { SwitchLanguage(L"be"); }
        void SetDefaultTheme(Object^ sender, EventArgs^ e) { this->BackColor = SystemColors::Control; }
        void SetBlueTheme(Object^ sender, EventArgs^ e) { this->BackColor = Color::DeepSkyBlue; }
        void SetPinkTheme(Object^ sender, EventArgs^ e) { this->BackColor = Color::HotPink; }

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(MyForm::typeid));
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle1 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle2 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle3 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle4 = (gcnew System::Windows::Forms::DataGridViewCellStyle());
            this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
            this->файToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->menuFileOpen = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->menuFileSave = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->menuFileExit = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->правкаToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->menuEditAddVertex = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->menuEditAddEdge = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->menuEditAddObstacle = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->menuEditDeleteSelected = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->видToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->menuViewBgColor = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->обычнаяТемаToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->яркосToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->яркорозоваяТемаToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->menuViewLanguage = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->русскийToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->русскийToolStripMenuItem1 = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->белорусскийToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->рассчетыToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->menuCalcRun = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->menuCalcSpeed = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->справкаToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->menuHelpAbout = (gcnew System::Windows::Forms::ToolStripMenuItem());
            this->toolStrip1 = (gcnew System::Windows::Forms::ToolStrip());
            this->tsBtnAddVertex = (gcnew System::Windows::Forms::ToolStripButton());
            this->tsBtnAddEdge = (gcnew System::Windows::Forms::ToolStripButton());
            this->tsBtnAddObstacle = (gcnew System::Windows::Forms::ToolStripButton());
            this->tsBtnCalculate = (gcnew System::Windows::Forms::ToolStripButton());
            this->tsBtnClearAll = (gcnew System::Windows::Forms::ToolStripButton());
            this->splitContainer1 = (gcnew System::Windows::Forms::SplitContainer());
            this->groupBoxResults = (gcnew System::Windows::Forms::GroupBox());
            this->btnCalculate = (gcnew System::Windows::Forms::Button());
            this->dgvResults = (gcnew System::Windows::Forms::DataGridView());
            this->colResStart = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colResEnd = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colResPath = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colResLength = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colResTime = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->groupBoxQueries = (gcnew System::Windows::Forms::GroupBox());
            this->dgvQueries = (gcnew System::Windows::Forms::DataGridView());
            this->colQueryStart = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colQueryEnd = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->btnDeleteQuery = (gcnew System::Windows::Forms::Button());
            this->btnAddQuery = (gcnew System::Windows::Forms::Button());
            this->cmbEndVertex = (gcnew System::Windows::Forms::ComboBox());
            this->cmbStartVertex = (gcnew System::Windows::Forms::ComboBox());
            this->label12 = (gcnew System::Windows::Forms::Label());
            this->label11 = (gcnew System::Windows::Forms::Label());
            this->tabControlMain = (gcnew System::Windows::Forms::TabControl());
            this->tabVertices = (gcnew System::Windows::Forms::TabPage());
            this->groupBoxAddVertex = (gcnew System::Windows::Forms::GroupBox());
            this->btnDeleteVertex = (gcnew System::Windows::Forms::Button());
            this->btnAddVertex = (gcnew System::Windows::Forms::Button());
            this->txtVertexY = (gcnew System::Windows::Forms::TextBox());
            this->txtVertexX = (gcnew System::Windows::Forms::TextBox());
            this->label3 = (gcnew System::Windows::Forms::Label());
            this->label2 = (gcnew System::Windows::Forms::Label());
            this->txtVertexName = (gcnew System::Windows::Forms::TextBox());
            this->label1 = (gcnew System::Windows::Forms::Label());
            this->dgvVertices = (gcnew System::Windows::Forms::DataGridView());
            this->colVertexName = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colVertexX = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colVertexY = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->tabEdges = (gcnew System::Windows::Forms::TabPage());
            this->groupBoxAddEdge = (gcnew System::Windows::Forms::GroupBox());
            this->btnDeleteEdge = (gcnew System::Windows::Forms::Button());
            this->btnAddEdge = (gcnew System::Windows::Forms::Button());
            this->txtEdgeDistance = (gcnew System::Windows::Forms::TextBox());
            this->txtEdgeTo = (gcnew System::Windows::Forms::TextBox());
            this->txtEdgeFrom = (gcnew System::Windows::Forms::TextBox());
            this->label6 = (gcnew System::Windows::Forms::Label());
            this->label5 = (gcnew System::Windows::Forms::Label());
            this->label4 = (gcnew System::Windows::Forms::Label());
            this->dgvEdges = (gcnew System::Windows::Forms::DataGridView());
            this->colEdgeFrom = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colEdgeTo = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colEdgeDistance = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->tabObstacles = (gcnew System::Windows::Forms::TabPage());
            this->groupBoxAddObstacle = (gcnew System::Windows::Forms::GroupBox());
            this->btnDeleteObstacle = (gcnew System::Windows::Forms::Button());
            this->btnAddObstacle = (gcnew System::Windows::Forms::Button());
            this->txtObsHeight = (gcnew System::Windows::Forms::TextBox());
            this->txtObsWidth = (gcnew System::Windows::Forms::TextBox());
            this->txtObsY = (gcnew System::Windows::Forms::TextBox());
            this->txtObsX = (gcnew System::Windows::Forms::TextBox());
            this->label10 = (gcnew System::Windows::Forms::Label());
            this->label9 = (gcnew System::Windows::Forms::Label());
            this->label8 = (gcnew System::Windows::Forms::Label());
            this->label7 = (gcnew System::Windows::Forms::Label());
            this->dgvObstacles = (gcnew System::Windows::Forms::DataGridView());
            this->colObstacleX = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colObstacleY = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colObstacleWidth = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->colObstacleHeight = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
            this->canvasPanel = (gcnew System::Windows::Forms::Panel());
            this->menuStrip1->SuspendLayout();
            this->toolStrip1->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->splitContainer1))->BeginInit();
            this->splitContainer1->Panel1->SuspendLayout();
            this->splitContainer1->Panel2->SuspendLayout();
            this->splitContainer1->SuspendLayout();
            this->groupBoxResults->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvResults))->BeginInit();
            this->groupBoxQueries->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvQueries))->BeginInit();
            this->tabControlMain->SuspendLayout();
            this->tabVertices->SuspendLayout();
            this->groupBoxAddVertex->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvVertices))->BeginInit();
            this->tabEdges->SuspendLayout();
            this->groupBoxAddEdge->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEdges))->BeginInit();
            this->tabObstacles->SuspendLayout();
            this->groupBoxAddObstacle->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvObstacles))->BeginInit();
            this->SuspendLayout();
            // 
            // menuStrip1
            // 
            this->menuStrip1->GripMargin = System::Windows::Forms::Padding(2, 2, 0, 2);
            this->menuStrip1->ImageScalingSize = System::Drawing::Size(24, 24);
            this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
                this->файToolStripMenuItem,
                    this->правкаToolStripMenuItem, this->видToolStripMenuItem, this->рассчетыToolStripMenuItem, this->справкаToolStripMenuItem
            });
            this->menuStrip1->Location = System::Drawing::Point(0, 0);
            this->menuStrip1->Name = L"menuStrip1";
            this->menuStrip1->Size = System::Drawing::Size(1300, 33);
            this->menuStrip1->TabIndex = 0;
            this->menuStrip1->Text = L"menuStrip1";
            // 
            // файToolStripMenuItem
            // 
            this->файToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
                this->menuFileOpen,
                    this->menuFileSave, this->menuFileExit
            });
            this->файToolStripMenuItem->Name = L"файToolStripMenuItem";
            this->файToolStripMenuItem->Size = System::Drawing::Size(69, 29);
            this->файToolStripMenuItem->Text = L"Файл";
            // 
            // menuFileOpen
            // 
            this->menuFileOpen->Name = L"menuFileOpen";
            this->menuFileOpen->Size = System::Drawing::Size(200, 34);
            this->menuFileOpen->Text = L"Открыть";
            this->menuFileOpen->Click += gcnew System::EventHandler(this, &MyForm::menuFileOpen_Click);
            // 
            // menuFileSave
            // 
            this->menuFileSave->Name = L"menuFileSave";
            this->menuFileSave->Size = System::Drawing::Size(200, 34);
            this->menuFileSave->Text = L"Сохранить";
            this->menuFileSave->Click += gcnew System::EventHandler(this, &MyForm::menuFileSave_Click);
            // 
            // menuFileExit
            // 
            this->menuFileExit->Name = L"menuFileExit";
            this->menuFileExit->Size = System::Drawing::Size(200, 34);
            this->menuFileExit->Text = L"Выход";
            this->menuFileExit->Click += gcnew System::EventHandler(this, &MyForm::menuFileExit_Click);
            // 
            // правкаToolStripMenuItem
            // 
            this->правкаToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
                this->menuEditAddVertex,
                    this->menuEditAddEdge, this->menuEditAddObstacle, this->menuEditDeleteSelected
            });
            this->правкаToolStripMenuItem->Name = L"правкаToolStripMenuItem";
            this->правкаToolStripMenuItem->Size = System::Drawing::Size(89, 29);
            this->правкаToolStripMenuItem->Text = L"Правка";
            // 
            // menuEditAddVertex
            // 
            this->menuEditAddVertex->Name = L"menuEditAddVertex";
            this->menuEditAddVertex->Size = System::Drawing::Size(297, 34);
            this->menuEditAddVertex->Text = L"Добавить здание";
            this->menuEditAddVertex->Click += gcnew System::EventHandler(this, &MyForm::menuEditAddVertex_Click);
            // 
            // menuEditAddEdge
            // 
            this->menuEditAddEdge->Name = L"menuEditAddEdge";
            this->menuEditAddEdge->Size = System::Drawing::Size(297, 34);
            this->menuEditAddEdge->Text = L"Добавить дорогу";
            this->menuEditAddEdge->Click += gcnew System::EventHandler(this, &MyForm::menuEditAddEdge_Click);
            // 
            // menuEditAddObstacle
            // 
            this->menuEditAddObstacle->Name = L"menuEditAddObstacle";
            this->menuEditAddObstacle->Size = System::Drawing::Size(297, 34);
            this->menuEditAddObstacle->Text = L"Добавить препятствие";
            this->menuEditAddObstacle->Click += gcnew System::EventHandler(this, &MyForm::menuEditAddObstacle_Click);
            // 
            // menuEditDeleteSelected
            // 
            this->menuEditDeleteSelected->Name = L"menuEditDeleteSelected";
            this->menuEditDeleteSelected->Size = System::Drawing::Size(297, 34);
            this->menuEditDeleteSelected->Text = L"Очистить все";
            this->menuEditDeleteSelected->Click += gcnew System::EventHandler(this, &MyForm::menuEditDeleteSelected_Click);
            // 
            // видToolStripMenuItem
            // 
            this->видToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
                this->menuViewBgColor,
                    this->menuViewLanguage
            });
            this->видToolStripMenuItem->Name = L"видToolStripMenuItem";
            this->видToolStripMenuItem->Size = System::Drawing::Size(58, 29);
            this->видToolStripMenuItem->Text = L"Вид";
            // 
            // menuViewBgColor
            // 
            this->menuViewBgColor->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
                this->обычнаяТемаToolStripMenuItem,
                    this->яркосToolStripMenuItem, this->яркорозоваяТемаToolStripMenuItem
            });
            this->menuViewBgColor->Name = L"menuViewBgColor";
            this->menuViewBgColor->Size = System::Drawing::Size(237, 34);
            this->menuViewBgColor->Text = L"Изменить цвет";
            // 
            // обычнаяТемаToolStripMenuItem
            // 
            this->обычнаяТемаToolStripMenuItem->Name = L"обычнаяТемаToolStripMenuItem";
            this->обычнаяТемаToolStripMenuItem->Size = System::Drawing::Size(275, 34);
            this->обычнаяТемаToolStripMenuItem->Text = L"Обычная тема";
            // 
            // яркосToolStripMenuItem
            // 
            this->яркосToolStripMenuItem->Name = L"яркосToolStripMenuItem";
            this->яркосToolStripMenuItem->Size = System::Drawing::Size(275, 34);
            this->яркосToolStripMenuItem->Text = L"Ярко-синяя тема";
            // 
            // яркорозоваяТемаToolStripMenuItem
            // 
            this->яркорозоваяТемаToolStripMenuItem->Name = L"яркорозоваяТемаToolStripMenuItem";
            this->яркорозоваяТемаToolStripMenuItem->Size = System::Drawing::Size(275, 34);
            this->яркорозоваяТемаToolStripMenuItem->Text = L"Ярко-розовая тема";
            // 
            // menuViewLanguage
            // 
            this->menuViewLanguage->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
                this->русскийToolStripMenuItem,
                    this->русскийToolStripMenuItem1, this->белорусскийToolStripMenuItem
            });
            this->menuViewLanguage->Name = L"menuViewLanguage";
            this->menuViewLanguage->Size = System::Drawing::Size(237, 34);
            this->menuViewLanguage->Text = L"Изменить язык";
            // 
            // русскийToolStripMenuItem
            // 
            this->русскийToolStripMenuItem->Name = L"русскийToolStripMenuItem";
            this->русскийToolStripMenuItem->Size = System::Drawing::Size(218, 34);
            this->русскийToolStripMenuItem->Text = L"Английский";
            // 
            // русскийToolStripMenuItem1
            // 
            this->русскийToolStripMenuItem1->Name = L"русскийToolStripMenuItem1";
            this->русскийToolStripMenuItem1->Size = System::Drawing::Size(218, 34);
            this->русскийToolStripMenuItem1->Text = L"Русский";
            // 
            // белорусскийToolStripMenuItem
            // 
            this->белорусскийToolStripMenuItem->Name = L"белорусскийToolStripMenuItem";
            this->белорусскийToolStripMenuItem->Size = System::Drawing::Size(218, 34);
            this->белорусскийToolStripMenuItem->Text = L"Белорусский";
            // 
            // рассчетыToolStripMenuItem
            // 
            this->рассчетыToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
                this->menuCalcRun,
                    this->menuCalcSpeed
            });
            this->рассчетыToolStripMenuItem->Name = L"рассчетыToolStripMenuItem";
            this->рассчетыToolStripMenuItem->Size = System::Drawing::Size(102, 29);
            this->рассчетыToolStripMenuItem->Text = L"Рассчеты";
            // 
            // menuCalcRun
            // 
            this->menuCalcRun->Name = L"menuCalcRun";
            this->menuCalcRun->Size = System::Drawing::Size(281, 34);
            this->menuCalcRun->Text = L"Рассчитать значения";
            this->menuCalcRun->Click += gcnew System::EventHandler(this, &MyForm::menuCalcRun_Click);
            // 
            // menuCalcSpeed
            // 
            this->menuCalcSpeed->Name = L"menuCalcSpeed";
            this->menuCalcSpeed->Size = System::Drawing::Size(281, 34);
            this->menuCalcSpeed->Text = L"Настройка скорости";
            // 
            // справкаToolStripMenuItem
            // 
            this->справкаToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->menuHelpAbout });
            this->справкаToolStripMenuItem->Name = L"справкаToolStripMenuItem";
            this->справкаToolStripMenuItem->Size = System::Drawing::Size(97, 29);
            this->справкаToolStripMenuItem->Text = L"Справка";
            // 
            // menuHelpAbout
            // 
            this->menuHelpAbout->Name = L"menuHelpAbout";
            this->menuHelpAbout->Size = System::Drawing::Size(227, 34);
            this->menuHelpAbout->Text = L"О программе";
            this->menuHelpAbout->Click += gcnew System::EventHandler(this, &MyForm::menuHelpAbout_Click);
            // 
            // toolStrip1
            // 
            this->toolStrip1->ImageScalingSize = System::Drawing::Size(24, 24);
            this->toolStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
                this->tsBtnAddVertex, this->tsBtnAddEdge,
                    this->tsBtnAddObstacle, this->tsBtnCalculate, this->tsBtnClearAll
            });
            this->toolStrip1->Location = System::Drawing::Point(0, 33);
            this->toolStrip1->Name = L"toolStrip1";
            this->toolStrip1->Size = System::Drawing::Size(1300, 34);
            this->toolStrip1->TabIndex = 1;
            this->toolStrip1->Text = L"toolStrip1";
            // 
            // tsBtnAddVertex
            // 
            this->tsBtnAddVertex->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
            this->tsBtnAddVertex->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"tsBtnAddVertex.Image")));
            this->tsBtnAddVertex->ImageTransparentColor = System::Drawing::Color::Magenta;
            this->tsBtnAddVertex->Name = L"tsBtnAddVertex";
            this->tsBtnAddVertex->Size = System::Drawing::Size(155, 29);
            this->tsBtnAddVertex->Text = L"Добавить здание";
            this->tsBtnAddVertex->Click += gcnew System::EventHandler(this, &MyForm::tsBtnAddVertex_Click);
            // 
            // tsBtnAddEdge
            // 
            this->tsBtnAddEdge->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
            this->tsBtnAddEdge->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"tsBtnAddEdge.Image")));
            this->tsBtnAddEdge->ImageTransparentColor = System::Drawing::Color::Magenta;
            this->tsBtnAddEdge->Name = L"tsBtnAddEdge";
            this->tsBtnAddEdge->Size = System::Drawing::Size(158, 29);
            this->tsBtnAddEdge->Text = L"Добавить дорогу";
            this->tsBtnAddEdge->Click += gcnew System::EventHandler(this, &MyForm::tsBtnAddEdge_Click);
            // 
            // tsBtnAddObstacle
            // 
            this->tsBtnAddObstacle->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
            this->tsBtnAddObstacle->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"tsBtnAddObstacle.Image")));
            this->tsBtnAddObstacle->ImageTransparentColor = System::Drawing::Color::Magenta;
            this->tsBtnAddObstacle->Name = L"tsBtnAddObstacle";
            this->tsBtnAddObstacle->Size = System::Drawing::Size(199, 29);
            this->tsBtnAddObstacle->Text = L"Добавить препятствие";
            this->tsBtnAddObstacle->Click += gcnew System::EventHandler(this, &MyForm::tsBtnAddObstacle_Click);
            // 
            // tsBtnCalculate
            // 
            this->tsBtnCalculate->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
            this->tsBtnCalculate->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"tsBtnCalculate.Image")));
            this->tsBtnCalculate->ImageTransparentColor = System::Drawing::Color::Magenta;
            this->tsBtnCalculate->Name = L"tsBtnCalculate";
            this->tsBtnCalculate->Size = System::Drawing::Size(103, 29);
            this->tsBtnCalculate->Text = L"Рассчитать";
            this->tsBtnCalculate->Click += gcnew System::EventHandler(this, &MyForm::tsBtnCalculate_Click);
            // 
            // tsBtnClearAll
            // 
            this->tsBtnClearAll->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
            this->tsBtnClearAll->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"tsBtnClearAll.Image")));
            this->tsBtnClearAll->ImageTransparentColor = System::Drawing::Color::Magenta;
            this->tsBtnClearAll->Name = L"tsBtnClearAll";
            this->tsBtnClearAll->Size = System::Drawing::Size(123, 29);
            this->tsBtnClearAll->Text = L"Очистить все";
            this->tsBtnClearAll->Click += gcnew System::EventHandler(this, &MyForm::tsBtnClearAll_Click);
            // 
            // splitContainer1
            // 
            this->splitContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
            this->splitContainer1->Location = System::Drawing::Point(0, 67);
            this->splitContainer1->Name = L"splitContainer1";
            // 
            // splitContainer1.Panel1
            // 
            this->splitContainer1->Panel1->Controls->Add(this->groupBoxResults);
            this->splitContainer1->Panel1->Controls->Add(this->groupBoxQueries);
            this->splitContainer1->Panel1->Controls->Add(this->tabControlMain);
            // 
            // splitContainer1.Panel2
            // 
            this->splitContainer1->Panel2->Controls->Add(this->canvasPanel);
            this->splitContainer1->Size = System::Drawing::Size(1300, 935);
            this->splitContainer1->SplitterDistance = 560;
            this->splitContainer1->TabIndex = 2;
            // 
            // groupBoxResults
            // 
            this->groupBoxResults->Controls->Add(this->btnCalculate);
            this->groupBoxResults->Controls->Add(this->dgvResults);
            this->groupBoxResults->Location = System::Drawing::Point(10, 681);
            this->groupBoxResults->Name = L"groupBoxResults";
            this->groupBoxResults->Padding = System::Windows::Forms::Padding(15);
            this->groupBoxResults->Size = System::Drawing::Size(530, 251);
            this->groupBoxResults->TabIndex = 2;
            this->groupBoxResults->TabStop = false;
            this->groupBoxResults->Text = L"Результаты расчёта";
            // 
            // btnCalculate
            // 
            this->btnCalculate->Location = System::Drawing::Point(114, 193);
            this->btnCalculate->Name = L"btnCalculate";
            this->btnCalculate->Size = System::Drawing::Size(280, 40);
            this->btnCalculate->TabIndex = 1;
            this->btnCalculate->Text = L"Рассчитать";
            this->btnCalculate->UseVisualStyleBackColor = true;
            this->btnCalculate->Click += gcnew System::EventHandler(this, &MyForm::btnCalculate_Click);
            // 
            // dgvResults
            // 
            this->dgvResults->AllowUserToAddRows = false;
            this->dgvResults->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
            this->dgvResults->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->dgvResults->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(5) {
                this->colResStart,
                    this->colResEnd, this->colResPath, this->colResLength, this->colResTime
            });
            this->dgvResults->Location = System::Drawing::Point(15, 25);
            this->dgvResults->Name = L"dgvResults";
            this->dgvResults->ReadOnly = true;
            this->dgvResults->RowHeadersWidth = 62;
            this->dgvResults->RowTemplate->Height = 28;
            this->dgvResults->Size = System::Drawing::Size(500, 152);
            this->dgvResults->TabIndex = 0;
            // 
            // colResStart
            // 
            this->colResStart->HeaderText = L"Начало";
            this->colResStart->MinimumWidth = 8;
            this->colResStart->Name = L"colResStart";
            this->colResStart->ReadOnly = true;
            this->colResStart->Width = 103;
            // 
            // colResEnd
            // 
            this->colResEnd->HeaderText = L"Конец";
            this->colResEnd->MinimumWidth = 8;
            this->colResEnd->Name = L"colResEnd";
            this->colResEnd->ReadOnly = true;
            this->colResEnd->Width = 91;
            // 
            // colResPath
            // 
            this->colResPath->HeaderText = L"Путь";
            this->colResPath->MinimumWidth = 8;
            this->colResPath->Name = L"colResPath";
            this->colResPath->ReadOnly = true;
            this->colResPath->Width = 82;
            // 
            // colResLength
            // 
            this->colResLength->HeaderText = L"Длина";
            this->colResLength->MinimumWidth = 8;
            this->colResLength->Name = L"colResLength";
            this->colResLength->ReadOnly = true;
            this->colResLength->Width = 94;
            // 
            // colResTime
            // 
            this->colResTime->HeaderText = L"Время";
            this->colResTime->MinimumWidth = 8;
            this->colResTime->Name = L"colResTime";
            this->colResTime->ReadOnly = true;
            this->colResTime->Width = 94;
            // 
            // groupBoxQueries
            // 
            this->groupBoxQueries->Controls->Add(this->dgvQueries);
            this->groupBoxQueries->Controls->Add(this->btnDeleteQuery);
            this->groupBoxQueries->Controls->Add(this->btnAddQuery);
            this->groupBoxQueries->Controls->Add(this->cmbEndVertex);
            this->groupBoxQueries->Controls->Add(this->cmbStartVertex);
            this->groupBoxQueries->Controls->Add(this->label12);
            this->groupBoxQueries->Controls->Add(this->label11);
            this->groupBoxQueries->Location = System::Drawing::Point(10, 400);
            this->groupBoxQueries->Name = L"groupBoxQueries";
            this->groupBoxQueries->Padding = System::Windows::Forms::Padding(15);
            this->groupBoxQueries->Size = System::Drawing::Size(530, 275);
            this->groupBoxQueries->TabIndex = 1;
            this->groupBoxQueries->TabStop = false;
            this->groupBoxQueries->Text = L"Запрос на расчёт";
            // 
            // dgvQueries
            // 
            this->dgvQueries->AllowUserToAddRows = false;
            this->dgvQueries->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
            this->dgvQueries->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->dgvQueries->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(2) {
                this->colQueryStart,
                    this->colQueryEnd
            });
            this->dgvQueries->Location = System::Drawing::Point(15, 145);
            this->dgvQueries->Name = L"dgvQueries";
            this->dgvQueries->RowHeadersWidth = 62;
            this->dgvQueries->RowTemplate->Height = 28;
            this->dgvQueries->Size = System::Drawing::Size(500, 112);
            this->dgvQueries->TabIndex = 6;
            // 
            // colQueryStart
            // 
            this->colQueryStart->HeaderText = L"Начало";
            this->colQueryStart->MinimumWidth = 8;
            this->colQueryStart->Name = L"colQueryStart";
            this->colQueryStart->Width = 103;
            // 
            // colQueryEnd
            // 
            this->colQueryEnd->HeaderText = L"Конец";
            this->colQueryEnd->MinimumWidth = 8;
            this->colQueryEnd->Name = L"colQueryEnd";
            this->colQueryEnd->Width = 91;
            // 
            // btnDeleteQuery
            // 
            this->btnDeleteQuery->Location = System::Drawing::Point(260, 105);
            this->btnDeleteQuery->Name = L"btnDeleteQuery";
            this->btnDeleteQuery->Size = System::Drawing::Size(153, 30);
            this->btnDeleteQuery->TabIndex = 5;
            this->btnDeleteQuery->Text = L"Удалить запрос";
            this->btnDeleteQuery->UseVisualStyleBackColor = true;
            this->btnDeleteQuery->Click += gcnew System::EventHandler(this, &MyForm::btnDeleteQuery_Click);
            // 
            // btnAddQuery
            // 
            this->btnAddQuery->Location = System::Drawing::Point(100, 105);
            this->btnAddQuery->Name = L"btnAddQuery";
            this->btnAddQuery->Size = System::Drawing::Size(150, 30);
            this->btnAddQuery->TabIndex = 4;
            this->btnAddQuery->Text = L"Добавить запрос";
            this->btnAddQuery->UseVisualStyleBackColor = true;
            this->btnAddQuery->Click += gcnew System::EventHandler(this, &MyForm::btnAddQuery_Click);
            // 
            // cmbEndVertex
            // 
            this->cmbEndVertex->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbEndVertex->FormattingEnabled = true;
            this->cmbEndVertex->Location = System::Drawing::Point(200, 62);
            this->cmbEndVertex->Name = L"cmbEndVertex";
            this->cmbEndVertex->Size = System::Drawing::Size(150, 28);
            this->cmbEndVertex->TabIndex = 3;
            // 
            // cmbStartVertex
            // 
            this->cmbStartVertex->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->cmbStartVertex->FormattingEnabled = true;
            this->cmbStartVertex->Location = System::Drawing::Point(200, 22);
            this->cmbStartVertex->Name = L"cmbStartVertex";
            this->cmbStartVertex->Size = System::Drawing::Size(150, 28);
            this->cmbStartVertex->TabIndex = 2;
            // 
            // label12
            // 
            this->label12->AutoSize = true;
            this->label12->Location = System::Drawing::Point(15, 65);
            this->label12->Name = L"label12";
            this->label12->Size = System::Drawing::Size(145, 20);
            this->label12->TabIndex = 1;
            this->label12->Text = L"Конечное здание:";
            // 
            // label11
            // 
            this->label11->AutoSize = true;
            this->label11->Location = System::Drawing::Point(15, 25);
            this->label11->Name = L"label11";
            this->label11->Size = System::Drawing::Size(157, 20);
            this->label11->TabIndex = 0;
            this->label11->Text = L"Начальное здание:";
            // 
            // tabControlMain
            // 
            this->tabControlMain->Controls->Add(this->tabVertices);
            this->tabControlMain->Controls->Add(this->tabEdges);
            this->tabControlMain->Controls->Add(this->tabObstacles);
            this->tabControlMain->Location = System::Drawing::Point(10, 10);
            this->tabControlMain->Name = L"tabControlMain";
            this->tabControlMain->SelectedIndex = 0;
            this->tabControlMain->Size = System::Drawing::Size(530, 380);
            this->tabControlMain->TabIndex = 0;
            // 
            // tabVertices
            // 
            this->tabVertices->Controls->Add(this->groupBoxAddVertex);
            this->tabVertices->Controls->Add(this->dgvVertices);
            this->tabVertices->Location = System::Drawing::Point(4, 29);
            this->tabVertices->Name = L"tabVertices";
            this->tabVertices->Padding = System::Windows::Forms::Padding(3);
            this->tabVertices->Size = System::Drawing::Size(522, 347);
            this->tabVertices->TabIndex = 0;
            this->tabVertices->Text = L"Здания";
            this->tabVertices->UseVisualStyleBackColor = true;
            // 
            // groupBoxAddVertex
            // 
            this->groupBoxAddVertex->Controls->Add(this->btnDeleteVertex);
            this->groupBoxAddVertex->Controls->Add(this->btnAddVertex);
            this->groupBoxAddVertex->Controls->Add(this->txtVertexY);
            this->groupBoxAddVertex->Controls->Add(this->txtVertexX);
            this->groupBoxAddVertex->Controls->Add(this->label3);
            this->groupBoxAddVertex->Controls->Add(this->label2);
            this->groupBoxAddVertex->Controls->Add(this->txtVertexName);
            this->groupBoxAddVertex->Controls->Add(this->label1);
            this->groupBoxAddVertex->Location = System::Drawing::Point(10, 200);
            this->groupBoxAddVertex->Name = L"groupBoxAddVertex";
            this->groupBoxAddVertex->Padding = System::Windows::Forms::Padding(15);
            this->groupBoxAddVertex->Size = System::Drawing::Size(500, 140);
            this->groupBoxAddVertex->TabIndex = 1;
            this->groupBoxAddVertex->TabStop = false;
            this->groupBoxAddVertex->Text = L"Добавление здания";
            // 
            // btnDeleteVertex
            // 
            this->btnDeleteVertex->Location = System::Drawing::Point(260, 100);
            this->btnDeleteVertex->Name = L"btnDeleteVertex";
            this->btnDeleteVertex->Size = System::Drawing::Size(140, 30);
            this->btnDeleteVertex->TabIndex = 7;
            this->btnDeleteVertex->Text = L"Удалить выбранное";
            this->btnDeleteVertex->UseVisualStyleBackColor = true;
            this->btnDeleteVertex->Click += gcnew System::EventHandler(this, &MyForm::btnDeleteVertex_Click);
            // 
            // btnAddVertex
            // 
            this->btnAddVertex->Location = System::Drawing::Point(100, 100);
            this->btnAddVertex->Name = L"btnAddVertex";
            this->btnAddVertex->Size = System::Drawing::Size(140, 30);
            this->btnAddVertex->TabIndex = 6;
            this->btnAddVertex->Text = L"Добавить";
            this->btnAddVertex->UseVisualStyleBackColor = true;
            this->btnAddVertex->Click += gcnew System::EventHandler(this, &MyForm::btnAddVertex_Click);
            // 
            // txtVertexY
            // 
            this->txtVertexY->Location = System::Drawing::Point(200, 65);
            this->txtVertexY->Name = L"txtVertexY";
            this->txtVertexY->Size = System::Drawing::Size(80, 26);
            this->txtVertexY->TabIndex = 5;
            // 
            // txtVertexX
            // 
            this->txtVertexX->Location = System::Drawing::Point(80, 65);
            this->txtVertexX->Name = L"txtVertexX";
            this->txtVertexX->Size = System::Drawing::Size(80, 26);
            this->txtVertexX->TabIndex = 4;
            // 
            // label3
            // 
            this->label3->AutoSize = true;
            this->label3->Location = System::Drawing::Point(175, 70);
            this->label3->Name = L"label3";
            this->label3->Size = System::Drawing::Size(20, 20);
            this->label3->TabIndex = 3;
            this->label3->Text = L"Y";
            // 
            // label2
            // 
            this->label2->AutoSize = true;
            this->label2->Location = System::Drawing::Point(55, 70);
            this->label2->Name = L"label2";
            this->label2->Size = System::Drawing::Size(20, 20);
            this->label2->TabIndex = 2;
            this->label2->Text = L"X";
            // 
            // txtVertexName
            // 
            this->txtVertexName->Location = System::Drawing::Point(120, 25);
            this->txtVertexName->Name = L"txtVertexName";
            this->txtVertexName->Size = System::Drawing::Size(220, 26);
            this->txtVertexName->TabIndex = 1;
            // 
            // label1
            // 
            this->label1->AutoSize = true;
            this->label1->Location = System::Drawing::Point(15, 30);
            this->label1->Name = L"label1";
            this->label1->Size = System::Drawing::Size(83, 20);
            this->label1->TabIndex = 0;
            this->label1->Text = L"Название";
            // 
            // dgvVertices
            // 
            this->dgvVertices->AllowUserToAddRows = false;
            this->dgvVertices->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
            dataGridViewCellStyle1->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
            dataGridViewCellStyle1->BackColor = System::Drawing::SystemColors::Control;
            dataGridViewCellStyle1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            dataGridViewCellStyle1->ForeColor = System::Drawing::SystemColors::WindowText;
            dataGridViewCellStyle1->SelectionBackColor = System::Drawing::SystemColors::Highlight;
            dataGridViewCellStyle1->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
            dataGridViewCellStyle1->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
            this->dgvVertices->ColumnHeadersDefaultCellStyle = dataGridViewCellStyle1;
            this->dgvVertices->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->dgvVertices->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(3) {
                this->colVertexName,
                    this->colVertexX, this->colVertexY
            });
            dataGridViewCellStyle2->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
            dataGridViewCellStyle2->BackColor = System::Drawing::SystemColors::Window;
            dataGridViewCellStyle2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            dataGridViewCellStyle2->ForeColor = System::Drawing::SystemColors::ControlText;
            dataGridViewCellStyle2->SelectionBackColor = System::Drawing::SystemColors::Highlight;
            dataGridViewCellStyle2->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
            dataGridViewCellStyle2->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
            this->dgvVertices->DefaultCellStyle = dataGridViewCellStyle2;
            this->dgvVertices->Location = System::Drawing::Point(10, 10);
            this->dgvVertices->Name = L"dgvVertices";
            this->dgvVertices->RowHeadersWidth = 62;
            this->dgvVertices->RowTemplate->Height = 28;
            this->dgvVertices->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dgvVertices->Size = System::Drawing::Size(500, 180);
            this->dgvVertices->TabIndex = 0;
            // 
            // colVertexName
            // 
            this->colVertexName->HeaderText = L"Название";
            this->colVertexName->MinimumWidth = 8;
            this->colVertexName->Name = L"colVertexName";
            this->colVertexName->Width = 119;
            // 
            // colVertexX
            // 
            this->colVertexX->HeaderText = L"X";
            this->colVertexX->MinimumWidth = 8;
            this->colVertexX->Name = L"colVertexX";
            this->colVertexX->Width = 56;
            // 
            // colVertexY
            // 
            this->colVertexY->HeaderText = L"Y";
            this->colVertexY->MinimumWidth = 8;
            this->colVertexY->Name = L"colVertexY";
            this->colVertexY->Width = 56;
            // 
            // tabEdges
            // 
            this->tabEdges->Controls->Add(this->groupBoxAddEdge);
            this->tabEdges->Controls->Add(this->dgvEdges);
            this->tabEdges->Location = System::Drawing::Point(4, 29);
            this->tabEdges->Name = L"tabEdges";
            this->tabEdges->Padding = System::Windows::Forms::Padding(3);
            this->tabEdges->Size = System::Drawing::Size(522, 347);
            this->tabEdges->TabIndex = 1;
            this->tabEdges->Text = L"Дороги";
            this->tabEdges->UseVisualStyleBackColor = true;
            // 
            // groupBoxAddEdge
            // 
            this->groupBoxAddEdge->Controls->Add(this->btnDeleteEdge);
            this->groupBoxAddEdge->Controls->Add(this->btnAddEdge);
            this->groupBoxAddEdge->Controls->Add(this->txtEdgeDistance);
            this->groupBoxAddEdge->Controls->Add(this->txtEdgeTo);
            this->groupBoxAddEdge->Controls->Add(this->txtEdgeFrom);
            this->groupBoxAddEdge->Controls->Add(this->label6);
            this->groupBoxAddEdge->Controls->Add(this->label5);
            this->groupBoxAddEdge->Controls->Add(this->label4);
            this->groupBoxAddEdge->Location = System::Drawing::Point(10, 200);
            this->groupBoxAddEdge->Name = L"groupBoxAddEdge";
            this->groupBoxAddEdge->Padding = System::Windows::Forms::Padding(15);
            this->groupBoxAddEdge->Size = System::Drawing::Size(500, 140);
            this->groupBoxAddEdge->TabIndex = 1;
            this->groupBoxAddEdge->TabStop = false;
            this->groupBoxAddEdge->Text = L"Добавление дороги";
            // 
            // btnDeleteEdge
            // 
            this->btnDeleteEdge->Location = System::Drawing::Point(260, 100);
            this->btnDeleteEdge->Name = L"btnDeleteEdge";
            this->btnDeleteEdge->Size = System::Drawing::Size(140, 30);
            this->btnDeleteEdge->TabIndex = 7;
            this->btnDeleteEdge->Text = L"Удалить выбранное";
            this->btnDeleteEdge->UseVisualStyleBackColor = true;
            this->btnDeleteEdge->Click += gcnew System::EventHandler(this, &MyForm::btnDeleteEdge_Click);
            // 
            // btnAddEdge
            // 
            this->btnAddEdge->Location = System::Drawing::Point(100, 100);
            this->btnAddEdge->Name = L"btnAddEdge";
            this->btnAddEdge->Size = System::Drawing::Size(140, 30);
            this->btnAddEdge->TabIndex = 6;
            this->btnAddEdge->Text = L"Добавить";
            this->btnAddEdge->UseVisualStyleBackColor = true;
            this->btnAddEdge->Click += gcnew System::EventHandler(this, &MyForm::btnAddEdge_Click);
            // 
            // txtEdgeDistance
            // 
            this->txtEdgeDistance->Location = System::Drawing::Point(370, 65);
            this->txtEdgeDistance->Name = L"txtEdgeDistance";
            this->txtEdgeDistance->Size = System::Drawing::Size(90, 26);
            this->txtEdgeDistance->TabIndex = 5;
            // 
            // txtEdgeTo
            // 
            this->txtEdgeTo->Location = System::Drawing::Point(140, 65);
            this->txtEdgeTo->Name = L"txtEdgeTo";
            this->txtEdgeTo->Size = System::Drawing::Size(100, 26);
            this->txtEdgeTo->TabIndex = 4;
            // 
            // txtEdgeFrom
            // 
            this->txtEdgeFrom->Location = System::Drawing::Point(120, 25);
            this->txtEdgeFrom->Name = L"txtEdgeFrom";
            this->txtEdgeFrom->Size = System::Drawing::Size(220, 26);
            this->txtEdgeFrom->TabIndex = 3;
            // 
            // label6
            // 
            this->label6->AutoSize = true;
            this->label6->Location = System::Drawing::Point(260, 70);
            this->label6->Name = L"label6";
            this->label6->Size = System::Drawing::Size(98, 20);
            this->label6->TabIndex = 2;
            this->label6->Text = L"Расстояние";
            // 
            // label5
            // 
            this->label5->AutoSize = true;
            this->label5->Location = System::Drawing::Point(15, 70);
            this->label5->Name = L"label5";
            this->label5->Size = System::Drawing::Size(55, 20);
            this->label5->TabIndex = 1;
            this->label5->Text = L"Конец";
            // 
            // label4
            // 
            this->label4->AutoSize = true;
            this->label4->Location = System::Drawing::Point(15, 30);
            this->label4->Name = L"label4";
            this->label4->Size = System::Drawing::Size(67, 20);
            this->label4->TabIndex = 0;
            this->label4->Text = L"Начало";
            // 
            // dgvEdges
            // 
            this->dgvEdges->AllowUserToAddRows = false;
            this->dgvEdges->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
            dataGridViewCellStyle3->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
            dataGridViewCellStyle3->BackColor = System::Drawing::SystemColors::Control;
            dataGridViewCellStyle3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            dataGridViewCellStyle3->ForeColor = System::Drawing::SystemColors::WindowText;
            dataGridViewCellStyle3->SelectionBackColor = System::Drawing::SystemColors::Highlight;
            dataGridViewCellStyle3->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
            dataGridViewCellStyle3->WrapMode = System::Windows::Forms::DataGridViewTriState::True;
            this->dgvEdges->ColumnHeadersDefaultCellStyle = dataGridViewCellStyle3;
            this->dgvEdges->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->dgvEdges->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(3) {
                this->colEdgeFrom,
                    this->colEdgeTo, this->colEdgeDistance
            });
            dataGridViewCellStyle4->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
            dataGridViewCellStyle4->BackColor = System::Drawing::SystemColors::Window;
            dataGridViewCellStyle4->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
                static_cast<System::Byte>(204)));
            dataGridViewCellStyle4->ForeColor = System::Drawing::SystemColors::ControlText;
            dataGridViewCellStyle4->SelectionBackColor = System::Drawing::SystemColors::Highlight;
            dataGridViewCellStyle4->SelectionForeColor = System::Drawing::SystemColors::HighlightText;
            dataGridViewCellStyle4->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
            this->dgvEdges->DefaultCellStyle = dataGridViewCellStyle4;
            this->dgvEdges->Location = System::Drawing::Point(10, 10);
            this->dgvEdges->Name = L"dgvEdges";
            this->dgvEdges->RowHeadersWidth = 62;
            this->dgvEdges->RowTemplate->Height = 28;
            this->dgvEdges->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dgvEdges->Size = System::Drawing::Size(500, 180);
            this->dgvEdges->TabIndex = 0;
            // 
            // colEdgeFrom
            // 
            this->colEdgeFrom->HeaderText = L"Откуда";
            this->colEdgeFrom->MinimumWidth = 8;
            this->colEdgeFrom->Name = L"colEdgeFrom";
            this->colEdgeFrom->Width = 101;
            // 
            // colEdgeTo
            // 
            this->colEdgeTo->HeaderText = L"Куда";
            this->colEdgeTo->MinimumWidth = 8;
            this->colEdgeTo->Name = L"colEdgeTo";
            this->colEdgeTo->Width = 82;
            // 
            // colEdgeDistance
            // 
            this->colEdgeDistance->HeaderText = L"Расстояние";
            this->colEdgeDistance->MinimumWidth = 8;
            this->colEdgeDistance->Name = L"colEdgeDistance";
            this->colEdgeDistance->Width = 134;
            // 
            // tabObstacles
            // 
            this->tabObstacles->Controls->Add(this->groupBoxAddObstacle);
            this->tabObstacles->Controls->Add(this->dgvObstacles);
            this->tabObstacles->Location = System::Drawing::Point(4, 29);
            this->tabObstacles->Name = L"tabObstacles";
            this->tabObstacles->Padding = System::Windows::Forms::Padding(3);
            this->tabObstacles->Size = System::Drawing::Size(522, 347);
            this->tabObstacles->TabIndex = 2;
            this->tabObstacles->Text = L"Препятствие";
            this->tabObstacles->UseVisualStyleBackColor = true;
            // 
            // groupBoxAddObstacle
            // 
            this->groupBoxAddObstacle->Controls->Add(this->btnDeleteObstacle);
            this->groupBoxAddObstacle->Controls->Add(this->btnAddObstacle);
            this->groupBoxAddObstacle->Controls->Add(this->txtObsHeight);
            this->groupBoxAddObstacle->Controls->Add(this->txtObsWidth);
            this->groupBoxAddObstacle->Controls->Add(this->txtObsY);
            this->groupBoxAddObstacle->Controls->Add(this->txtObsX);
            this->groupBoxAddObstacle->Controls->Add(this->label10);
            this->groupBoxAddObstacle->Controls->Add(this->label9);
            this->groupBoxAddObstacle->Controls->Add(this->label8);
            this->groupBoxAddObstacle->Controls->Add(this->label7);
            this->groupBoxAddObstacle->Location = System::Drawing::Point(10, 200);
            this->groupBoxAddObstacle->Name = L"groupBoxAddObstacle";
            this->groupBoxAddObstacle->Padding = System::Windows::Forms::Padding(15);
            this->groupBoxAddObstacle->Size = System::Drawing::Size(500, 140);
            this->groupBoxAddObstacle->TabIndex = 1;
            this->groupBoxAddObstacle->TabStop = false;
            this->groupBoxAddObstacle->Text = L"Добавление препятствия";
            // 
            // btnDeleteObstacle
            // 
            this->btnDeleteObstacle->Location = System::Drawing::Point(260, 100);
            this->btnDeleteObstacle->Name = L"btnDeleteObstacle";
            this->btnDeleteObstacle->Size = System::Drawing::Size(140, 30);
            this->btnDeleteObstacle->TabIndex = 9;
            this->btnDeleteObstacle->Text = L"Удалить выбранное";
            this->btnDeleteObstacle->UseVisualStyleBackColor = true;
            this->btnDeleteObstacle->Click += gcnew System::EventHandler(this, &MyForm::btnDeleteObstacle_Click);
            // 
            // btnAddObstacle
            // 
            this->btnAddObstacle->Location = System::Drawing::Point(100, 100);
            this->btnAddObstacle->Name = L"btnAddObstacle";
            this->btnAddObstacle->Size = System::Drawing::Size(140, 30);
            this->btnAddObstacle->TabIndex = 8;
            this->btnAddObstacle->Text = L"Добавить";
            this->btnAddObstacle->UseVisualStyleBackColor = true;
            this->btnAddObstacle->Click += gcnew System::EventHandler(this, &MyForm::btnAddObstacle_Click);
            // 
            // txtObsHeight
            // 
            this->txtObsHeight->Location = System::Drawing::Point(370, 65);
            this->txtObsHeight->Name = L"txtObsHeight";
            this->txtObsHeight->Size = System::Drawing::Size(80, 26);
            this->txtObsHeight->TabIndex = 7;
            // 
            // txtObsWidth
            // 
            this->txtObsWidth->Location = System::Drawing::Point(140, 65);
            this->txtObsWidth->Name = L"txtObsWidth";
            this->txtObsWidth->Size = System::Drawing::Size(100, 26);
            this->txtObsWidth->TabIndex = 6;
            // 
            // txtObsY
            // 
            this->txtObsY->Location = System::Drawing::Point(280, 25);
            this->txtObsY->Name = L"txtObsY";
            this->txtObsY->Size = System::Drawing::Size(80, 26);
            this->txtObsY->TabIndex = 5;
            // 
            // txtObsX
            // 
            this->txtObsX->Location = System::Drawing::Point(100, 25);
            this->txtObsX->Name = L"txtObsX";
            this->txtObsX->Size = System::Drawing::Size(80, 26);
            this->txtObsX->TabIndex = 4;
            // 
            // label10
            // 
            this->label10->AutoSize = true;
            this->label10->Location = System::Drawing::Point(270, 70);
            this->label10->Name = L"label10";
            this->label10->Size = System::Drawing::Size(66, 20);
            this->label10->TabIndex = 3;
            this->label10->Text = L"Высота";
            // 
            // label9
            // 
            this->label9->AutoSize = true;
            this->label9->Location = System::Drawing::Point(15, 70);
            this->label9->Name = L"label9";
            this->label9->Size = System::Drawing::Size(67, 20);
            this->label9->TabIndex = 2;
            this->label9->Text = L"Ширина";
            // 
            // label8
            // 
            this->label8->AutoSize = true;
            this->label8->Location = System::Drawing::Point(195, 30);
            this->label8->Name = L"label8";
            this->label8->Size = System::Drawing::Size(20, 20);
            this->label8->TabIndex = 1;
            this->label8->Text = L"Y";
            // 
            // label7
            // 
            this->label7->AutoSize = true;
            this->label7->Location = System::Drawing::Point(15, 30);
            this->label7->Name = L"label7";
            this->label7->Size = System::Drawing::Size(20, 20);
            this->label7->TabIndex = 0;
            this->label7->Text = L"X";
            // 
            // dgvObstacles
            // 
            this->dgvObstacles->AllowUserToAddRows = false;
            this->dgvObstacles->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::AllCells;
            this->dgvObstacles->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->dgvObstacles->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(4) {
                this->colObstacleX,
                    this->colObstacleY, this->colObstacleWidth, this->colObstacleHeight
            });
            this->dgvObstacles->Location = System::Drawing::Point(10, 10);
            this->dgvObstacles->Name = L"dgvObstacles";
            this->dgvObstacles->RowHeadersWidth = 62;
            this->dgvObstacles->RowTemplate->Height = 28;
            this->dgvObstacles->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dgvObstacles->Size = System::Drawing::Size(500, 180);
            this->dgvObstacles->TabIndex = 0;
            // 
            // colObstacleX
            // 
            this->colObstacleX->HeaderText = L"X";
            this->colObstacleX->MinimumWidth = 8;
            this->colObstacleX->Name = L"colObstacleX";
            this->colObstacleX->Width = 56;
            // 
            // colObstacleY
            // 
            this->colObstacleY->HeaderText = L"Y";
            this->colObstacleY->MinimumWidth = 8;
            this->colObstacleY->Name = L"colObstacleY";
            this->colObstacleY->Width = 56;
            // 
            // colObstacleWidth
            // 
            this->colObstacleWidth->HeaderText = L"Ширина";
            this->colObstacleWidth->MinimumWidth = 8;
            this->colObstacleWidth->Name = L"colObstacleWidth";
            this->colObstacleWidth->Width = 103;
            // 
            // colObstacleHeight
            // 
            this->colObstacleHeight->HeaderText = L"Высота";
            this->colObstacleHeight->MinimumWidth = 8;
            this->colObstacleHeight->Name = L"colObstacleHeight";
            this->colObstacleHeight->Width = 102;
            // 
            // canvasPanel
            // 
            this->canvasPanel->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
                | System::Windows::Forms::AnchorStyles::Left)
                | System::Windows::Forms::AnchorStyles::Right));
            this->canvasPanel->BackColor = System::Drawing::SystemColors::HighlightText;
            this->canvasPanel->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->canvasPanel->Location = System::Drawing::Point(15, 15);
            this->canvasPanel->Name = L"canvasPanel";
            this->canvasPanel->Size = System::Drawing::Size(687, 875);
            this->canvasPanel->TabIndex = 0;
            this->canvasPanel->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::canvasPanel_Paint);
            // 
            // MyForm
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(9, 20);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(1300, 1002);
            this->Controls->Add(this->splitContainer1);
            this->Controls->Add(this->toolStrip1);
            this->Controls->Add(this->menuStrip1);
            this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
            this->MainMenuStrip = this->menuStrip1;
            this->MaximizeBox = false;
            this->Name = L"MyForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"Геоинформационная система: Оптимизация маршрутов";
            this->menuStrip1->ResumeLayout(false);
            this->menuStrip1->PerformLayout();
            this->toolStrip1->ResumeLayout(false);
            this->toolStrip1->PerformLayout();
            this->splitContainer1->Panel1->ResumeLayout(false);
            this->splitContainer1->Panel2->ResumeLayout(false);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->splitContainer1))->EndInit();
            this->splitContainer1->ResumeLayout(false);
            this->groupBoxResults->ResumeLayout(false);
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvResults))->EndInit();
            this->groupBoxQueries->ResumeLayout(false);
            this->groupBoxQueries->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvQueries))->EndInit();
            this->tabControlMain->ResumeLayout(false);
            this->tabVertices->ResumeLayout(false);
            this->groupBoxAddVertex->ResumeLayout(false);
            this->groupBoxAddVertex->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvVertices))->EndInit();
            this->tabEdges->ResumeLayout(false);
            this->groupBoxAddEdge->ResumeLayout(false);
            this->groupBoxAddEdge->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEdges))->EndInit();
            this->tabObstacles->ResumeLayout(false);
            this->groupBoxAddObstacle->ResumeLayout(false);
            this->groupBoxAddObstacle->PerformLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvObstacles))->EndInit();
            this->ResumeLayout(false);
            this->PerformLayout();

        }
#pragma endregion
        // Обработчик смены выделенной строки в таблице результатов расчёта
    private: System::Void dgvResults_SelectionChanged(System::Object^ sender, System::EventArgs^ e)
    {
        canvasPanel->Invalidate();
    }
    
    // Отрисовка всего содержимого на графической панел
    private: System::Void canvasPanel_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e)
    {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias; // сглаживание линий
        vector<Obstacle>& obstacles = graph->getObstacles();
        for (size_t i = 0; i < obstacles.size(); i++)
        {
            Obstacle ob = obstacles[i];
            g->FillRectangle(gcnew SolidBrush(Color::FromArgb(180, 255, 0, 0)), ob.x, ob.y, ob.width, ob.height);
            g->DrawRectangle(Pens::DarkRed, ob.x, ob.y, ob.width, ob.height);
        }
        // Рёбра (дороги)
        vector<Edge>& edges = graph->getEdges();
        for (size_t i = 0; i < edges.size(); i++)
        {
            Edge edge = edges[i];
            Vertex* vf = graph->getVertexById(edge.fromID);
            Vertex* vt = graph->getVertexById(edge.toID);
            if (vf != nullptr && vt != nullptr)
            {
                g->DrawLine(Pens::Gray, vf->x, vf->y, vt->x, vt->y);
                String^ distText = edge.distance.ToString("F0");
                int midX = (vf->x + vt->x) / 2;
                int midY = (vf->y + vt->y) / 2;
                Point mid(midX, midY);
                g->DrawString(distText, SystemFonts::DefaultFont, Brushes::Black, mid);
            }
        }
        //Найденный путь (если выбран результат в таблице)
        if (dgvResults->SelectedRows->Count > 0)
        {
            String^ pathStr = dgvResults->SelectedRows[0]->Cells[2]->Value->ToString();
            if (pathStr != "Маршрут недоступен" && !String::IsNullOrEmpty(pathStr))
            {
                // Разбиваем строку пути на отдельные названия
                cli::array<String^>^ names = pathStr->Split(gcnew cli::array<String^>(1) { " -> " }, StringSplitOptions::None);
                List<int>^ ids = gcnew List<int>();
                // По названиям находим ID вершин
                for (int i = 0; i < names->Length; i++)
                {
                    std::string stdName = msclr::interop::marshal_as<std::string>(names[i]->Trim());
                    vector<Vertex>& vertices = graph->getVertices();
                    for (size_t j = 0; j < vertices.size(); j++)
                    {
                        if (vertices[j].name == stdName)
                        {
                            ids->Add(vertices[j].id);
                            break;
                        }
                    }
                }
                // Если нашли хотя бы две вершины – рисуем зелёную ломаную
                if (ids->Count >= 2)
                {
                    Pen^ pathPen = gcnew Pen(Color::Green, 3);
                    for (int i = 0; i < ids->Count - 1; i++)
                    {
                        Vertex* v1 = graph->getVertexById(ids[i]);
                        Vertex* v2 = graph->getVertexById(ids[i + 1]);
                        if (v1 != nullptr && v2 != nullptr)
                        {
                            g->DrawLine(pathPen, v1->x, v1->y, v2->x, v2->y);
                        }
                    }
                }
            }
        }
        // Вершины (здания)
        vector<Vertex>& vertices = graph->getVertices();
        for (size_t i = 0; i < vertices.size(); i++)
        {
            Vertex v = vertices[i];
            g->FillEllipse(Brushes::LightBlue, v.x - 8, v.y - 8, 16, 16);
            g->DrawEllipse(Pens::Blue, v.x - 8, v.y - 8, 16, 16);
            String^ managedName = msclr::interop::marshal_as<String^>(v.name);
            g->DrawString(managedName, SystemFonts::DefaultFont, Brushes::Black, v.x + 12, v.y - 6);
        }
    }
           // Добавление нового здания
    private: System::Void btnAddVertex_Click(System::Object^ sender, System::EventArgs^ e)
    {
        String^ name = txtVertexName->Text->Trim();
        int x, y;
        if (String::IsNullOrEmpty(name) || !Int32::TryParse(txtVertexX->Text, x) || !Int32::TryParse(txtVertexY->Text, y))
        {
            MessageBox::Show(GetText(L"Пожалуйста, введите название здания и корректные числовые координаты."), GetText(L"Ошибка ввода"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        std::string nativeName = msclr::interop::marshal_as<std::string>(name);
        graph->addVertex(nativeName, x, y);
        txtVertexName->Clear();
        txtVertexX->Clear();
        txtVertexY->Clear();
        dgvVertices->Rows->Clear();
        cmbStartVertex->Items->Clear();
        cmbEndVertex->Items->Clear();
        vector<Vertex>& vertices = graph->getVertices();
        for (size_t i = 0; i < vertices.size(); i++)
        {
            Vertex v = vertices[i];
            String^ managedName = msclr::interop::marshal_as<String^>(v.name);
            dgvVertices->Rows->Add(managedName, v.x.ToString(), v.y.ToString());
            cmbStartVertex->Items->Add(managedName);
            cmbEndVertex->Items->Add(managedName);
        }
        canvasPanel->Invalidate();
    }

    // Удаление выбранного здания
    private: System::Void btnDeleteVertex_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (dgvVertices->SelectedRows->Count == 0)
        {
            MessageBox::Show(GetText(L"Выберите здание в таблице."), GetText(L"Ошибка ввода"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        String^ selectedName = dgvVertices->SelectedRows[0]->Cells[0]->Value->ToString();
        std::string nativeName = msclr::interop::marshal_as<std::string>(selectedName);
        // Поиск вершины по имени и удаление 
        vector<Vertex>& vertices = graph->getVertices();
        for (size_t i = 0; i < vertices.size(); i++)
        {
            if (vertices[i].name == nativeName)
            {
                graph->removeVertex(vertices[i].id);
                break;
            }
        }
        // Полное обновление таблиц и списков
        dgvVertices->Rows->Clear();
        dgvEdges->Rows->Clear();
        cmbStartVertex->Items->Clear();
        cmbEndVertex->Items->Clear();
        vector<Vertex>& updatedVertices = graph->getVertices();
        for (size_t i = 0; i < updatedVertices.size(); i++)
        {
            Vertex v = updatedVertices[i];
            String^ managedName = msclr::interop::marshal_as<String^>(v.name);
            dgvVertices->Rows->Add(managedName, v.x.ToString(), v.y.ToString());
            cmbStartVertex->Items->Add(managedName);
            cmbEndVertex->Items->Add(managedName);
        }
        vector<Edge>& edges = graph->getEdges();
        for (size_t i = 0; i < edges.size(); i++)
        {
            Edge edge = edges[i];
            dgvEdges->Rows->Add(edge.fromID.ToString(), edge.toID.ToString(), edge.distance.ToString("F1"));
        }
        canvasPanel->Invalidate();
    }

    // Добавление дороги
    private: System::Void btnAddEdge_Click(System::Object^ sender, System::EventArgs^ e)
    {
        int from, to;
        double dist;
        if (!Int32::TryParse(txtEdgeFrom->Text, from) || !Int32::TryParse(txtEdgeTo->Text, to) || !Double::TryParse(txtEdgeDistance->Text, dist))
        {
            MessageBox::Show(GetText(L"ID начала, ID конца и расстояние должны быть числами."), GetText(L"Ошибка ввода"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        if (!graph->addEdge(from, to, dist))
        {
            MessageBox::Show(GetText(L"Не удалось добавить дорогу."), GetText(L"Ошибка ввода"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
        else
        {
            txtEdgeFrom->Clear();
            txtEdgeTo->Clear();
            txtEdgeDistance->Clear();
            dgvEdges->Rows->Clear();
            vector<Edge>& edges = graph->getEdges();
            for (size_t i = 0; i < edges.size(); i++)
            {
                dgvEdges->Rows->Add(edges[i].fromID.ToString(), edges[i].toID.ToString(), edges[i].distance.ToString("F1"));
            }
            canvasPanel->Invalidate();
        }
    }

    // Удаление выбранной дороги
    private: System::Void btnDeleteEdge_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (dgvEdges->SelectedRows->Count == 0)
        {
            MessageBox::Show(GetText(L"Выберите дорогу в таблице."), GetText(L"Ошибка ввода"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        int from = Convert::ToInt32(dgvEdges->SelectedRows[0]->Cells[0]->Value);
        int to = Convert::ToInt32(dgvEdges->SelectedRows[0]->Cells[1]->Value);
        graph->removeEdge(from, to);
        dgvEdges->Rows->Clear();
        vector<Edge>& edges = graph->getEdges();
        for (size_t i = 0; i < edges.size(); i++)
        {
            dgvEdges->Rows->Add(edges[i].fromID.ToString(), edges[i].toID.ToString(), edges[i].distance.ToString("F1"));
        }
        canvasPanel->Invalidate();
    }

    // Добавление препятствия
    // При добавлении автоматически удаляются дороги, пересекающие его
    private: System::Void btnAddObstacle_Click(System::Object^ sender, System::EventArgs^ e)
    {
        int x, y, w, h;
        // Проверка: все поля – числа, ширина и высота положительные
        if (!Int32::TryParse(txtObsX->Text, x) || !Int32::TryParse(txtObsY->Text, y) ||
            !Int32::TryParse(txtObsWidth->Text, w) || !Int32::TryParse(txtObsHeight->Text, h) || w <= 0 || h <= 0)
        {
            MessageBox::Show(GetText(L"Введите положительные размеры."), GetText(L"Ошибка ввода"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        graph->addObstacle(x, y, w, h);
        txtObsX->Clear();
        txtObsY->Clear();
        txtObsWidth->Clear();
        txtObsHeight->Clear();
        dgvObstacles->Rows->Clear();
        vector<Obstacle>& obstacles = graph->getObstacles();
        for (size_t i = 0; i < obstacles.size(); i++)
        {
            dgvObstacles->Rows->Add(obstacles[i].x, obstacles[i].y, obstacles[i].width, obstacles[i].height);
        }
        canvasPanel->Invalidate();
    }

    // Удаление выбранного препятствия
    private: System::Void btnDeleteObstacle_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (dgvObstacles->SelectedRows->Count == 0)
        {
            MessageBox::Show(GetText(L"Выберите препятствие."), GetText(L"Ошибка ввода"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        graph->removeObstacle(dgvObstacles->SelectedRows[0]->Index);
        dgvObstacles->Rows->Clear();
        vector<Obstacle>& obstacles = graph->getObstacles();
        for (size_t i = 0; i < obstacles.size(); i++)
        {
            dgvObstacles->Rows->Add(obstacles[i].x, obstacles[i].y, obstacles[i].width, obstacles[i].height);
        }
        canvasPanel->Invalidate();
    }

    // Добавление запроса на расчёт кратчайшего пути
    private: System::Void btnAddQuery_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (cmbStartVertex->SelectedIndex < 0 || cmbEndVertex->SelectedIndex < 0)
        {
            MessageBox::Show(GetText(L"Выберите начальное и конечное здание."), GetText(L"Ошибка ввода"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        dgvQueries->Rows->Add(cmbStartVertex->SelectedItem->ToString(), cmbEndVertex->SelectedItem->ToString());
    }

    // Удаление запроса
    private: System::Void btnDeleteQuery_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (dgvQueries->SelectedRows->Count == 0)
        {
            MessageBox::Show(GetText(L"Выберите запрос."), GetText(L"Ошибка ввода"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }
        dgvQueries->Rows->RemoveAt(dgvQueries->SelectedRows[0]->Index);
    }

    private: System::Void btnCalculate_Click(System::Object^ sender, System::EventArgs^ e)
    {
        dgvResults->Rows->Clear();
        if (dgvQueries->Rows->Count == 0) return;
        // Словарь для быстрого поиска ID по названию здания
        Dictionary<String^, int>^ nameToId = gcnew Dictionary<String^, int>();
        vector<Vertex>& vertices = graph->getVertices();
        for (size_t i = 0; i < vertices.size(); i++)
        {
            nameToId->Add(msclr::interop::marshal_as<String^>(vertices[i].name), vertices[i].id);
        }
        // Параллельные списки для сбора результатов
        List<String^>^ starts = gcnew List<String^>();
        List<String^>^ ends = gcnew List<String^>();
        List<String^>^ paths = gcnew List<String^>();
        List<double>^ lengths = gcnew List<double>();
        List<double>^ times = gcnew List<double>();
        double speed = walkSpeed;
        PathFinder pf;
        for (int i = 0; i < dgvQueries->Rows->Count; ++i)
        {
            String^ startName = dgvQueries->Rows[i]->Cells[0]->Value->ToString();
            String^ endName = dgvQueries->Rows[i]->Cells[1]->Value->ToString();
            if (!nameToId->ContainsKey(startName) || !nameToId->ContainsKey(endName))
                continue;
            int sId = nameToId[startName];
            int eId = nameToId[endName];
            double distance = -1.0;
            std::vector<int> path = pf.findShortestPath(*graph, sId, eId, distance);
            String^ pathStr;
            double time = -1.0;
            if (!path.empty() && distance >= 0.0)
            {
                System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();             // Формирование строки маршрута
                for (size_t j = 0; j < path.size(); ++j)
                {
                    Vertex* v = graph->getVertexById(path[j]);
                    if (v != nullptr)
                        sb->Append(msclr::interop::marshal_as<String^>(v->name));
                    if (j < path.size() - 1)
                        sb->Append(" -> ");
                }
                pathStr = sb->ToString();
                time = distance / speed;
            }
            else
            {
                pathStr = "Маршрут недоступен";
            }
            starts->Add(startName);
            ends->Add(endName);
            paths->Add(pathStr);
            lengths->Add(distance);
            times->Add(time);
        }
        // Сортировка результатов: по возрастанию длины, при равенстве – по алфавиту начала
        int n = lengths->Count;
        for (int i = 0; i < n - 1; ++i)
        {
            for (int j = 0; j < n - i - 1; ++j)
            {
                bool needSwap = false;
                if (lengths[j] > lengths[j + 1])
                    needSwap = true;
                else if (lengths[j] == lengths[j + 1] && String::Compare(starts[j], starts[j + 1]) > 0)
                    needSwap = true;
                if (needSwap)
                {
                    double tmpLen = lengths[j]; lengths[j] = lengths[j + 1]; lengths[j + 1] = tmpLen;
                    double tmpTime = times[j]; times[j] = times[j + 1]; times[j + 1] = tmpTime;
                    String^ tmpStr = starts[j]; starts[j] = starts[j + 1]; starts[j + 1] = tmpStr;
                    tmpStr = ends[j]; ends[j] = ends[j + 1]; ends[j + 1] = tmpStr;
                    tmpStr = paths[j]; paths[j] = paths[j + 1]; paths[j + 1] = tmpStr;
                }
            }
        }
        // Заполнение таблицы результатов
        for (int i = 0; i < n; ++i)
        {
            dgvResults->Rows->Add(starts[i], ends[i], paths[i],
                lengths[i] >= 0 ? lengths[i].ToString("F1") : "—",
                times[i] >= 0 ? (times[i].ToString("F2") + " мин") : "—");
        }
        // Кратчайший маршрут выделяем зелёным и выбираем его
        if (n > 0 && lengths[0] >= 0)
        {
            dgvResults->Rows[0]->DefaultCellStyle->BackColor = Color::LightGreen;
            dgvResults->Rows[0]->Selected = true;
        }
        canvasPanel->Invalidate();
    }

    // Открытие окна управления пользователями 
    private: System::Void menuUsersManage_Click(System::Object^ sender, System::EventArgs^ e)
    {
        Form^ adminForm = gcnew Form();
        // Динамический перевод заголовка админ-панели
        adminForm->Text = GetText(L"Управление пользователями");
        adminForm->Size = Drawing::Size(550, 400);
        adminForm->StartPosition = FormStartPosition::CenterScreen;
        adminForm->MinimizeBox = false;
        adminForm->MaximizeBox = false;

        DataGridView^ dgvUsers = gcnew DataGridView();
        dgvUsers->Dock = DockStyle::Top;
        dgvUsers->Height = 250;
        dgvUsers->AllowUserToAddRows = false;
        dgvUsers->ReadOnly = true;
        dgvUsers->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        // Динамический перевод столбцов таблицы
        dgvUsers->Columns->Add("colLogin", GetText(L"Логин"));
        dgvUsers->Columns->Add("colPassword", GetText(L"Пароль"));
        dgvUsers->Columns->Add("colRole", GetText(L"Роль"));

        Panel^ panel = gcnew Panel();
        panel->Dock = DockStyle::Bottom;
        panel->Height = 50;

        Button^ btnAdd = gcnew Button();
        btnAdd->Text = GetText(L"Добавить");
        btnAdd->Location = Point(10, 10);

        Button^ btnDelete = gcnew Button();
        btnDelete->Text = GetText(L"Удалить");
        btnDelete->Location = Point(110, 10);

        Button^ btnChangePassword = gcnew Button();
        btnChangePassword->Text = GetText(L"Сменить пароль");
        btnChangePassword->Location = Point(210, 10);

        Button^ btnRefresh = gcnew Button();
        btnRefresh->Text = GetText(L"Обновить");
        btnRefresh->Location = Point(360, 10);

        btnAdd->Tag = dgvUsers;
        btnDelete->Tag = dgvUsers;
        btnChangePassword->Tag = dgvUsers;
        btnRefresh->Tag = dgvUsers;

        btnAdd->Click += gcnew EventHandler(this, &MyForm::AdminBtnAdd_Click);
        btnDelete->Click += gcnew EventHandler(this, &MyForm::AdminBtnDelete_Click);
        btnChangePassword->Click += gcnew EventHandler(this, &MyForm::AdminBtnChangePass_Click);
        btnRefresh->Click += gcnew EventHandler(this, &MyForm::AdminBtnRefresh_Click);

        panel->Controls->Add(btnAdd);
        panel->Controls->Add(btnDelete);
        panel->Controls->Add(btnChangePassword);
        panel->Controls->Add(btnRefresh);

        adminForm->Controls->Add(dgvUsers);
        adminForm->Controls->Add(panel);
        AdminLoadUsers(dgvUsers);
        adminForm->ShowDialog();
    }
    
    //ToolBar
    private: System::Void tsBtnAddVertex_Click(System::Object^ sender, System::EventArgs^ e)
    {
        btnAddVertex_Click(sender, e);
    }

    private: System::Void tsBtnAddEdge_Click(System::Object^ sender, System::EventArgs^ e)
    {
        btnAddEdge_Click(sender, e);
    }

    private: System::Void tsBtnAddObstacle_Click(System::Object^ sender, System::EventArgs^ e)
    {
        btnAddObstacle_Click(sender, e);
    }

    private: System::Void tsBtnCalculate_Click(System::Object^ sender, System::EventArgs^ e)
    {
        btnCalculate_Click(sender, e);
    }

    private: System::Void tsBtnClearAll_Click(System::Object^ sender, System::EventArgs^ e)
    {
        graph->clear();
        dgvVertices->Rows->Clear();
        dgvEdges->Rows->Clear();
        dgvObstacles->Rows->Clear();
        dgvQueries->Rows->Clear();
        dgvResults->Rows->Clear();
        cmbStartVertex->Items->Clear();
        cmbEndVertex->Items->Clear();
        canvasPanel->Invalidate();
    }

    //MenuStrip
    private: System::Void menuFileOpen_Click(System::Object^ sender, System::EventArgs^ e)
    {
        OpenFileDialog^ dlg = gcnew OpenFileDialog();
        dlg->Filter = "Текстовые файлы (*.txt)|*.txt";
        if (dlg->ShowDialog() == Windows::Forms::DialogResult::OK)
        {
            OpenFromFile(dlg->FileName);
        }
    }

    private: System::Void menuFileSave_Click(System::Object^ sender, System::EventArgs^ e)
    {
        if (currentFilePath != nullptr) {
            SaveToFile(currentFilePath);
        }
        else {
            SaveFileDialog^ dlg = gcnew SaveFileDialog();
            dlg->Filter = "Текстовые файлы (*.txt)|*.txt";
            if (dlg->ShowDialog() == Windows::Forms::DialogResult::OK) {
                SaveToFile(dlg->FileName);
            }
        }
    }

    private: System::Void menuFileExit_Click(System::Object^ sender, System::EventArgs^ e)
    {
        this->Close();
    }

    private: System::Void menuEditAddVertex_Click(System::Object^ sender, System::EventArgs^ e)
    {
        btnAddVertex_Click(sender, e);
    }

    private: System::Void menuEditAddEdge_Click(System::Object^ sender, System::EventArgs^ e)
    {
        btnAddEdge_Click(sender, e);
    }

    private: System::Void menuEditAddObstacle_Click(System::Object^ sender, System::EventArgs^ e)
    {
        btnAddObstacle_Click(sender, e);
    }

    private: System::Void menuEditDeleteSelected_Click(System::Object^ sender, System::EventArgs^ e)
    {
        graph->clear();
        dgvVertices->Rows->Clear();
        dgvEdges->Rows->Clear();
        dgvObstacles->Rows->Clear();
        dgvQueries->Rows->Clear();
        dgvResults->Rows->Clear();
        cmbStartVertex->Items->Clear();
        cmbEndVertex->Items->Clear();
        canvasPanel->Invalidate();
    }

    private: System::Void menuCalcRun_Click(System::Object^ sender, System::EventArgs^ e)
    {
        btnCalculate_Click(sender, e);
    }

    private: System::Void menuCalcSpeed_Click(System::Object^ sender, System::EventArgs^ e)
    {
        double currentKmH = walkSpeed * 0.06;
        String^ input = Microsoft::VisualBasic::Interaction::InputBox(
            GetText(L"Скорость движения (км/ч):"), GetText(L"Настройка скорости"),
            currentKmH.ToString("F1"), -1, -1);
        double kmh;
        if (Double::TryParse(input, kmh) && kmh > 0)
        {
            walkSpeed = kmh * 1000.0 / 60.0;
        }
        else if (!String::IsNullOrEmpty(input))
        {
            MessageBox::Show(GetText(L"Введите положительное число."), GetText(L"Ошибка"),
                MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
    }

    private: System::Void menuHelpAbout_Click(System::Object^ sender, System::EventArgs^ e)
    {
        String^ pdfPath = "О программе.pdf";
        if (File::Exists(pdfPath)) 
        {
            System::Diagnostics::Process::Start(pdfPath);
        }
        else
        {
            MessageBox::Show(GetText(L"Файл справки не найден."), GetText(L"Ошибка"), MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
    }
    };
}