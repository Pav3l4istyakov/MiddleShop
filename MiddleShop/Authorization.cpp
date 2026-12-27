#include "Authorization.hpp"

void Start()
{
	srand(time(NULL));
    InitCashBox();
	
	while (true) // главный цикл программы
	{
        if (Login())
        {
            if (currentStatus == L"SuperAdmin")
            {
                ChoiceStorage();
                SuperAdminMenu();
            }
            else if (currentStatus == L"Admin")
            {
                AdminMenu();
            }
            else if (currentStatus == L"User")
            {
                UserMenu();
            }
            else
            {
                std::wcerr << L"\n\n_CURRENT_STATUS_LOGIN-ERROR\n\n";
                Sleep(1500);
            }
        }
        else
        {
            system("cls");
            std::wcout << L"\n\n\n\t\t\t Всего доброго\n\n\n";
            Sleep(1000);
            break;
        }
    }
}

bool Login()
{
    std::wstring login, pass;

    while (true)
    {
        system("cls");
        std::wcout << L"\n\n\n\t\t\t Добро пожаловать!\n\n\n\t\t\t VinilStore\n\n\n";
        std::wcout << L"Введите логин или \"exit\" для выхода: ";
        Getline(login);

        if (login == L"exit" || login == L"Exit")
        {
            return false;
        }
        else
        {
            std::wcout << L"Введите пароль: ";
            Getline(pass);

            bool isFound = false;
            for (size_t i = 0; i < userSize; i++)
            {
                if (login == loginArr[i] && pass == passArr[i])
                {
                    std::wcout << L"\nДобро пожаловать, " << loginArr[i] << L"\n";
                    std::wcout << L"\nВаш уровень доступа: " << statusArr[i] << L"\n";
                    currentId = userIdArr[i];
                    currentStatus = statusArr[i];
                    isFound = true;
                    Sleep(1500);
                    return true;
                }
            }

            if (!isFound)
            {
                std::wcout << L"Неверный логин или пароль. Повторите попытку.\n\n";
                Sleep(1500);
            }
        }
    }
}

bool Logout()
{
    std::wstring choose;

    while (true)
    {
        system("cls");
        std::wcout << L"Для подтверждения выхода введите свой пароль или \"exit\" для возврата в меню\n";
        Getline(choose);

        if (choose == L"exit" || choose == L"Exit")
        {
            return false;
        }
        else if (choose == passArr[currentId])
        {
            return true;
        }
        else
        {
            Err();
        }
    }
}

void SuperAdminMenu()
{
    std::wstring choose;

    while (true)
    {
        system("cls");

        std::wcout << L"\n\n\t\t\t Меню Супер Администратора \n\n";
        std::wcout << L"1 - Начать продажу\n";
        std::wcout << L"2 - Показать склад\n";
        std::wcout << L"3 - Пополнить товары\n";
        std::wcout << L"4 - Списать товар\n";
        std::wcout << L"5 - Изменить цены\n";
        std::wcout << L"6 - Редактировать склад\n";
        std::wcout << L"7 - Редактировать сотрудников\n";
        std::wcout << L"8 - Показать прибыль\n";
        std::wcout << L"0 - Выход\n\n";
        std::wcout << L"Ввод: ";
        Getline(choose);

        if (choose == L"1")
        {
            Selling();
        }
        else if (choose == L"2")
        {
            ShowStorage();
            
        }
        else if (choose == L"3")
        {
            AddProduct();
        }
        else if (choose == L"4")
        {
            RemoveProduct();
        }
        else if (choose == L"5")
        {
            ChangePrice();
        }
        else if (choose == L"6")
        {
            ChangeStorage();
        }
        else if (choose == L"7")
        {
            ChangeAccounts();
        }
        else if (choose == L"8")
        {
            ShowInCome();
        }
        else if (choose == L"0")
        {
            if (Logout())
            {
                break;
            }
        }
        else
        {
            Err();
        }
    }
}

void AdminMenu()
{
    std::wstring choose;

    while (true)
    {
        system("cls");

        std::wcout << L"\n\n\t\t\t Меню Администратора \n\n";
        std::wcout << L"1 - Начать продажу\n";
        std::wcout << L"2 - Показать склад\n";
        std::wcout << L"3 - Пополнить товары\n";
        std::wcout << L"4 - Списать товар\n";
        std::wcout << L"5 - Редактировать сотрудников\n";
        std::wcout << L"6 - Показать прибыль\n";
        std::wcout << L"0 - Выход\n\n";
        std::wcout << L"Ввод: ";
        Getline(choose);

        if (choose == L"1")
        {
            Selling();
        }
        else if (choose == L"2")
        {
           
            ShowStorage();
            
            
            
        }
        else if (choose == L"3")
        {
            AddProduct();
        }
        else if (choose == L"4")
        {
            RemoveProduct();
        }
        else if (choose == L"5")
        {
            ChangeAccounts();
        }
        else if (choose == L"6")
        {
            ShowInCome();
        }
        else if (choose == L"0")
        {
            if (Logout())
            {
                break;
            }
        }
        else
        {
            Err();
        }
    }
}

void UserMenu()
{
    std::wstring choose;

    while (true)
    {
        system("cls");

        std::wcout << L"\n\n\t\t\t Меню Сотрудника \n\n";
        std::wcout << L"1 - Начать продажу\n";
        std::wcout << L"2 - Показать склад\n";
        std::wcout << L"6 - Показать прибыль\n";
        std::wcout << L"0 - Выход\n\n";
        std::wcout << L"Ввод: ";
        Getline(choose);

        if (choose == L"1")
        {
            Selling();
        }
        else if (choose == L"2")
        {
            ShowStorage();

        }
        else if (choose == L"6")
        {
            ShowInCome();
        }
        else if (choose == L"0")
        {
            if (Logout())
            {
                break;
            }
        }
        else
        {
            Err();
        }
    }
}



