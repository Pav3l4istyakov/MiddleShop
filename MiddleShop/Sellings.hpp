#ifndef _SELLINGS_HPP_
#define _SELLINGS_HPP_

#include "Storage.hpp"

extern size_t checkSize;
extern size_t* idArrCheck;
extern std::wstring* nameArrCheck;
extern size_t* countArrCheck;
extern double* priceArrCheck;
extern double* totalPriceArrCheck;

extern double cashIncome;
extern double nonCashIncome;
extern double cashBox;
extern double totalSumCheck;
extern double finalSumCheck;
extern double discountPercentCheck;
extern double discountRubCheck;



void Selling();
void PrintCheck(const double& totalSum);
void CheckArrDeleter();
void ShowInCome();
void InitCashBox();
void ApplyDiscounts();
void PositionDiscount();
void EveryThirdDiscount();



#endif // !_SELLINGS_HPP_

