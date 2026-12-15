#ifndef _AUTORIZATION_HPP_
#define _AUTORIZATION_HPP_

#include "Storage.h"
#include "Seling.h"

void Start();
bool Login();

inline void SuperAdminMenu()
{
	std::wstring choose;

	while (true)
	{
		system("cls");

		std::wcout << L"1 - Начать продажу \n";
		std::wcout << L"2 - Показать склад\n";
		std::wcout << L"3 - Пополнить товары\n";
		std::wcout << L"4 - Списать товарыф\n";
		std::wcout << L"5 - Изменить товары\n";
		std::wcout << L"6 - Редактировать склад\n";
		std::wcout << L"7 - Редактировать сотрудников\n";
		std::wcout << L"8 - Показать прибыль\n";
		std::wcout << L"0 - Выход\n";
		std::wcout << L"Ввод: ";
		Getline(choose);

		if (choose == L"1")
		{
			Selling();
		}
		else if (choose == L"2" && sizeSt > 0)
		{
			ShowStorage(); system("pause");
		}
		else if (choose == L"3" && sizeSt > 0)
		{
			AddProduct();
		}
		else if (choose == L"4" && sizeSt > 0)
		{
			removeProduct();
		}
		else if (choose == L"5" && sizeSt > 0)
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
			ShowIncome();
		}
		else if (choose == L"9")
		{

		}
		else if (choose == L"0")
		{

		}
		else
		{
			Err();
		}


	}
}
void AdminMenu();
void UserMenu();













#endif // !_AUTORIZATION_HPP_