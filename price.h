#ifndef PRICE_H
#define PRICE_H

const int MAX_SIZE = 100;
const int MAX_NAME_LEN = 50;

struct Price {
    char productName[MAX_NAME_LEN];
    char storeName[MAX_NAME_LEN];
    double cost;
};

// Функції для роботи з масивом Price
void inputData(Price* arr, int& count);
void sortByStoreName(Price* arr, int count);
void searchByProductName(Price* arr, int count, const char* productName);
void displayAll(Price* arr, int count);
int compareStoreNames(const void* a, const void* b);
bool compareStringsIgnoreCase(const char* str1, const char* str2);

#endif // PRICE_H
