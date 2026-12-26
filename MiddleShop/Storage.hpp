#ifndef _STORAGE_HPP_
#define _STORAGE_HPP_

#include "Accounts.hpp"
//размер склада
extern size_t sizeSt;
extern size_t* idArr;
extern std::wstring* nameArr;
extern size_t* countArr;
extern double* priceArr;
extern double maxPrice;

extern bool isStorageCreated;
extern size_t maxStorageSize;
extern size_t currentStorageSize;

void CreateStorage(int mode = 0);
void ShowStorage(int mode = 0);
void AddProduct();
void RemoveProduct();
void ChangePrice();

void ChangeStorage();
void AddNewProduct();
void ChangeProductName();
void DeleteProduct();
void ChangeStorageLimits();
void CreateNewStorage();
void ChoiceStorage();

#endif // !_STORAGE_HPP_
