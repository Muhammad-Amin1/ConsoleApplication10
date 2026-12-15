#ifndef _SELING_HPP_
#define _SELING_HPP_

#include "Storage.h"

extern size_t checkSize;
extern size_t* idArrCheck;
extern std::wstring* nameArrCheck;
extern size_t* countArrCheck;
extern double_t* priceArrcheck;
extern double_t* totalPriceArrCheck;

extern double cashIncome;
extern double nonChashIncome;
extern double cashBox;

void Selling();
void PrintCheck(const double& totalSum);
void DeleteCheck();
void ShowIncome();



#endif // !_SELING_HPP_
