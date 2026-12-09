#include "Accaunt.h"


 size_t userSize = 3;
 size_t currentId = 0;
 std::wstring currentStatus;

std::wstring* loginArr = new std::wstring[userSize]{L"admin",L"user", L"amin"};
std::wstring* passArr = new std::wstring[userSize]{ L"admin",L"user", L"amin" };
std::wstring* statusArr = new std::wstring[userSize]{ L"Superadmin",L"User", L"Admin" };
size_t* userIdArr = new size_t[userSize]{ 0,1,2 };
double* salesArr = new double [userSize] {};
double* fineArr = new double [userSize] {};

size_t maxLogin = 12;
size_t minLogin = 5;
size_t maxPass = 14;
size_t minPass = 8;

bool isSetCreated = false;

std::unordered_set<wchar_t> loginSymbols;
std::unordered_set<wchar_t> passSymbols;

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
		std::wcout << L"\n\n\t\tРедактор учетных записей \"Новое начало\"\n\n";
		std::wcout << L"1 - Создать новый акаунт\n";
		std::wcout << L"2 - Показать всех сотрудников\n";
		std::wcout << L"3 - Изменить пароль\n";
		std::wcout << L"4 - Изменить уровень доступа\n";
		std::wcout << L"5 - Редактировать премии и штрафы сотрудников\n";
		std::wcout << L"6 - Удалить аккаунт\n";
		std::wcout << L"0 - Выход\n";
		std::wcout << L"Ввод: ";

		Getline(choose);

		if (choose == L"1")
		{
			CreateAccount();
		}
		else if (choose == L"2")
		{
			
			ShowUsers(), system("pause");
			
		}
		else if (choose == L"3")
		{
			ChangePass();
		}
		else if (choose == L"4")
		{
			ChangStatus();
		}
		else if (choose == L"5")
		{
			ChangeAccounts();
		}
		else if (choose == L"6")
		{
			DeleteAccount();
		}
		else if (choose == L"")
		{
			std::wcout << L"Выход из Редактора учетных записей\n";
		}
		else
		{
			Err();
		}
	}
}

