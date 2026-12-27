#include "Sellings.hpp"

size_t checkSize = 0;
size_t* idArrCheck = nullptr;
std::wstring* nameArrCheck = nullptr;
size_t* countArrCheck = nullptr;
double* priceArrCheck = nullptr;
double* totalPriceArrCheck = nullptr;

double cashIncome = 0.0;
double nonCashIncome = 0.0;
double cashBox = 0.0;
double totalSumCheck = 0.0;
double finalSumCheck = 0.0;
double discountPercentCheck = 0.0;
double discountRubCheck = 0.0;

void InitCashBox()
{
    cashBox = rand() % 4500 + 6000;
}



void Selling()
{
    std::wstring chooseId, chooseCount, choose, chooseMoney;
    int id = 0, cardChance = 0, sleepTimer = 0; double money = 0.0;
    size_t count = 0;
    bool isSellingBegin = false;
    totalSumCheck = 0.0;
    finalSumCheck = 0.0;
    discountPercentCheck = 0.0;
    discountRubCheck = 0.0;

    while (true)
    {
        ShowStorage();
        std::wcout << L"Введите ID товара для покупки или \"exit\" для завершения покупок: ";
        Getline(chooseId);

        if ((chooseId == L"exit" || chooseId == L"Exit") && !isSellingBegin)
        {
            std::wcout << L"Выход без покупок\n\n";
            Sleep(1600);
            return;
        }
        else if (chooseId == L"exit" || chooseId == L"Exit")
        {
            while (true)
            {
                system("cls");
                ApplyDiscounts();
                PrintCheck(finalSumCheck);
                std::wcout << L"1 - Оплатить\n2 - Добавить ещё товары\n3 - Отмена покупки\n\nВвод: ";
                Getline(choose);

                if (choose == L"1")
                {
                    while (true)
                    {
                        std::wcout << L"Выберите способ оплаты\n1 - Наличными\n2 - Картой\n\nВвод: ";
                        Getline(choose);

                        if (choose == L"1")
                        {
                            std::wcout << L"Введите кол-во наличных: ";
                            Getline(chooseMoney);

                            if (IsNumber(chooseMoney))
                            {
                                money = std::stod(chooseMoney);
                            }
                            else
                            {
                                money = 0.0;
                            }

                            if (money < finalSumCheck)
                            {
                                std::wcout << L"Недостаточно средств!\n";
                                Sleep(1200);
                            }
                            else if (money - finalSumCheck > cashBox)
                            {
                                std::wcout << L"Нет возможности выдать сдачу\n\n";
                                Sleep(1200);
                            }
                            else
                            {
                                std::wcout << L"Принято: " << money << L" руб.\n";
                                Sleep(500);
                                std::wcout << L"Оплата прошла успешно. Сдача: " << money - finalSumCheck << L" руб.\n\n";
                                system("pause");

                                cashBox += finalSumCheck;
                                cashIncome += finalSumCheck;
                                awardArr[currentId] += finalSumCheck;

                                for (size_t i = 0; i < checkSize; i++)
                                {
                                    countArr[idArrCheck[i] - 1] -= countArrCheck[i];
                                    currentStorageSize -= countArrCheck[i];
                                }
                                CheckArrDeleter();
                                totalSumCheck = 0.0;
                                finalSumCheck = 0.0;
                                return;
                            }
                        }
                        else if (choose == L"2")
                        {
                            cardChance = rand() % 100 + 1;
                            sleepTimer = 100;
                            std::wcout << L"Приложите карту\n\n";
                            system("pause");

                            if (cardChance <= 30)
                            {
                                for (int i = 5; i > 0; i--)
                                {
                                    Beep(i * 160 + 1, 400);
                                    std::wcout << i << L" ";
                                    Sleep(sleepTimer);
                                    sleepTimer -= 20;
                                }
                                std::wcout << L"\nСоединение не установлено. Повторите попытку\n\n";
                                Sleep(1500);
                            }
                            else
                            {
                                for (int i = 5; i > 0; i--)
                                {
                                    Beep(800, 400);
                                    std::wcout << i << L" ";
                                    Sleep(sleepTimer);
                                    sleepTimer -= 20;
                                }
                                std::wcout << L"\nОплата прошла успешно\n\n";
                                Sleep(1500);

                                nonCashIncome += finalSumCheck;
                                awardArr[currentId] += finalSumCheck;

                                for (size_t i = 0; i < checkSize; i++)
                                {
                                    countArr[idArrCheck[i] - 1] -= countArrCheck[i];
                                    currentStorageSize -= countArrCheck[i];
                                }
                                CheckArrDeleter();
                                totalSumCheck = 0.0;
                                finalSumCheck = 0.0;
                                return;
                            }
                        }
                        else
                        {
                            Err();
                        }
                    }
                }
                else if (choose == L"2")
                {
                    break;
                }
                else if (choose == L"3")
                {
                    for (size_t i = 0; i < checkSize; i++)
                    {
                        countArr[idArrCheck[i] - 1] += countArrCheck[i];
                        currentStorageSize += countArrCheck[i];
                    }
                    CheckArrDeleter();
                    totalSumCheck = 0.0;
                    finalSumCheck = 0.0;
                    std::wcout << L"Отмена покупки\n";
                    Sleep(1000);
                    return;
                }
                else
                {
                    Err();
                }
            }
        }
        else if (IsNumber(chooseId))
        {
            id = std::stoi(chooseId) - 1;

            if (id < 0 || id >(int)sizeSt - 1)
            {
                Err();
            }
            else
            {
                std::wcout << L"Введите кол-во товара или \"0\" для отмены: ";
                Getline(chooseCount);

                if (chooseCount == L"0")
                {
                    std::wcout << L"Отмена\n\n";
                    Sleep(1600);
                }
                else if (IsNumber(chooseCount))
                {
                    count = std::stoull(chooseCount);

                    if (count < 1 || count > countArr[id])
                    {
                        std::wcout << L"Ошибка кол-ва. Остаток на складе: " << countArr[id] << L"\n";
                        Sleep(1200);
                    }
                    else
                    {
                        int checkId = IsNotSame(id, idArrCheck, checkSize);

                        if (checkId < 0)
                        {
                            ArrPushABack(idArrCheck, checkSize);
                            ArrPushABack(nameArrCheck, checkSize);
                            ArrPushABack(countArrCheck, checkSize);
                            ArrPushABack(priceArrCheck, checkSize);
                            ArrPushABack(totalPriceArrCheck, checkSize);
                            checkSize++;

                            idArrCheck[checkSize - 1] = idArr[id];
                            nameArrCheck[checkSize - 1] = nameArr[id];
                            countArrCheck[checkSize - 1] = count;
                            priceArrCheck[checkSize - 1] = priceArr[id];
                            totalPriceArrCheck[checkSize - 1] = count * priceArr[id];

                            countArr[id] -= count;
                            totalSumCheck += count * priceArr[id];
                        }
                        else
                        {
                            countArrCheck[checkId] += count;
                            totalPriceArrCheck[checkId] += count * priceArr[id];
                            countArr[id] -= count;
                            totalSumCheck += count * priceArr[id];
                        }

                        std::wcout << L"Товар добавлен в чек\n";
                        isSellingBegin = true;
                        Sleep(800);
                    }
                }
            }
        }
        else
        {
            Err();
        }
    }
}

