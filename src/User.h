/*
 * User.h - Base class for all system users
 * ==========================================
 * OOP Concepts: Encapsulation, Abstraction, Polymorphism (virtual methods)
 */
#pragma once
#include <string>
#include <iostream>

class User
{
private:
    int userID;
    std::string name;
    std::string password;

public:
    User();
    User(int id, const std::string &n, const std::string &pass);
    virtual ~User();

    // Getters
    int getUserID() const;
    std::string getName() const;
    std::string getPassword() const;

    // Setters
    void setUserID(int id);
    void setName(const std::string &n);
    void setPassword(const std::string &pass);

    // Virtual methods for polymorphism
    virtual void getDetails() const;
    virtual std::string getRole() const;

    // Login verification
    bool login(const std::string &n, const std::string &pass) const;
};
