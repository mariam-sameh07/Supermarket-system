/*
 * Admin.cpp - Implementation of the Admin class
 */
#include "Admin.h"
#include <iostream>
using namespace std;

// --- Constructors & Destructor ---

Admin::Admin() : User() {}

Admin::Admin(int id, const string &name, const string &pass)
    : User(id, name, pass) {}

Admin::~Admin() {}

// --- Polymorphic Methods ---

void Admin::getDetails() const
{
    cout << "\n  --- Admin Details ---" << endl;
    cout << "  User ID:  " << getUserID() << endl;
    cout << "  Name:     " << getName() << endl;
    cout << "  Role:     Administrator" << endl;
}

string Admin::getRole() const { return "Admin"; }
