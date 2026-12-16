#include "Accounts.hpp"
size_t userSize = 3;
size_t currentId = 0;
std::wstring currentStatus;

std::wstring* loginArr = new std::wstring[userSize]{ L"admin", L"User1", L"user2" };
std::wstring* passArr = new std::wstring[userSize]{ L"admin", L"User1", L"user2" };

std::wstring* statusArr = new std::wstring[userSize]{ L"SuperAdmin", L"Admin", L"User" };
unsigned int* userIdArr = new unsigned int[userSize] { 0, 1, 2 };
double* fineArr = new double[userSize] {};
double* awardArr = new double[userSize] {};

size_t maxLogin = 12;
size_t minLogin = 5;
size_t maxPass = 16;
size_t minPass = 8;

std::unordered_set<wchar_t> loginSymbols;
std::unordered_set<wchar_t> passSymbols;
bool isSetCreated = false;

void ChangeAccounts()
{
    std::wstring choose;

    if (!isSetCreated)
    {
        CreateSet();
    }

    while (true)
    {
        system("cls");

        std::wcout << L"\n\n\t\t\t Редактор учётных записей VinylStore \n\n";
        std::wcout << L"1 - Создать новый аккаунт\n";
        std::wcout << L"2 - Показать всех сотрудников\n";
        std::wcout << L"3 - Изменить пароль\n";
        std::wcout << L"4 - Изменить уровни доступа\n";
        std::wcout << L"5 - Редактировать премии и штрафы сотрудников\n";
        std::wcout << L"6 - Удалить аккаунт\n";
        std::wcout << L"0 - Выход\n\n";
        std::wcout << L"Ввод: ";
        Getline(choose);

        if (choose == L"1")
        {
            CreateNewAccount();
        }
        else if (choose == L"2")
        {
            ShowUsers();
            system("pause");
        }
        else if (choose == L"3")
        {
            ChangePass();
        }
        else if (choose == L"4")
        {
            ChangeStatus();
        }
        else if (choose == L"5")
        {
            ChangeFine();
        }
        else if (choose == L"6")
        {
            DeleteAccount();
        }
        else if (choose == L"0")
        {
            std::wcout << L"Выход из редактора учётных записей\n";
            Sleep(1500);
            break;
        }
        else
        {
            Err();
        }
    }
}

void CreateNewAccount()
{
    std::wstring chooseLogin, choosePass, chooseStatus, choose;

    while (true)
    {
        while (true)
        {
            system("cls");
            std::wcout << L"Введите логин нового пользователя или \"exit\" для выхода: ";
            Getline(chooseLogin);

            if (chooseLogin == L"exit" || chooseLogin == L"Exit")
            {
                std::wcout << L"Отмена создания учётной записи\n\n";
                Sleep(1500);
                return;
            }
            if (CheckLogin(chooseLogin))
            {
                break;
            }
            else
            {
                Err();
            }
        }

        while (true)
        {
            system("cls");
            std::wcout << L"Введите пароль нового пользователя или \"exit\" для выхода: ";
            Getline(choosePass);

            if (choosePass == L"exit" || choosePass == L"Exit")
            {
                std::wcout << L"Отмена создания учётной записи\n\n";
                Sleep(1500);
                return;
            }
            if (CheckPass(choosePass))
            {
                break;
            }
            else
            {
                Err();
            }
        }

        while (true)
        {
            system("cls");
            std::wcout << L"Введите роль нового пользователя или \"exit\" для выхода\n";
            std::wcout << L"1 - Сотрудник\n";
            std::wcout << L"2 - Администратор\n";
            std::wcout << L"Ввод: ";
            Getline(choose);

            if (choose == L"exit" || choose == L"Exit")
            {
                std::wcout << L"Отмена создания учётной записи\n\n";
                Sleep(1500);
                return;
            }

            if (choose == L"1")
            {
                chooseStatus = L"User";
                break;
            }
            else if (choose == L"2")
            {
                std::wcout << L"Введите пароль Супер Администратора для подтверждения: ";
                Getline(choose);

                if (choose == passArr[0])
                {
                    chooseStatus = L"Admin";
                    break;
                }
                else
                {
                    Err();
                }
            }
            else
            {
                Err();
            }
        }

        while (true)
        {
            system("cls");
            std::wcout << L"Логин: " << chooseLogin << L"\n";
            std::wcout << L"Пароль: " << choosePass << L"\n";
            std::wcout << L"Роль: " << chooseStatus << L"\n";
            std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
            Getline(choose);

            if (choose == L"1")
            {
                std::wcout << L"Создание аккаунта";
                for (size_t i = 0; i < 3; i++)
                {
                    Sleep(500);
                    std::wcout << L". ";
                }
                Sleep(650);

                ArrPushABack(userIdArr, userSize);
                ArrPushABack(loginArr, userSize);
                ArrPushABack(passArr, userSize);
                ArrPushABack(statusArr, userSize);
                ArrPushABack(fineArr, userSize);
                ArrPushABack(awardArr, userSize);

                userSize++;

                userIdArr[userSize - 1] = (unsigned int)(userSize - 1);
                loginArr[userSize - 1] = chooseLogin;
                passArr[userSize - 1] = choosePass;
                statusArr[userSize - 1] = chooseStatus;
                fineArr[userSize - 1] = 0.0;
                awardArr[userSize - 1] = 0.0;

                std::wcout << L"\n\nУчётная запись создана\n\n";
                Sleep(1400);
                return;
            }
            else if (choose == L"2")
            {
                std::wcout << L"Отмена создания учётной записи\n";
                Sleep(1400);
                break;
            }
            else
            {
                Err();
            }
        }
    }
}

