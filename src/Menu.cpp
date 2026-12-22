#include <iostream>
#include <fstream>
#include <sstream>
#include "Menu.h"

using namespace std;

// menu::menu(){}
Menu::Menu()
{
    nextItemId = 1;
}
Menu::~Menu() {}
void Menu::loadFromFile(string filename)
{
    ifstream file(filename);
    string line;

    while (getline(file, line))
    {
        //     if (line.empty() || line[0] == '[') {
        //     continue;
        // }
        stringstream ss(line);
        string idStr, name, cat, desc, priceStr, availStr;
        getline(ss, idStr, '|');
        getline(ss, name, '|');
        getline(ss, cat, '|');
        getline(ss, desc, '|');
        getline(ss, priceStr, '|');
        getline(ss, availStr, '|');

        int id = 0;
        stringstream(idStr) >> id;

        if (id > 0)
        {
            double price = 0.0;
            stringstream(priceStr) >> price;
            bool avail = (availStr == "1");

            MenuItem temp(id, name, cat, desc, price, avail);
            items.push_back(temp);
        }
    }
    resetAllIds();
}
void Menu::resetAllIds()
{
    for (int i = 0; i < items.getSize(); i++)
    {
        items[i].setID(i + 1);
    }
    nextItemId = items.getSize() + 1;
}

void Menu::savetoFile(string filename)
{
    ofstream file(filename);
    // if (!file.is_open()) { cout << "File not found!" << endl; }
    if (file.is_open())
    {
        for (int i = 0; i < items.getSize(); i++)
        {
            MenuItem current = items[i];
            file << current.getId() << "|"
                 << current.getNameItem() << "|"
                 << current.getCategory() << "|"
                 << current.getDescription() << "|"
                 << current.getPrice() << "|"
                 << (current.isavailability() ? "1" : "0") << endl;
        }
        file.close();
        cout << "Menu saved succssefuly to file " << endl;
    }
    else
    {
        cout << "unable to open the file for saving " << endl;
    }
}

void Menu::addItem(const MenuItem &newitem)
{
    items.push_back(newitem);
    nextItemId++;
    cout << "item added sucssefully" << newitem.getNameItem() << endl;
}

void Menu ::removeItem(int itemId)
{
    for (int i = 0; i < items.getSize(); i++)
    {
        if (items[i].getId() == itemId)
        {
            items.erase(i);
            resetAllIds();
            return;
        }
    }
}

int Menu::getnextid() const
{
    return nextItemId;
}

MenuItem *Menu::searchbynum(int id)
{
    cout << "search result by " << id << endl;
    for (int i = 0; i < items.getSize(); i++)
    {
        if (items[i].getId() == id)
        {
            return &items[i];
        }
    }
    cout << "no item found" << endl;
    return nullptr;
}

const MenuItem *Menu::searchbynum(int id) const
{
    for (int i = 0; i < items.getSize(); i++)
    {
        if (items[i].getId() == id)
        {
            return &items[i];
        }
    }
    return nullptr;
}

void Menu::displayMenu()
{
    if (items.getSize() == 0)
    {
        cout << "Menu is empty!" << endl;
        return;
    }
    cout << "========== MENU ==========" << endl;
    for (int i = 0; i < items.getSize(); i++)
    {
        cout << "ID: " << items[i].getId() << endl
             << "Name: " << items[i].getNameItem() << endl
             << "Category: " << items[i].getCategory() << endl
             << "Description: " << items[i].getDescription() << endl
             << "Price: " << items[i].getPrice() << endl
             << "Available: " << (items[i].isavailability() ? "Yes" : "No") << endl
             << "--------------------------" << endl;
    }
}

void Menu::displayByCategory(string category)
{
    cout << "========== " << category << " ==========" << endl;
    bool found = false;
    for (int i = 0; i < items.getSize(); i++)
    {
        if (items[i].getCategory() == category)
        {
            found = true;
            cout << "ID: " << items[i].getId() << endl
                 << "Name: " << items[i].getNameItem() << endl
                 << "Description: " << items[i].getDescription() << endl
                 << "Price: " << items[i].getPrice() << endl
                 << "Available: " << (items[i].isavailability() ? "Yes" : "No") << endl
                 << "--------------------------" << endl;
        }
    }
    if (!found)
        cout << "No items in this category!" << endl;
}
const DynamicArray<MenuItem> &Menu::getItems() const
{
    return items;
}

int Menu::getItemCount() const
{
    return items.getSize();
}