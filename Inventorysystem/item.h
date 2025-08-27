#pragma once
#include <iostream>
#include <string>

using namespace std;

struct Item {
    string name_;
    int price_ = 0;
    void PrintInfo() const {
        cout << "[이름: " << name_ << ", 가격: " << price_ << "G]\n";
    }
    int GetPrice() const { return price_; }
};

inline bool compareItemsByPrice(const Item& a, const Item& b) {
    return a.GetPrice() < b.GetPrice();
}