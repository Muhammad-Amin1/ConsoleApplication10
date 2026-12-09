#include "Seling.h"

size_t checkSize = 0;
size_t* idArrCheck = nullptr;
std::wstring* nameArrCheck = nullptr;
size_t* countArrCheck = nullptr;
double_t* priceArrcheck = nullptr;
double_t* totalPriceArrCheck = nullptr;

double cashIncome = 0.0;
double nonChashIncome = 0.0;
double cashBox = rand() % 7000 + 5000;

void Selling()
{
	std::wstring chooseId, chooseCount;
	int id = 0;
	size_t count = 0;
	bool isSellingBegin = false;


	while (true)
	{
		ShowStorage();
		std::wcout << L"Введите ID пользователя или \"exit\" для завершение покупки";
		Getline(chooseId);
		if (chooseId == L"exit" || chooseId == L"Exit" && !isSellingBegin)
		{
			std::wcerr << L"Выход без покупок";
			Sleep(1500);
			return;
		}
		else if (chooseId == L"exit" || chooseId == L"Exit")
		{
			//todo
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
				ShowStorage();
				std::wcout << L"Введите кол_во товара для покупки  или \"exit\" для завершение покупки";
				Getline(chooseCount);
				if (chooseCount == L"0")
				{
					std::wcerr << L"Отмена\n\n";
					Sleep(1500);
					
				}

				else if (IsNumber(chooseCount))
				{
					count = std::stoull(chooseCount);
					if (count < 1 || count > countArr[id])
					{
						std::wcout << L"Щшыбка кол-вою Осталось на скалде" << countArr[id] << L"\n";
						Sleep(1500);
					}

					else
					{
						size_t checkId = isNotSame(nameArr[id], nameArrCheck, checkSize);
						if (checkId < 0)
						{

						}

						else
						{
							countArrCheck[checkId] += count;
							totalPriceArrCheck[checkId] += countArr[id] * priceArr[id];
							countArr[id] -= count;
							currentStorageSize -= count;

						}

						
						if (!isSellingBegin)
						{
							isSellingBegin = true;
						}
						std::wcout << L"Товар добавлен в корзину";
						Sleep(1500);


					}
				}
			}


		}


		if (currentStatus == L"Siperadmin" && IsNumber(chooseId))
		{
			id = std::stoi(chooseId);
			if (id < 0 || id > userSize - 1)
			{
				Err();
				continue;
			}
		}
	}



}
