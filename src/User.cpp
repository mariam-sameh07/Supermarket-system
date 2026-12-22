/*
 * User.cpp - Implementation of the User base class
 */
#include "User.h"
using namespace std;

// --- Constructors & Destructor ---

User::User() : userID(0), name(""), password("") {}

User::User(int id, const string &n, const string &pass)
    : userID(id), name(n), password(pass) {}

User::~User() {}

// --- Getters ---

int User::getUserID() const { return userID; }
string User::getName() const { return name; }
string User::getPassword() const { return password; }

// --- Setters ---

void User::setUserID(int id) { userID = id; }
void User::setName(const string &n) { name = n; }
void User::setPassword(const string &pass) { password = pass; }

// --- Virtual Methods ---

void User::getDetails() const
{
    cout << "User ID:  " << userID << endl;
    cout << "Name:     " << name << endl;
}

string User::getRole() const
{
    return "User";
}

// --- Login Verification ---

bool User::login(const string &n, const string &pass) const
{
    return (name == n && password == pass);
}