void ShowUsers(int mode)
{
    if (mode == 0)
    {
        system("cls");
        std::wcout << L"ID\t" << std::left << std::setw(maxLogin) << L"Логин" << L"\t"
        << std::setw(maxPass) << L"Пароль" << L"\t"
        << std::setw(statusArr[0].size() + 2) << L"Роль" << L"\t"
        << L"Продажи\tШтрафы\n\n";

        for (size_t i = 0; i < userSize; i++)
        {
            std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t"
            << std::setw(maxPass) << passArr[i] << L"\t"
            << std::setw(statusArr[0].size() + 2) << statusArr[i] << L"\t"
            << std::fixed << std::setprecision(2) << awardArr[i] << L"\t" << fineArr[i] << L"\n";
        }
        std::wcout << L"\n";
        
    }
    else if (mode == 1)
    {
        system("cls");
        std::wcout << L"ID\t" << std::left << std::setw(maxLogin) << L"Логин" << L"\t"
        << std::setw(maxPass) << L"Пароль" << L"\t"
        << std::setw(statusArr[0].size() + 2) << L"Роль" << L"\t"
        << L"Продажи\tШтрафы\n\n";

        for (size_t i = 1; i < userSize; i++)
        {
            std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t"
            << std::setw(maxPass) << passArr[i] << L"\t"
            << std::setw(statusArr[0].size() + 2) << statusArr[i] << L"\t"
            << std::fixed << std::setprecision(2) << awardArr[i] << L"\t" << fineArr[i] << L"\n";
        }
        std::wcout << L"\n";
    }
}

void ChangePass()
{
    std::wstring chooseId, currentPass, newPass, verifyPass, choose;
    int id = 0;

    while (true)
    {
        if (currentStatus == L"SuperAdmin")
        {
            ShowUsers();
        }
        else if (currentStatus == L"Admin")
        {
            ShowUsers(1);
        }
        else
        {
            std::wcerr << L"_CHANGE_PASS_ACCESS-ERROR\n\n";
            Sleep(1500);
            return;
        }

        std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
        Getline(chooseId);

        if (chooseId == L"exit" || chooseId == L"Exit")
        {
            std::wcout << L"Отмена изменения пароля\n\n";
            Sleep(1600);
            return;
        }

        if (currentStatus == L"SuperAdmin" && IsNumber(chooseId))
        {
            id = std::stoi(chooseId);
            if (id < 0 || id >(int)userSize - 1)
            {
                Err();
                continue;
            }
        }
        else if (currentStatus == L"Admin" && IsNumber(chooseId))
        {
            id = std::stoi(chooseId);
            if (id < 1 || id >(int)userSize - 1)
            {
                Err();
                continue;
            }
        }
        else
        {
            continue;
        }

        system("cls");
        std::wcout << L"Введите старый пароль: ";
        Getline(currentPass);
        std::wcout << L"Введите новый пароль: ";
        Getline(newPass);
        std::wcout << L"Подтвердите новый пароль: ";
        Getline(verifyPass);

        if (currentPass == passArr[id] && CheckPass(newPass) && newPass == verifyPass)
        {
            system("cls");
            std::wcout << passArr[id] << L" -----> " << newPass << L"\n\n";
            std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
            Getline(choose);

            if (choose == L"1")
            {
                passArr[id] = newPass;
                std::wcout << L"Успешное изменение пароля\n\n";
                Sleep(1500);
                break;
            }
            else if (choose == L"2")
            {
                std::wcout << L"Отмена изменения пароля\n";
                Sleep(1500);
                break;
            }
            else
            {
                Err();
            }
        }
        else
        {
            Err();
        }
    }
}

