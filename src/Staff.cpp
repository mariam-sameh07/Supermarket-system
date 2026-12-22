/*
 * Staff.cpp - Implementation of the Staff class
 */
#include "Staff.h"
#include <iostream>
using namespace std;

// --- Constructors & Destructor ---

Staff::Staff() : User() {}

Staff::Staff(int id, const string &name, const string &pass)
    : User(id, name, pass) {}

Staff::~Staff() {}

// --- Polymorphic Methods ---

void Staff::getDetails() const
{
    cout << "\n  --- Staff Details ---" << endl;
    cout << "  User ID:  " << getUserID() << endl;
    cout << "  Name:     " << getName() << endl;
    cout << "  Role:     Staff" << endl;
}

string Staff::getRole() const { return "Staff"; }
