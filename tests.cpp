#include <gtest/gtest.h>
#include <cstring>
#include "price.h"

class PriceTest : public ::testing::Test {
protected:
    Price prices[MAX_SIZE];
    int count = 0;

    void SetUp() override {
        count = 0;
    }
};

// Тест для порівняння рядків без урахування регістру
TEST_F(PriceTest, CompareStringsIgnoreCaseIdentical) {
    EXPECT_TRUE(compareStringsIgnoreCase("Apple", "Apple"));
    EXPECT_TRUE(compareStringsIgnoreCase("APPLE", "apple"));
    EXPECT_TRUE(compareStringsIgnoreCase("ApPlE", "aPpLe"));
}

TEST_F(PriceTest, CompareStringsIgnoreCaseDifferent) {
    EXPECT_FALSE(compareStringsIgnoreCase("Apple", "Orange"));
    EXPECT_FALSE(compareStringsIgnoreCase("Test", "Testing"));
    EXPECT_FALSE(compareStringsIgnoreCase("A", "B"));
}

TEST_F(PriceTest, CompareStringsIgnoreCaseEmpty) {
    EXPECT_TRUE(compareStringsIgnoreCase("", ""));
    EXPECT_FALSE(compareStringsIgnoreCase("", "Test"));
    EXPECT_FALSE(compareStringsIgnoreCase("Test", ""));
}

// Тест для сортування за назвою магазину
TEST_F(PriceTest, SortByStoreName) {
    count = 3;
    
    strcpy(prices[0].productName, "Яблоко");
    strcpy(prices[0].storeName, "Zastavka");
    prices[0].cost = 15.0;
    
    strcpy(prices[1].productName, "Банан");
    strcpy(prices[1].storeName, "Atome");
    prices[1].cost = 20.0;
    
    strcpy(prices[2].productName, "Апельсин");
    strcpy(prices[2].storeName, "Metro");
    prices[2].cost = 25.0;
    
    sortByStoreName(prices, count);
    
    EXPECT_STREQ(prices[0].storeName, "Atome");
    EXPECT_STREQ(prices[1].storeName, "Metro");
    EXPECT_STREQ(prices[2].storeName, "Zastavka");
}

// Тест для сортування із однаковими магазинами
TEST_F(PriceTest, SortBySameStoreName) {
    count = 2;
    
    strcpy(prices[0].productName, "Товар1");
    strcpy(prices[0].storeName, "Shop");
    prices[0].cost = 10.0;
    
    strcpy(prices[1].productName, "Товар2");
    strcpy(prices[1].storeName, "Shop");
    prices[1].cost = 20.0;
    
    sortByStoreName(prices, count);
    
    EXPECT_STREQ(prices[0].storeName, "Shop");
    EXPECT_STREQ(prices[1].storeName, "Shop");
}

// Тест сортування з одним елементом
TEST_F(PriceTest, SortSingleElement) {
    count = 1;
    
    strcpy(prices[0].productName, "Товар");
    strcpy(prices[0].storeName, "Shop");
    prices[0].cost = 15.0;
    
    sortByStoreName(prices, count);
    
    EXPECT_STREQ(prices[0].storeName, "Shop");
    EXPECT_STREQ(prices[0].productName, "Товар");
    EXPECT_EQ(prices[0].cost, 15.0);
}

// Тест для пошуку товару
TEST_F(PriceTest, SearchProductExists) {
    count = 2;
    
    strcpy(prices[0].productName, "Яблоко");
    strcpy(prices[0].storeName, "Shop1");
    prices[0].cost = 15.0;
    
    strcpy(prices[1].productName, "Банан");
    strcpy(prices[1].storeName, "Shop2");
    prices[1].cost = 20.0;
    
    // Перевіряємо, що можемо знайти товар у масиві
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (compareStringsIgnoreCase(prices[i].productName, "Яблоко")) {
            found = true;
            EXPECT_STREQ(prices[i].storeName, "Shop1");
            EXPECT_EQ(prices[i].cost, 15.0);
            break;
        }
    }
    EXPECT_TRUE(found);
}

// Тест для пошуку неіснуючого товару
TEST_F(PriceTest, SearchProductNotExists) {
    count = 2;
    
    strcpy(prices[0].productName, "Яблоко");
    strcpy(prices[0].storeName, "Shop1");
    prices[0].cost = 15.0;
    
    strcpy(prices[1].productName, "Банан");
    strcpy(prices[1].storeName, "Shop2");
    prices[1].cost = 20.0;
    
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (compareStringsIgnoreCase(prices[i].productName, "Апельсин")) {
            found = true;
            break;
        }
    }
    EXPECT_FALSE(found);
}



// Тест для перевірки структури
TEST_F(PriceTest, StructureFields) {
    strcpy(prices[0].productName, "Товар");
    strcpy(prices[0].storeName, "Магазин");
    prices[0].cost = 99.99;
    
    EXPECT_STREQ(prices[0].productName, "Товар");
    EXPECT_STREQ(prices[0].storeName, "Магазин");
    EXPECT_EQ(prices[0].cost, 99.99);
}


// Тест для сортування у зворотному порядку
TEST_F(PriceTest, SortReverseOrder) {
    count = 3;
    
    strcpy(prices[0].productName, "Товар1");
    strcpy(prices[0].storeName, "ZOO");
    prices[0].cost = 10.0;
    
    strcpy(prices[1].productName, "Товар2");
    strcpy(prices[1].storeName, "YOO");
    prices[1].cost = 20.0;
    
    strcpy(prices[2].productName, "Товар3");
    strcpy(prices[2].storeName, "XOO");
    prices[2].cost = 30.0;
    
    sortByStoreName(prices, count);
    
    EXPECT_STREQ(prices[0].storeName, "XOO");
    EXPECT_STREQ(prices[1].storeName, "YOO");
    EXPECT_STREQ(prices[2].storeName, "ZOO");
}
