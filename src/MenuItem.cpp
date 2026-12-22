#include <iostream>
#include <string>
#include "MenuItem.h"
using namespace std;

// MenuItem::MenuItem(){}
MenuItem::MenuItem()
{
    id = 0;
    name = "Empty";
    category = "Empty";
    description = "Empty";
    price = 0.0;
    // availability = true ;
}
MenuItem::~MenuItem() {}

MenuItem::MenuItem(int idValue, string type, string defin, string desc, double amount, bool aval = true)
{
    id = idValue;
    name = type;
    category = defin;
    description = desc;
    price = amount;
    availability = aval;
}

// setters
void MenuItem::setID(int idValue) { id = idValue; }
void MenuItem::setname(string sendname) { name = sendname; }
void MenuItem::setCaterory(string def) { category = def; }
void MenuItem::setDescription(string defin) { description = defin; }
void MenuItem::setPrice(double amount) { price = amount; }
void MenuItem::setavailability(bool aval) { availability = aval; }
void MenuItem::setData(int i, string n, string c, double p)
{
    id = i;
    name = n;
    category = c;
    price = p;
}

// getters
int MenuItem::getId() const { return id; }
string MenuItem::getNameItem() const { return name; }
string MenuItem::getCategory() const { return category; }
string MenuItem::getDescription() const { return description; }
double MenuItem::getPrice() const { return price; }
bool MenuItem::isavailability() const { return availability; }

void MenuItem::Getdetails() const
{
    cout << "Dish Id " << id << " Dish name " << name
         << " category is " << category
         << " Description " << description
         << " Price " << price << " $ "
         << " availability " << (availability ? "Available" : "Not available")
         << endl;
}

void MenuItem::UpdateDetails(string n, string type, string def, double amount)
{

    name = n;
    category = type;
    description = def;
    price = amount;
    // availability = aval;

    cout << "updated id : " << endl;
    display();
}

void MenuItem::display() const
{
    cout << name << " " << category << " " << price << " ";
    cout << (availability ? "available" : "not aval") << endl;
}
