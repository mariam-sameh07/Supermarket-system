#pragma once
#include <string>
using namespace std;

class MenuItem
{
private:
    int id;
    string name;
    string category;
    string description;
    double price;
    bool availability = true;

public:
    MenuItem();
    ~MenuItem();
    MenuItem(int, string, string, string, double, bool aval);
    // SETTERS
    void setID(int id);
    void setname(string name);
    void setCaterory(string def);
    void setDescription(string defin);
    void setPrice(double amount);
    void setavailability(bool aval);
    void setData(int i, string n, string, double p);
    // GETTERS
    int getId() const;
    string getNameItem() const;
    string getCategory() const;
    string getDescription() const;
    double getPrice() const;
    bool isavailability() const;

    // GetsDetails
    void Getdetails() const;
    // updats details
    void UpdateDetails(string, string, string, double);
    // Display
    void display() const;
};