void ChangeStatus()
{
    std::wstring chooseId, choose, chooseStatus;
    int id = 0;

    if (currentStatus != L"SuperAdmin")
    {
        std::wcout << L"У вас недостаточно полномочий\n\n";
        Sleep(1200);
        return;
    }

    while (true)
    {
        ShowUsers(1);
        std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
        Getline(chooseId);

        if (chooseId == L"exit" || chooseId == L"Exit")
        {
            std::wcout << L"Отмена изменения роли\n\n";
            Sleep(1600);
            return;
        }

        if (IsNumber(chooseId))
        {
            id = std::stoi(chooseId);
            if (id < 1 || id >(int)userSize - 1)
            {
                Err();
                continue;
            }

            while (true)
            {
                system("cls");
                std::wcout << L"Выберите роль для пользователя " << loginArr[id] << L"\n";
                std::wcout << L"1 - Сотрудник\n";
                std::wcout << L"2 - Администратор\n";
                std::wcout << L"Ввод: ";
                Getline(choose);

                if (choose == L"1")
                {
                    chooseStatus = L"User";
                    break;
                }
                else if (choose == L"2")
                {
                    std::wcout << L"Введите пароль Супер Администратора для подтверждения: ";
                    Getline(choose);

                    if (choose == passArr[0])
                    {
                        chooseStatus = L"Admin";
                        break;
                    }
                    else
                    {
                        Err();
                    }
                }
                else
                {
                    Err();
                }
            }

            statusArr[id] = chooseStatus;
            std::wcout << L"Роль пользователя " << loginArr[id]
                << L" изменена на " << chooseStatus << L"\n\n";
            Sleep(1500);
            return;
        }
        else
        {
            Err();
        }
    }
}

void DeleteAccount()
{
    std::wstring chooseId, pass, verifyPass;
    int id = 0;

    while (true)
    {
        ShowUsers(1);
        std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
        Getline(chooseId);

        if (chooseId == L"exit" || chooseId == L"Exit")
        {
            std::wcout << L"Отмена удаления учётной записи\n\n";
            Sleep(1600);
            return;
        }

        if (IsNumber(chooseId))
        {
            id = std::stoi(chooseId);

            if (id < 1 || id >(int)userSize - 1)
            {
                Err();
                continue;
            }
            if (id == (int)currentId)
            {
                std::wcout << L"Вы не можете удалить свою учётную запись\n\n";
                Sleep(1500);
                continue;
            }
            if (currentStatus == L"Admin" && statusArr[id] == L"Admin")
            {
                std::wcout << L"Вы не можете удалить другого администратора\n\n";
                Sleep(1500);
                continue;
            }

            system("cls");
            std::wcout << L"Удалить пользователя " << loginArr[id] << L"?\n";
            std::wcout << L"Введите свой пароль для подтверждения удаления: ";
            Getline(pass);

            if (pass == L"exit" || pass == L"Exit")
            {
                std::wcout << L"Отмена удаления учётной записи\n\n";
                Sleep(1600);
                return;
            }

            std::wcout << L"Повторите пароль: ";
            Getline(verifyPass);

            if (pass == verifyPass && pass == passArr[currentId])
            {
                ArrDeleteByIndex(userIdArr, userSize, id);
                ArrDeleteByIndex(loginArr, userSize, id);
                ArrDeleteByIndex(passArr, userSize, id);
                ArrDeleteByIndex(statusArr, userSize, id);
                ArrDeleteByIndex(fineArr, userSize, id);
                ArrDeleteByIndex(awardArr, userSize, id);
                userSize--;

                for (size_t i = 0; i < userSize; i++)
                {
                    userIdArr[i] = (unsigned int)i;
                }

                std::wcout << L"\nУчётная запись удалена\n\n";
                Sleep(1600);
                return;
            }
            else
            {
                std::wcout << L"Ошибка верификации\n";
                Err();
            }
        }
        else
        {
            Err();
        }
    }
}

void CreateSet()
{
    for (wchar_t i = L'0'; i <= L'9'; i++)
    {
        loginSymbols.insert(i);
    }
    for (wchar_t i = L'A'; i <= L'Z'; i++)
    {
        loginSymbols.insert(i);
    }
    for (wchar_t i = L'a'; i <= L'z'; i++)
    {
        loginSymbols.insert(i);
    }
    for (wchar_t i = L'!'; i <= L'~'; i++)
    {
        passSymbols.insert(i);
    }

    isSetCreated = true;
}

