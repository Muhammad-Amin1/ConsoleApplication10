#include "ServiceFunc.h"

bool IsNumber(const std::wstring& str)
{
	if (str.size() <= 0 || str.size() >= 10)
	{
		std::wcout << L"Ошибка длины. Максимум 9";
		Sleep(1500);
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



void Getline(std::wstring& str)
{
	std::getline(std::wcin, str);
}

bool isNotSame(const std::wstring& str, std::wstring* nameArr, size_t arrSize)
{
	for (size_t i = 0; i < arrSize; i++)
	{
		if (nameArr[i] == str)
		{
			return false;
		}
	}
	return true;
}

int isNotSame(const int& id, size_t* idArr, size_t arrSize)
{
	for (size_t i = 0; i < arrSize; i++)
	{
		if (idArr[i] - 1 == id)
		{
			return i;
		}
	}
	return -1;
}
