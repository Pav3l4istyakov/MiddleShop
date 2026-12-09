#include "ServiceFunctions.hpp"
void Getline(std::wstring& str)
{
	std::getline(std::wcin, str, L'\n');
}

bool IsNumber(std::wstring& str)
{
	if (str.size() <= 0 || str.size() >= 10)
	{
		std::wcout << L"Ошибка длинны. Максимум 9-значные числа\n\n";
		Sleep(1600);
		return false;
	}

	for (size_t i = 0; i < str.size(); i++)
	{
		if (!std::iswdigit(str[i]))
		{
			std::wcout << L"Введённые данные не являются числом\n\n";
			Sleep(1500);
			return false;
		}
	}
	return true;
}
bool IsNotSameName(const std::wstring& chooseName, std::wstring* nameArr, size_t commonSize)
{
	for (size_t i = 0; i < commonSize; i++)
	{
		if (chooseName == nameArr[i])
		{
			std::wcout << L"такой товар уже есть на складе\n\n";
			Sleep(1500);
			return false;
		}
	}
	return true;
}
int IsNotSame(const int& id, size_t* idArrCheck, size_t idArrCheckSize)
{
	for (size_t i = 0; i < idArrCheckSize; i++)
	{
		if (id == idArrCheck[i]-1)
		{
			return i;
		}
	}
	return -1;
}
void Err()
{
	std::wcout << L"Некорректный ввод\n\n";
	Sleep(1500);
}