bool CheckLogin(const std::wstring& login)
{
    if (login.size() < minLogin || login.size() > maxLogin)
    {
        std::wcout << L"Ошибка длины логина. Допустимо от " << minLogin
            << L" до " << maxLogin << L" символов\n\n";
        Sleep(1500);
        return false;
    }

    for (size_t i = 0; i < userSize; i++)
    {
        if (login == loginArr[i])
        {
            std::wcout << L"Такой пользователь уже создан\n\n";
            Sleep(1500);
            return false;
        }
    }

    int count = 0;
    for (size_t i = 0; i < login.size(); i++)
    {
        if (!loginSymbols.count(login[i]))
        {
            std::wcout << L"Некорректные символы логина!\n";
            std::wcout << L"Допустимые символы: A-Z, a-z, 0-9\n\n";
            Sleep(2000);
            return false;
        }
        else if ((count < 3 && login[i] >= L'A' && login[i] <= L'Z') || (login[i] >= L'a' && login[i] <= L'z'))
        {
            count++;
        }
    }

    if (count >= 3)
    {
        return true;
    }
    else
    {
        std::wcout << L"Слишком мало буквенных символов в логине. Минимум 3\n\n";
        Sleep(2000);
        return false;
    }
}

bool CheckPass(const std::wstring& pass)
{
    if (pass.size() < minPass || pass.size() > maxPass)
    {
        std::wcout << L"Ошибка длины пароля. Допустимо от " << minPass
            << L" до " << maxPass << L" символов\n\n";
        Sleep(1500);
        return false;
    }

    int SymbolCount = 0, letterCount = 0, letterCapCount = 0, numberCount = 0;

    for (size_t i = 0; i < pass.size(); i++)
    {
        if (!passSymbols.count(pass[i]))
        {
            std::wcout << L"Некорректные символы пароля!\n";
            std::wcout << L"Допустимые символы: A-Z, a-z, 0-9 + спец символы\n\n";
            Sleep(1400);
            return false;
        }

        if (std::iswdigit(pass[i]))
        {
            numberCount++;
        }
        else if (pass[i] >= L'A' && pass[i] <= L'Z')
        {
            letterCapCount++;
        }
        else if (pass[i] >= L'a' && pass[i] <= L'z')
        {
            letterCount++;
        }
        else
        {
            SymbolCount++;
        }
    }

    if (SymbolCount > 0 && letterCount > 3 && letterCapCount > 0 && numberCount > 1)
    {
        return true;
    }
    else
    {
        std::wcout << L"Некорректный пароль! Минимальные требования:\n";
        std::wcout << L"Цифры - 2\n";
        std::wcout << L"Нижний регистр букв - 4\n";
        std::wcout << L"Верхний регистр букв - 1\n";
        std::wcout << L"Специальные символы - 1\n\n";
        Sleep(2000);
        return false;
    }
}

void ChangeFine()
{
    std::wstring chooseId, chooseSum;
    int id = 0;
    double sum = 0.0;

    if (currentStatus != L"SuperAdmin")
    {
        std::wcout << L"У вас недостаточно полномочий\n\n";
        Sleep(1200);
        return;
    }

    while (true)
    {
        ShowUsers(1);
        std::wcout << L"Введите ID пользователя или \"exit\" для выхода: ";
        Getline(chooseId);

        if (chooseId == L"exit" || chooseId == L"Exit")
        {
            std::wcout << L"Отмена изменения штрафов\n\n";
            Sleep(1600);
            return;
        }

        if (IsNumber(chooseId))
        {
            id = std::stoi(chooseId);

            if (id < 1 || id >(int)userSize - 1)
            {
                Err();
                continue;
            }

            std::wcout << L"Введите сумму штрафа: ";
            Getline(chooseSum);

            if (IsNumber(chooseSum))
            {
                sum = std::stod(chooseSum);

                if (sum <= 0 || sum > 10000 - fineArr[id])
                {
                    std::wcout << L"Некорректная сумма! Максимум: " << 10000 - fineArr[id] << L"\n\n";
                    Sleep(2000);
                }
                else
                {
                    fineArr[id] += sum;
                    std::wcout << L"Штраф успешно выдан\n";
                    Sleep(1200);
                    return;
                }
            }
        }
        else
        {
            Err();
        }
    }
}
