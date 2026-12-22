#pragma once
#include<string>
#include "DynamicArray.h"
#include "MenuItem.h"
using namespace std;

class Menu
{
private:
    DynamicArray<MenuItem> items;
    int nextItemId;

public:
    Menu();
    ~Menu();
    void loadFromFile(string);
    void savetoFile(string);

    void addItem(const MenuItem &);
    void removeItem(int);
    void resetAllIds();
    int getnextid() const;

    // search ItemP
    MenuItem *searchbynum(int);
    const MenuItem *searchbynum(int) const;
    void displayByCategory(string);
    void displayMenu();

    const DynamicArray<MenuItem> &getItems() const;
    int getItemCount() const;
};

// g++ main.cpp ../MenuItem/MenuItem.cpp -o app