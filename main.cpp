#include <iostream>
#include <cstring>
#include <limits>
#include "funcs.h"

using namespace std;

int main() {
    char filename[MAX_NAME_LEN];
    int choice;
    
    cout << "===== ПРОГРАМА УПРАВЛІННЯ ТОВАРАМИ =====\n";
    cout << "Введіть ім'я файлу для роботи: ";
    cin.getline(filename, MAX_NAME_LEN);
    
    if (strlen(filename) == 0) {
        cout << "Помилка: ім'я файлу не може бути порожним!\n";
        return 1;
    }
    
    do {
        displayMenu();
        choice = getMenuChoice();
        
        switch (choice) {
            case 1:
                createNewFile(filename);
                break;
            case 2:
                viewAllProducts(filename);
                break;
            case 3:
                addProduct(filename);
                break;
            case 4:
                searchProduct(filename);
                break;
            case 0:
                cout << "\nДо побачення!\n";
                break;
            default:
                cout << "Помилка: виберіть пункт меню від 0 до 4!\n";
        }
        
    } while (choice != 0);
    
    return 0;
}
