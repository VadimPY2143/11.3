#include "price.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <algorithm>
#include <cctype>
#include <cstdlib>

using namespace std;

void inputData(Price* arr, int& count) {
    cout << "Введіть кількість товарів (до " << MAX_SIZE << "): ";
    int n;
    cin >> n;
    cin.ignore();

    if (n > MAX_SIZE || n <= 0) {
        cout << "Невірна кількість!" << endl;
        return;
    }

    count = n;
    for (int i = 0; i < n; i++) {
        cout << "\nТовар " << (i + 1) << ":" << endl;

        cout << "  Назва товару: ";
        cin.getline(arr[i].productName, MAX_NAME_LEN);

        cout << "  Назва магазину: ";
        cin.getline(arr[i].storeName, MAX_NAME_LEN);

        cout << "  Вартість (грн): ";
        cin >> arr[i].cost;
        cin.ignore();
    }

    cout << "\nДані успішно введені!" << endl;
}

//робить все в нижньому регістрі і перевіряє
bool compareStringsIgnoreCase(const char* str1, const char* str2) {
    while (*str1 && *str2) {
        if (tolower((unsigned char)*str1) != tolower((unsigned char)*str2)) return false;
        str1++;
        str2++;
    }
    return *str1 == *str2;
}

int compareStoreNames(const void* a, const void* b) {
    const Price* priceA = (const Price*)a;
    const Price* priceB = (const Price*)b;
    return strcoll(priceA->storeName, priceB->storeName);
}

void sortByStoreName(Price* arr, int count) {
    qsort(arr, count, sizeof(Price), compareStoreNames);
}

// Функція для визначення ширини колонок
void computeColumnWidths(Price* arr, int count, int& colNum, int& colProduct, int& colStore, int& colPrice, bool searchMode = false, const char* searchName = nullptr) {
    colNum = max(3, (int)to_string(count).length());
    colProduct = 6; // мінімальна ширина для "Товар"
    colStore = 6;   // мінімальна ширина для "Магазин"
    colPrice = 8;   // мінімальна ширина для "Вартість"

    for (int i = 0; i < count; i++) {
        if (searchMode && !compareStringsIgnoreCase(arr[i].productName, searchName)) continue;
        colProduct = max(colProduct, (int)strlen(arr[i].productName));
        colStore = max(colStore, (int)strlen(arr[i].storeName));

        string priceStr = to_string((int)arr[i].cost) + "."; // ціла частина
        priceStr += to_string(int((arr[i].cost - int(arr[i].cost)) * 100)); // копійки
        priceStr += " грн";
        colPrice = max(colPrice, (int)priceStr.length());
    }
}
void displayAll(Price* arr, int count) {
    cout << "\n=== Усі товари ===" << endl;

    int colNum, colProduct, colStore, colPrice;
    computeColumnWidths(arr, count, colNum, colProduct, colStore, colPrice);

    // Заголовок
    cout << left
         << setw(colNum) << "№  "
         << " | " << setw(colProduct) << "Товар"
         << " | " << setw(colStore) << "Магазин"
         << " | " << setw(colPrice) << "Вартість" << endl;

    // Розділювач
    cout << string(colNum, '-') << "---"
         << string(colProduct, '-') << "---"
         << string(colStore, '-') << "---"
         << string(colPrice, '-') << endl;

    // Дані
    for (int i = 0; i < count; i++) {
        // Формуємо повний рядок для ціни з валютою
        string priceStr = to_string((int)arr[i].cost) + ".";
        int cents = int((arr[i].cost - int(arr[i].cost)) * 100 + 0.5); // округлення
        if (cents < 10) priceStr += "0";
        priceStr += to_string(cents);
        priceStr += " грн";

        cout << left
             << setw(colNum) << (i + 1)
             << " | " << setw(colProduct) << arr[i].productName
             << " | " << setw(colStore) << arr[i].storeName
             << " | " << setw(colPrice) << priceStr << endl;
    }
}

void searchByProductName(Price* arr, int count, const char* productName) {
    cout << "\n=== Результати пошуку ===" << endl;

    int colNum, colProduct, colStore, colPrice;
    computeColumnWidths(arr, count, colNum, colProduct, colStore, colPrice, true, productName);

    // Заголовок
    cout << left
         << setw(colNum) << "№"
         << " | " << setw(colProduct) << "Товар"
         << " | " << setw(colStore) << "Магазин"
         << " | " << setw(colPrice) << "Вартість" << endl;

    // Розділювач
    cout << string(colNum, '-') << "-+-"
         << string(colProduct, '-') << "-+-"
         << string(colStore, '-') << "-+-"
         << string(colPrice, '-') << endl;

    int resultNum = 0;
    for (int i = 0; i < count; i++) {
        if (compareStringsIgnoreCase(arr[i].productName, productName)) {
            resultNum++;

            string priceStr = to_string((int)arr[i].cost) + ".";
            int cents = int((arr[i].cost - int(arr[i].cost)) * 100 + 0.5);
            if (cents < 10) priceStr += "0";
            priceStr += to_string(cents);
            priceStr += " грн";

            cout << left
                 << setw(colNum) << resultNum
                 << " | " << setw(colProduct) << arr[i].productName
                 << " | " << setw(colStore) << arr[i].storeName
                 << " | " << setw(colPrice) << priceStr << endl;
        }
    }

    if (resultNum == 0)
        cout << "\nТовар з назвою \"" << productName << "\" не знайдено!" << endl;
}
