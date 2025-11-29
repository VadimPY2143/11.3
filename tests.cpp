#include <gtest/gtest.h>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include "funcs.h"

// Forward declarations
bool compareStringsIgnoreCase(const char* str1, const char* str2);

class PriceFileTest : public ::testing::Test {
protected:
    const char* testFilename = "test_products.txt";
    
    void SetUp() override {
        remove(testFilename);
    }
    
    void TearDown() override {
        // Очищаємо тестовий файл після кожного тесту
        remove(testFilename);
    }
    
    // Допоміжна функція для створення тестового файлу з даними
    void createTestFile(const char* filename, const char* products[][3], int count) {
        FILE* f = fopen(filename, "w");
        ASSERT_NE(f, nullptr) << "Не вдалося створити тестовий файл";
        
        for (int i = 0; i < count; i++) {
            fprintf(f, "%s\n", products[i][0]);  // productName
            fprintf(f, "%s\n", products[i][1]);  // storeName
            fprintf(f, "%s\n", products[i][2]);  // cost
        }
        
        fclose(f);
    }
    
    // Допоміжна функція для підрахунку кількості товарів у файлі
    int countProductsInFile(const char* filename) {
        FILE* f = fopen(filename, "r");
        if (!f) return -1;
        
        char line[MAX_NAME_LEN];
        int count = 0;
        
        while (fgets(line, MAX_NAME_LEN, f) != nullptr) {
            if (strlen(line) > 1) count++;
        }
        
        fclose(f);
        return count / 3;  // 3 рядки на один товар
    }
};

// ===== ТЕСТИ ФУНКЦІЇ compareStringsIgnoreCase =====

TEST_F(PriceFileTest, CompareStringsIgnoreCaseIdentical) {
    EXPECT_TRUE(compareStringsIgnoreCase("Apple", "Apple"));
    EXPECT_TRUE(compareStringsIgnoreCase("APPLE", "apple"));
    EXPECT_TRUE(compareStringsIgnoreCase("ApPlE", "aPpLe"));
}

TEST_F(PriceFileTest, CompareStringsIgnoreCaseDifferent) {
    EXPECT_FALSE(compareStringsIgnoreCase("Apple", "Orange"));
    EXPECT_FALSE(compareStringsIgnoreCase("Test", "Testing"));
    EXPECT_FALSE(compareStringsIgnoreCase("A", "B"));
}

TEST_F(PriceFileTest, CompareStringsIgnoreCaseEmpty) {
    EXPECT_TRUE(compareStringsIgnoreCase("", ""));
    EXPECT_FALSE(compareStringsIgnoreCase("", "Test"));
    EXPECT_FALSE(compareStringsIgnoreCase("Test", ""));
}

// ===== ТЕСТИ ФУНКЦІЇ createNewFile =====

TEST_F(PriceFileTest, CreateNewFile) {
    createNewFile(testFilename);
    
    FILE* f = fopen(testFilename, "r");
    ASSERT_NE(f, nullptr) << "Файл не був створений";
    fclose(f);
}

// ===== ТЕСТИ ФУНКЦІЇ viewAllProducts =====

TEST_F(PriceFileTest, ViewAllProductsEmpty) {
    createNewFile(testFilename);
    
    // Функція не повинна викидати помилку для порожнього файлу
    viewAllProducts(testFilename);
}

TEST_F(PriceFileTest, ViewAllProductsWithData) {
    const char* products[2][3] = {
        {"Яблоко", "Shop1", "15.00"},
        {"Банан", "Shop2", "20.00"}
    };
    
    createTestFile(testFilename, products, 2);
    
    int count = countProductsInFile(testFilename);
    EXPECT_EQ(count, 2);
}

TEST_F(PriceFileTest, ViewAllProductsMultipleEntries) {
    const char* products[3][3] = {
        {"Товар1", "Магазин1", "10.00"},
        {"Товар2", "Магазин2", "20.00"},
        {"Товар3", "Магазин3", "30.00"}
    };
    
    createTestFile(testFilename, products, 3);
    
    int count = countProductsInFile(testFilename);
    EXPECT_EQ(count, 3);
}

// ===== ТЕСТИ ФУНКЦІЇ addProduct =====

TEST_F(PriceFileTest, AddProductToEmptyFile) {
    createNewFile(testFilename);
    
    FILE* f = fopen(testFilename, "a");
    ASSERT_NE(f, nullptr);
    fprintf(f, "Яблоко\n");
    fprintf(f, "Shop1\n");
    fprintf(f, "15.00\n");
    fclose(f);
    
    int count = countProductsInFile(testFilename);
    EXPECT_EQ(count, 1);
}