void PrintCheck(const double& totalSum)
{
    std::wcout << L"#  ID\t" << std::left << std::setw(40) << L"Название товара\t\t"
        << L"Цена за ед\t" << L"Кол-во\t\t" << L"Итого\n";

    for (size_t i = 0; i < checkSize; i++)
    {
        std::wcout << i + 1 << L" " << idArrCheck[i] << L"\t" << std::left << std::setw(40)
            << nameArrCheck[i] << L"\t" << std::fixed << std::setprecision(2) << priceArrCheck[i]
            << L"\t\t" << countArrCheck[i] << L"\t\t" << totalPriceArrCheck[i] << L"\n";
    }

    std::wcout << L"\nИтого к оплате: " << totalSum << L"\n\n";
}

void CheckArrDeleter()
{
    delete[] idArrCheck;
    delete[] nameArrCheck;
    delete[] countArrCheck;
    delete[] priceArrCheck;
    delete[] totalPriceArrCheck;

    idArrCheck = nullptr;
    nameArrCheck = nullptr;
    countArrCheck = nullptr;
    priceArrCheck = nullptr;
    totalPriceArrCheck = nullptr;
    checkSize = 0;
}

void ShowInCome()
{
    system("cls");
    std::wcout << L"Наличные в кассе: " << cashBox << L"\n";
    std::wcout << L"Доход за безналичный расчёт: " << nonCashIncome << L"\n";
    std::wcout << L"Доход за наличный расчёт: " << cashIncome << L"\n";
    std::wcout << L"Ваши продажи: " << awardArr[currentId] << L"\n";
    std::wcout << L"Ваша премия: " << awardArr[currentId] * 0.01 << L"\n";
    std::wcout << L"Ваши штрафы: " << fineArr[currentId] << L"\n\n";
    std::wcout << L"Общий доход смены: " << cashIncome + nonCashIncome << L"\n\n";
    system("pause");
}

void PositionDiscount()
{
    if (checkSize >= 5)
    {
        discountPercentCheck = 12.0;
    }
    else if (checkSize >= 3)
    {
        discountPercentCheck = 5.0;
    }
    else
    {
        discountPercentCheck = 0.0;
    }
}

void EveryThirdDiscount()
{
    discountRubCheck = 0.0;

    for (size_t i = 0; i < checkSize; i++)
    {
        if (countArrCheck[i] >= 3)
        {
            discountRubCheck += countArrCheck[i] / 3 * priceArrCheck[i];
        }
    }
}

void ApplyDiscounts()
{
    PositionDiscount();
    EveryThirdDiscount();

    finalSumCheck = (totalSumCheck - discountRubCheck)
        * (1.0 - discountPercentCheck / 100.0);

    if (discountRubCheck > 0.0 || discountPercentCheck > 0.0)
    {
        std::wcout << L"Были применены скидки:\n";

        if (discountRubCheck > 0.0)
        {
            std::wcout << L"Каждый третий товар бесплатно: " << std::fixed << std::setprecision(2) << discountRubCheck << L" руб.\n";
        }
        if (discountPercentCheck > 0.0)
        {
            std::wcout << L"За количество позиций в чеке: -"  << discountPercentCheck << L"%\n";
        }
    }

    std::wcout << std::fixed << std::setprecision(2) << L"Итого: " << totalSumCheck << L" -----> " << finalSumCheck << L" руб.\n\n";
}
    
    