void CreateAccount()
{
	std::wstring chooseLogin, choosePass, chooseStatus, choose;

	while (true)
	{
		system("cls");
		std::wcout << L"Введите нового пользова пользователя или \"exit\" для выхода ";
		Getline(chooseLogin);
		if (chooseLogin == L"exit" || chooseLogin == L"Exit")
		{
			std::wcout << L"Отмена создание новой учетной записи \n\n";
			Sleep(1500);
			return;

		}

		if (CheckLogin(chooseLogin))
		{
			break;
		}
	}
	
	while (true)
	{
		system("cls");
		std::wcout << L"Введите пароль нового пользова пользователя или \"exit\" для выхода ";
		Getline(choosePass);
		if (choosePass == L"exit" || choosePass == L"Exit")
		{
			std::wcout << L"Отмена создание новой учетной записи \n\n";
			Sleep(1500);
			return;

		}

		if (CheckPass(choosePass))
		{
			break;
		}
	}

	while (true)
	{
		system("cls");
		std::wcout << L"Введите роль нового сотрудника или \"exit\" для выхода ";
		std::wcout << L"1 - Сотрудник";
		std::wcout << L"2 - Администратор";
		Getline(choose);
		if (choose == L"exit" || choose == L"Exit")
		{
			std::wcout << L"Отмена создание новой учетной записи \n\n";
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
			std::wcout << L"Для подтверждения введите пароль Супер Администратор: ";
			Getline(choose);
			if (choose == passArr[0])
			{
				chooseStatus = L"Admin";
				break;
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

		std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: " << chooseStatus << L"\n";
		Getline(choose);

		if (choose == L"1")
		{
			std::wcout << L"создания учетной записи\n";
			for (size_t i = 0; i < 5; i++)
			{
				Sleep(500);
				std::wcout << L" .";
			}
			
			Sleep(500);

			ArrPushBack(userIdArr, userSize);
			ArrPushBack(loginArr, userSize);
			ArrPushBack(passArr, userSize);
			ArrPushBack(statusArr, userSize);
			ArrPushBack(salesArr, userSize);
			ArrPushBack(fineArr, userSize);
			userSize++;

			userIdArr[userSize - 1] = userSize - 1;
			passArr[userSize - 1] = choosePass;
			loginArr[userSize - 1] = chooseLogin;
			statusArr[userSize - 1] = chooseStatus;
			salesArr[userSize - 1] = 0.0;
			fineArr[userSize - 1] = 0.0;

			std::wcout << L"";
			Sleep(1500);
			break;


		}
		else if (choose == L"2")
		{
			std::wcout << L"Отмена создания учотной записи\n";
			Sleep(1500);
			break;
		}
		else
		{

		}


	}
	
	
}

void ShowUsers(int mode)
{

	if (mode == 0)
	{
		system("cls");
		std::wcout << L"ID\t" << std::left << std::setw(maxLogin) << L"Логин\t" << std::setw(maxPass) << L"Пароль\t " 
			<< std::setw(statusArr[0].size() + 2) << L"Роль\t\t" << L"Продажи\t\t" << L"Штрафы\t\t";

		for (size_t i = 0; i < userSize; i++)
		{
			std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t" 
				<< std::setw(maxPass) << passArr[i] << L"\t" << std::setw(statusArr[0].size() + 1) <<
				statusArr[i] << L"\t\t" << std::fixed << std::setprecision(2) << salesArr[i] <<
				L"\t\t" << fineArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
	}

	else if (mode == 1)
	{
		system("cls");
		std::wcout << L"ID\t" << std::left << std::setw(maxLogin) << L"Логин\t" << std::setw(maxPass) << L"Пароль\t "
			<< std::setw(statusArr[0].size() + 2) << L"Роль\t\t" << L"Продажи\t\t" << L"Штрафы\t\t";

		for (size_t i = 1; i < userSize; i++)
		{
			std::wcout << userIdArr[i] << L"\t" << std::left << std::setw(maxLogin) << loginArr[i] << L"\t"
				<< std::setw(maxPass) << passArr[i] << L"\t" << std::setw(statusArr[0].size() + 1) <<
				statusArr[i] << L"\t\t" << std::fixed << std::setprecision(2) << salesArr[i] <<
				L"\t\t" << fineArr[i] << L"\n";
		}
		std::wcout << L"\n\n";
	}
}

void ChangePass()
{
	std::wstring chooseId, choose, currentPass, newPass, verifyPass;
	int id = 0;
	while (true)
	{
		if (currentStatus == L"Seperadmin")
		{

			ShowUsers();
		}

		else if (currentStatus == L"Admin")
		{

			ShowUsers(1);
		}

		else
		{
			std::wcerr << L"\n\n_CHANGE_PASS_ACCESS_ERROR_\n\n";
			Sleep(1500);
			return;
		}

		std::wcout << L"Введите ID пользователя или \"exit\" d";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcerr << L"Отмена изменения пароля";
			Sleep(1500);
		}

		if (currentStatus == L"Siperadmin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 0|| id > userSize - 1)
			{
				Err();
				continue;
			}
		}

		else if (currentStatus == L"Admin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 0 || id > userSize - 1)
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
		std::wcout << L"Введите старый пароль";
		Getline(currentPass);
		std::wcout << L"Введите новый пароль";
		Getline(newPass);
		std::wcout << L"Подтвердите пароль";
		Getline(verifyPass);

		if (currentPass == passArr[id] && CheckPass(newPass) && newPass == verifyPass)
		{
			while (true)
			{
				system("cls");
				std::wcout << passArr[id] << L"------->" << newPass << L"\n";
				std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет\n\nВвод: ";
				Getline(choose);

				if (choose == L"1")
				{
					std::wcout << L"Успешное изменение пароля";
					passArr[id] = newPass;
					Sleep(1500);
					break;
				}

				else if (choose == L"1")
				{
					std::wcout << L"Отмена изменений пароля";
					Sleep(1500);
					break;
				}

				else
				{
					Err();
				}
			}
		}
		else
		{
			Err();

		}
	}
}

void ChangStatus()
{
	std::wstring chooseId, choose, chooseStatus;
	int id = 0;

	while (true)
	{
		if (currentStatus != L"Superadmin")
		{
			std::wcout << L"Увас недостаточно полномочий\n\n";
			Sleep(1500);
			return;

		}
		ShowUsers(1);
		std::wcout << L"Введите ID пользователя или \"exit\" для выхода \nВвод: ";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcout << L"Завершение операции пользователя\n\n";
			Sleep(1500);
			return;
		}


		else if (IsNumber(chooseId))
		{
			int id = std::stoi(chooseId) - 1;
			if (id < 0 || id > userSize - 1)
			{
				Err();
				
			}

			else
			{
				while (true)
				{
					system("cls");
					std::wcout << L"Введите роль  сотрудника или \"exit\" для выхода ";
					std::wcout << L"1 - Сотрудник";
					std::wcout << L"2 - Администратор";
					Getline(choose);
					if (choose == L"exit" || choose == L"Exit")
					{
						std::wcout << L"Отмена создание новой учетной записи \n\n";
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
						std::wcout << L"Для подтверждения введите пароль Супер Администратор: ";
						Getline(choose);
						if (choose == passArr[0])
						{
							chooseStatus = L"Admin";
							break;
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
					std::wcout << statusArr[id] << L"\t " << L"-------->" << chooseStatus << L"\n\n";
					std::wcout << L"Подтвердить?\n1 - Да\n2 - Нет \n\nВвод: ";
					Getline(choose);

					if (choose == L"1")
					{
						std::wcout << "Успешно изменен роль\n\n";
						
						statusArr[id] = chooseStatus;
						Sleep(1500);
						break;

					}
					else if (choose == L"2")
					{
						std::wcout << L"Отмена изменени роли\n";
						Sleep(1500);
						break;
					}

					else
					{
						Err();
					}
				}
			}

		}











		else if (true)
		{

		}

		else
		{

		}

	}

}

void DeleteAccount()
{
	std::wstring chooseId, choose, pass, verifyPass;
	int id = 0;

	while (true)
	{
		ShowUsers(1);
		std::wcout << L"Введите ID пользователя или \"exit\" для выхода";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit")
		{
			std::wcerr << L"Завершение операции удаление аккаунта\n\n";
			Sleep(1500);
		}

		if (currentStatus == L"Siperadmin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 0 || id > userSize - 1)
			{
				Err();
				continue;
			}

			else if (currentStatus == L"Admin" && statusArr[id] == L"Admin")
			{
				std::wcerr << L"Вы не можете удалать другого администратора\n\n";
				Sleep(1500);
			}

			else
			{
				while (true)
				{
					std::wcout << L" Удаление пользователя: " << loginArr[id] << L"?\n";
					std::wcout << L"Введите ID пользователя или \"exit\" для выхода";
					Getline(chooseId);
					if (chooseId == L"exit" || chooseId == L"Exit")
					{
						std::wcerr << L"Отмена удаление аккаунта\n\n";
						Sleep(1500);
					}

					std::wcout << L"Подтвердите свой пароль: ";
					Getline(verifyPass);

					if (pass == passArr[currentId] && pass == verifyPass)
					{
						std::wcout << L"Удаление пользователя";
						for (size_t i = 0; i < 5; i++)
						{
							Sleep(500);
							std::wcout << L" .";
						}

						Sleep(500);
						

						ArrDeleteByIndex(userIdArr, userSize, id);
						ArrDeleteByIndex(loginArr, userSize, id);
						ArrDeleteByIndex(passArr, userSize, id);
						ArrDeleteByIndex(statusArr, userSize, id);
						ArrDeleteByIndex(salesArr, userSize, id);
						ArrDeleteByIndex(fineArr, userSize, id);

						userSize--;

						for (size_t i = id; i < userSize;i++)
						{
							userIdArr[id] = i;
						}
						if (currentId > id)
						{
							currentId--;
						}
						std::wcout << L"\n\nАккаунт успешно удален\n\n";
						Sleep(1500);

						if (userSize <= 1)
						{
							
							return;
						}
						break;
					}
					else
					{
						Err();
					}
				}
			}
		}


	}

}

void CreateSet()
{
	for (wchar_t i = L'0'; i < L'9'; i++)
	{
		loginSymbols.insert(i);
	}

	for (wchar_t i = L'A'; i < L'Z'; i++)
	{
		loginSymbols.insert(i);
	}

	for (wchar_t i = L'a'; i < L'z'; i++)
	{
		loginSymbols.insert(i);
	}

	for (wchar_t i = L'!'; i < L'~'; i++)
	{
		passSymbols.insert(i);
	}

	isSetCreated = true;
}

bool CheckLogin(const std::wstring& login)
{
	if (login.size() < minLogin || login.size() > maxLogin)
	{
		std::wcout << L"Ошыбка длины логинаю Допустимый от " << minLogin << L" до " << maxLogin << L" Символов\n\n";
		Sleep(1500);
		return false;

	}

	if (!isNotSame(login, loginArr, userSize))
	{
		std::wcout << L"Такой пользователь уже создан\n\n";
		Sleep(1500);
		return false;
	}

	int count = 0;

	if (std::iswdigit(login[0]))
	{
		std::wcout << L"Логин не может начинатся с цыфры";
		Sleep(1500);
		return false;
	}

	for (size_t i = 0; i < login.size(); i++)
	{
		if (!loginSymbols.count(login[i]))
		{
			std::wcout << L"Не допустимые сымволфы в логине\n";
			std::wcout << L"Допускаются: A-Z, a-z, 0-9\n";
			Sleep(1500);
			return false;
		}
		if (!std::iswdigit(login[i]) && count < 4)
		{
			count++;
		}

		
	}

	if (count < 4)
	{
		std::wcout << L"Слишком мало буквунных символов в паролею Минимум 4 \n\n";
		Sleep(1500);
		return false;
	}
	else
	{
		return true;
	}
}

bool CheckPass(const std::wstring& pass)
{
	if (pass.size() < minPass || pass.size() > maxPass)
	{
		std::wcout << L"Ошыбка длины пароляю Допустимый от " << minPass << L" до " << maxPass << L" Символов\n\n";
		Sleep(1500);
		return false;

	}


	int numberCount = 0, symbolCount = 0, letterCount = 0, letterUpperCount = 0;


	for (size_t i = 0; i < pass.size(); i++)
	{
		if (!passSymbols.count(pass[i]))
		{
			std::wcout << L"Не допустимые сымволфы в пароле!\n";
			std::wcout << L"Допускаются: A-Z, a-z, 0-9 и спец символы\n";
			Sleep(1500);
			return false;
		}
		if (std::iswdigit(pass[i]) && numberCount < 3)
		{
			numberCount++;
		}

		else if (pass[i] >= L'A' && pass[i] <= L'Z' && letterUpperCount < 1)
		{
			letterUpperCount++;
		}

		else if (pass[i] >= L'a' && pass[i] <= L'z' && letterCount < 3)
		{
			letterCount++;
		}

		else
		{
			symbolCount++;
		}


	}

	if (numberCount < 3 || letterUpperCount < 1 || letterCount < 3 || symbolCount < 1 )
	{
		std::wcout << L"Некоректный пароль Минимальные требование: \n";
		std::wcout << L"Цыфры - 3 \n";
		std::wcout << L"Нижней регистер букв - 3\n";
		std::wcout << L"Верхний регистер букв - 1\n";
		std::wcout << L"Спец символы - 1\n\n";
		Sleep(1500);
		return false;
	}
	else
	{
		return true;
	}
}
 