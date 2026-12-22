/*
 * Admin.h - Administrator with full system control
 * ===================================================
 * Inherits from User class
 * OOP Concepts: Inheritance, Polymorphism
 */
#pragma once
#include "User.h"
#include <string>

class Admin : public User {
public:
    Admin();
    Admin(int id, const std::string& name, const std::string& pass);
    ~Admin() override;

    // Polymorphic methods
    void getDetails() const override;
    std::string getRole() const override;
};
