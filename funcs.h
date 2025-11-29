#ifndef funcs_H
#define funcs_H

#define MAX_NAME_LEN 100

void displayMenu();
int getMenuChoice();
void createNewFile(const char* filename);
void viewAllProducts(const char* filename);
void addProduct(const char* filename);
void searchProduct(const char* filename);

#endif
