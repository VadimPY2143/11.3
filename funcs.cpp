#include "funcs.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cctype>
#include <cstdio>
#include <limits>

using namespace std;

// Функція вивелення меню
void displayMenu() {
    cout << "\n========== МЕНЮ УПРАВЛІННЯ ТОВАРАМИ ==========\n";
    cout << "1. Створити новий файл\n";
    cout << "2. Переглянути всі товари\n";
    cout << "3. Додати товар до файлу\n";
    cout << "4. Знайти товар за назвою\n";
    cout << "0. Вихід\n";
    cout << "=============================================\n";
}

// Функція отримання вибору меню з контролем помилок
int getMenuChoice() {
    int choice;
    cout << "Виберіть пункт меню: ";
    
    while (!(cin >> choice)) {
        cout << "Помилка: введіть коректне число (0-4): ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

// Функція порівняння рядків без урахування регістру
bool compareStringsIgnoreCase(const char* str1, const char* str2) {
    if (!str1 || !str2) return false;
    
    while (*str1 && *str2) {
        if (tolower((unsigned char)*str1) != tolower((unsigned char)*str2))
            return false;
        str1++;
        str2++;
    }
    
    return *str1 == *str2;
}

// Функція створення нового файлу
void createNewFile(const char* filename) {
    FILE* f = fopen(filename, "w");
    
    if (!f) {
        cout << "Помилка: неможливо створити файл!\n";
        return;
    }
    
    fclose(f);
    cout << "Файл \"" << filename << "\" успішно створений.\n";
}

// Функція перегляду всіх товарів з файлу
void viewAllProducts(const char* filename) {
    FILE* f = fopen(filename, "r");
    
    if (!f) {
        cout << "Помилка: файл не знайдено!\n";
        return;
    }
    
    char productName[MAX_NAME_LEN];
    char storeName[MAX_NAME_LEN];
    double cost;
    int count = 0;
    
    cout << "\n---------------------------------------------------------------\n";
    cout << left
         << setw(6) << "№"
         << setw(25) << "Товар"
         << setw(25) << "Магазин"
         << setw(10) << "Вартість"
         << endl;
    cout << "---------------------------------------------------------------\n";
    
    // Читаємо рядок за рядком, не завантажуючи весь файл у пам'ять
    while (fgets(productName, MAX_NAME_LEN, f) != nullptr) {
        // Видаляємо символ нового рядка
        productName[strcspn(productName, "\n")] = 0;
        
        if (strlen(productName) == 0) continue;
        
        // Читаємо назву магазину
        if (fgets(storeName, MAX_NAME_LEN, f) == nullptr) break;
        storeName[strcspn(storeName, "\n")] = 0;
        
        // Читаємо вартість
        if (fscanf(f, "%lf\n", &cost) != 1) break;
        
        count++;
        cout << left
             << setw(5) << count
             << setw(25) << productName
             << setw(25) << storeName
             << setw(10) << fixed << setprecision(2) << cost
             << endl;
    }
    
    cout << "---------------------------------------------------------------\n";
    
    if (count == 0) {
        cout << "Файл порожній або має неправильний формат.\n";
    } else {
        cout << "Всього товарів: " << count << "\n";
    }
    
    fclose(f);
}

// Функція додавання товару до файлу
void addProduct(const char* filename) {
    FILE* f = fopen(filename, "a");
    
    if (!f) {
        cout << "Помилка: неможливо відкрити файл!\n";
        return;
    }
    
    char productName[MAX_NAME_LEN];
    char storeName[MAX_NAME_LEN];
    double cost;
    
    // Введення назви товару з контролем помилок
    cout << "\nВведіть назву товару: ";
    cin.getline(productName, MAX_NAME_LEN);
    
    if (strlen(productName) == 0) {
        cout << "Помилка: назва товару не може бути порожною!\n";
        fclose(f);
        return;
    }
    
    // Введення назви магазину з контролем помилок
    cout << "Введіть назву магазину: ";
    cin.getline(storeName, MAX_NAME_LEN);
    
    if (strlen(storeName) == 0) {
        cout << "Помилка: назва магазину не може бути порожною!\n";
        fclose(f);
        return;
    }
    
    // Введення вартості з контролем помилок
    cout << "Введіть вартість товару (грн): ";
    while (!(cin >> cost) || cost < 0) {
        cout << "Помилка: введіть коректну невід'ємну вартість: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    // Записуємо дані в файл
    fprintf(f, "%s\n", productName);
    fprintf(f, "%s\n", storeName);
    fprintf(f, "%.2f\n", cost);
    
    fclose(f);
    cout << "Товар успішно додано до файлу.\n";
}

// Функція пошуку товару за назвою (без завантаження всього файлу)
void searchProduct(const char* filename) {
    FILE* f = fopen(filename, "r");
    
    if (!f) {
        cout << "Помилка: файл не знайдено!\n";
        return;
    }
    
    char searchName[MAX_NAME_LEN];
    cout << "\nВведіть назву товару для пошуку: ";
    cin.getline(searchName, MAX_NAME_LEN);
    
    if (strlen(searchName) == 0) {
        cout << "Помилка: назва не може бути порожною!\n";
        fclose(f);
        return;
    }
    
    char productName[MAX_NAME_LEN];
    char storeName[MAX_NAME_LEN];
    double cost;
    int found = 0;
    
    cout << "\n---------------------------------------------------------------\n";
    
    // Читаємо рядок за рядком, шукаючи потрібний товар
    while (fgets(productName, MAX_NAME_LEN, f) != nullptr) {
        productName[strcspn(productName, "\n")] = 0;
        
        if (strlen(productName) == 0) continue;
        
        if (fgets(storeName, MAX_NAME_LEN, f) == nullptr) break;
        storeName[strcspn(storeName, "\n")] = 0;
        
        if (fscanf(f, "%lf\n", &cost) != 1) break;
        
        // Порівнюємо без урахування регістру
        if (compareStringsIgnoreCase(productName, searchName)) {
            found++;
            cout << "\nТовар знайдено:\n";
            cout << "Назва: " << productName << "\n";
            cout << "Магазин: " << storeName << "\n";
            cout << "Вартість: " << fixed << setprecision(2) << cost << " грн\n";
        }
    }
    
    cout << "---------------------------------------------------------------\n";
    
    if (found == 0) {
        cout << "Товар \"" << searchName << "\" не знайдено у файлі.\n";
    } else {
        cout << "Знайдено товарів: " << found << "\n";
    }
    
    fclose(f);
}
