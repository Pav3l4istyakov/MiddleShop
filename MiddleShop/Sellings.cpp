#include "Sellings.hpp"

 size_t checkSize = 0;
 size_t* idArrCheck = nullptr;
 std::wstring* nameArrCheck = nullptr;
size_t* countArrCheck = nullptr;
 double* priceArrCheck = nullptr;
 double* totalPriceArrCheck = nullptr;

 double cashIncome = 0.0;
 double nonCashIncome = 0.0;
 double cashBox = rand() %4500+6000;

 void Selling()
 {
     std::wstring chooseId, chooseCount, choose, chooseMoney;
     int id = 0, cardChance = 0, sleepTimer = 0;
     double totalSum = 0.0, money = 0.0;
     size_t count = 0;
     bool isSellingBegin = false;
     while (true)
     {
         ShowStorage();
         std::wcout << L"Введите ID товара для покупки или \"exit\" для завершения покупок:";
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
                 system("pause");
                 PrintCheck(totalSum);
                 std::wcout << L"Подтвердить покупку?\n1-Да\n2-Добавить ещё товары\n3 - Отмена покупки\n\n"
                     << L"Ввод";
                 Getline(choose);
                 if (choose == L"1")
                 {

                     std::wcout << L"Введите кол-во наличных: ";
                     Getline(chooseMoney);
                     if (IsNumber(chooseMoney))
                     {
                         money = std::stod(chooseMoney);
                     }
                     if (money < totalSum)
                     {
                         std::wcout << L"Недостаточно средств!\n";
                         Sleep(1000);
                     }
                     else if (money - totalSum > cashBox)
                     {
                         std::wcout << L"Нет возможности выдать сдачу\n";
                     }

                     else
                     {
                         std::wcout << L"Принято:" << money << L"\n";
                         Sleep(500);
                         std::wcout << L"Оплата прошла успешно. Сдача" << money - totalSum << L"рублей\n\n";
                         system("pause");
                         cashBox += totalSum;
                         cashIncome += totalSum;
                         awardArr[currentId] += totalSum;
                         for (size_t i = 0; i < checkSize; i++)
                         {
                             currentStorageSize -= countArrCheck[i];
                         }
                         CheckArrDeleter();
                         return;
                     }
                 }
                 else if (choose == L"2")
                 {
                     while (true)
                     {
                         std::wcout << L"Выберите способ оплаты\n1-Наличными\n2-Картой\n3 - Вернуться назад\n\n"
                             << L"Ввод";
                         Getline(choose);
                     }

                 }
                 if (choose == L"1")
                 {

                 }
                 else  if (choose == L"2")
                 {
                     cardChance = rand() % 100 + 1;
                     sleepTimer = 100;
                     std::wcout << "Приложите карту\n\n";
                     system("pause");
                 }
                 if (cardChance <= 30)
                 {
                     for (int i = 5; i > 0; i--)
                     {
                         Beep(i * 160 + 1, 400);
                         std::wcout << i << " ";
                         Sleep(sleepTimer);
                         sleepTimer -= 20;
                     }
                     std::wcout << L"Соеденение не установлено. Повторите попытку\n\n";
                 }
                 else
                 {
                     for (int i = 5; i > 0; i--)
                     {
                         Beep(800, 400);
                         std::wcout << i << " ";
                         Sleep(sleepTimer);
                         sleepTimer -= 20;
                     }
                     std::wcout << L"Оплата прошла успешно\n\n";
                     Sleep(1500);
                     nonCashIncome += totalSum;
                     awardArr[currentId] += totalSum;
                     for (size_t i = 0; i < checkSize; i++)
                     {
                         currentStorageSize -= countArrCheck[i];
                     }
                     CheckArrDeleter();
                     return;
                 }
             
             
                 else  if (choose == L"3")
                 {
                     break;
                 }
                 else if((choose ==L"Imba"||choose == L"imba")&&(currentStatus==L"SuperAdmin"||currentStatus==L"Admin"))
                 {
                     std::wcout << L"Чек оплачен\n";
                     Sleep(1000);
                     for (size_t i = 0; i < checkSize; i++)
                     {
                         currentStorageSize -= countArrCheck[id];
                     }CheckArrDeleter();
                     return;
                 }
                 else
                 {
                     Err();
                 }
                 else  if (choose == L"3")
                 {
                     for (size_t i = 0; i < checkSize; i++)
                     {
                         countArr[idArrCheck[i] - 1] += countArrCheck[i];
                     }
                     CheckArrDeleter();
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
             if (id < 0 || id > sizeSt - 1)
             {
                 Err();
             }
             else
             {
                 std::wcout << L"Введите ID товара для покупки или \"0\" для выбора нового товара:";
                 Getline(chooseCount);

                 if (chooseId == L"0")
                 {
                     std::wcout << L"Отмена\n\n";
                     Sleep(1600);
                 }
                 else if (IsNumber(chooseCount))
                 {
                     count = std::stoull(chooseCount);
                     if (count < 3 || count > countArr[id])
                     {
                         std::wcout << L"Ошибка ко-ва. Остаток на складе:" << countArr[id] << L"\n";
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
                             totalSum += count * priceArr[id];
                         }
                         else
                         {
                             countArrCheck[checkId] += count;
                             totalPriceArrCheck[checkId] += count * priceArr[id];
                             countArr[id] -= count;
                             totalSum += count * priceArr[id];
                         }
                         std::wcout << L"Товар добавлен в чек\n";
                         if (!isSellingBegin)
                         {
                             isSellingBegin = true;
                         }

                         Sleep(800);
                     }
                 }
             }
         }
     }
 }



    


void PrintCheck(const double& totalSum)
{
    //проверить двухзначные
    std::wcout << L"#  ID\t" << std::left << std::setw(40) << L"Название товара\t\t"
        << L"Цена за ед\t" << L"кол-во\t\t" << L"Итого\n";
    for (size_t i = 0; i < checkSize; i++)
    {
        std::wcout << i + 1 << " " << idArrCheck[i] << "\t" << std::left << std::setw(40)
            << nameArrCheck[i] << L"\t" << std::fixed<<std::setprecision(2) << priceArrCheck[i] << L"\t" << L"\t" << countArrCheck[i] << L"\t\t"
            << totalPriceArrCheck[i] << L"\n";

    }
    std::wcout << L"\n\nИтого к оплате:" << totalSum << "\n\n";
}

void CheckArrDeleter()
{
    delete[]idArrCheck;
    delete[]nameArrCheck;
    delete[]countArrCheck;
    delete[]priceArrCheck;
    delete[]totalPriceArrCheck;

    idArrCheck = nullptr;
    nameArrCheck = nullptr;
    priceArrCheck = nullptr;
    totalPriceArrCheck = nullptr;

}

void ShowInCome()
{
    system("cls");
    std::wcout << L"Наличные в кассе:" << cashBox << "\n";
    std::wcout << L"Доход за безналичный расчёт:" << nonCashIncome << "\n";
    std::wcout << L"Доход за наличный расчёт:" << cashIncome << "\n";
    std::wcout << L"Ваши продажи:" << awardArr[currentId] << "\n";
    std::wcout << L"Ваша премия:" << awardArr[currentId] * 0.01 << L"\n";
    std::wcout << L"Ваши штрафы:" << fineArr[currentId] << "\n\n";
    std::wcout << L"Общий доход смены:" << cashIncome + nonCashIncome << "\n\n";
    system("pause");
}