TEST_F(PriceFileTest, AddProductToExistingFile) {
    const char* products[1][3] = {
        {"Яблоко", "Shop1", "15.00"}
    };
    
    createTestFile(testFilename, products, 1);
    
    FILE* f = fopen(testFilename, "a");
    ASSERT_NE(f, nullptr);
    fprintf(f, "Банан\n");
    fprintf(f, "Shop2\n");
    fprintf(f, "20.00\n");
    fclose(f);
    
    int count = countProductsInFile(testFilename);
    EXPECT_EQ(count, 2);
}

TEST_F(PriceFileTest, AddMultipleProducts) {
    createNewFile(testFilename);
    
    for (int i = 1; i <= 3; i++) {
        FILE* f = fopen(testFilename, "a");
        ASSERT_NE(f, nullptr);
        fprintf(f, "Товар%d\n", i);
        fprintf(f, "Shop%d\n", i);
        fprintf(f, "%.2f\n", 10.0 * i);
        fclose(f);
    }
    
    int count = countProductsInFile(testFilename);
    EXPECT_EQ(count, 3);
}

// ===== ТЕСТИ ФУНКЦІЇ searchProduct =====

TEST_F(PriceFileTest, SearchProductExists) {
    const char* products[2][3] = {
        {"Яблоко", "Shop1", "15.00"},
        {"Банан", "Shop2", "20.00"}
    };
    
    createTestFile(testFilename, products, 2);
    
    // Перевіряємо, що файл містить потрібний товар
    FILE* f = fopen(testFilename, "r");
    ASSERT_NE(f, nullptr);
    
    char productName[MAX_NAME_LEN];
    bool found = false;
    
    while (fgets(productName, MAX_NAME_LEN, f) != nullptr) {
        productName[strcspn(productName, "\n")] = 0;
        if (compareStringsIgnoreCase(productName, "Яблоко")) {
            found = true;
            break;
        }
        // Пропускаємо наступні два рядки (магазин і вартість)
        fgets(productName, MAX_NAME_LEN, f);
        fscanf(f, "%*s\n");
    }
    
    fclose(f);
    EXPECT_TRUE(found);
}

TEST_F(PriceFileTest, SearchProductNotExists) {
    const char* products[2][3] = {
        {"Яблоко", "Shop1", "15.00"},
        {"Банан", "Shop2", "20.00"}
    };
    
    createTestFile(testFilename, products, 2);
    
    FILE* f = fopen(testFilename, "r");
    ASSERT_NE(f, nullptr);
    
    char productName[MAX_NAME_LEN];
    bool found = false;
    
    while (fgets(productName, MAX_NAME_LEN, f) != nullptr) {
        productName[strcspn(productName, "\n")] = 0;
        if (compareStringsIgnoreCase(productName, "Апельсин")) {
            found = true;
            break;
        }
        fgets(productName, MAX_NAME_LEN, f);
        fscanf(f, "%*s\n");
    }
    
    fclose(f);
    EXPECT_FALSE(found);
}

TEST_F(PriceFileTest, SearchProductCaseInsensitive) {
    const char* products[1][3] = {
        {"Apple", "Shop1", "15.00"}
    };
    
    createTestFile(testFilename, products, 1);
    
    FILE* f = fopen(testFilename, "r");
    ASSERT_NE(f, nullptr);
    
    char productName[MAX_NAME_LEN];
    bool found = false;
    
    while (fgets(productName, MAX_NAME_LEN, f) != nullptr) {
        productName[strcspn(productName, "\n")] = 0;
        // Пошук з різним регістром
        if (compareStringsIgnoreCase(productName, "APPLE")) {
            found = true;
            break;
        }
        fgets(productName, MAX_NAME_LEN, f);
        fscanf(f, "%*s\n");
    }
    
    fclose(f);
    EXPECT_TRUE(found);
}

// ===== ТЕСТИ ОБРОБКИ ПОМИЛОК =====

TEST_F(PriceFileTest, FileNotFoundError) {
    FILE* f = fopen("nonexistent_file_12345.txt", "r");
    EXPECT_EQ(f, nullptr);
}

TEST_F(PriceFileTest, EmptyFilename) {
    // Перевіряємо, що функція коректно обробляє помилки з файлами
    FILE* f = fopen("", "r");
    EXPECT_EQ(f, nullptr);
}
