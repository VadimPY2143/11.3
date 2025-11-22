#include <iostream>
#include "price.h"

using namespace std;

int main() {

    Price prices[MAX_SIZE];
    int count = 0;

    int choice;
    do {
        cout << "=== Меню ===" << endl;
        cout << "1. Введення даних" << endl;
        cout << "2. Сортування за назвою магазину" << endl;
        cout << "3. Пошук товару за назвою" << endl;
        cout << "4. Вивід усіх даних" << endl;
        cout << "0. Вихід" << endl;
        cout << "Виберіть дію: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                inputData(prices, count);
                break;
            case 2:
                if (count == 0) {
                    cout << "Масив порожній!" << endl;
                } else {
                    sortByStoreName(prices, count);
                    cout << "Масив відсортований за назвою магазину." << endl;
                }
                break;
            case 3: {
                if (count == 0) {
                    cout << "Масив порожній!" << endl;
                } else {
                    char productName[MAX_NAME_LEN];
                    cout << "Введіть назву товару для пошуку: ";
                    cin.getline(productName, MAX_NAME_LEN);
                    searchByProductName(prices, count, productName);
                }
                break;
            }
            case 4:
                if (count == 0) {
                    cout << "Масив порожній!" << endl;
                } else {
                    displayAll(prices, count);
                }
                break;
            case 0:
                cout << "До побачення!" << endl;
                break;
            default:
                cout << "Невірний вибір!" << endl;
        }
    } while (choice != 0);

    return 0;
}
