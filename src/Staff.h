/*
 * Staff.h - Staff member who manages orders and payments
 * ========================================================
 * Inherits from User class
 * OOP Concepts: Inheritance, Polymorphism
 */
#pragma once
#include "User.h"
#include <string>

class Staff : public User
{
public:
    Staff();
    Staff(int id, const std::string &name, const std::string &pass);
    ~Staff() override;

    // Polymorphic methods
    void getDetails() const override;
    std::string getRole() const override;
};
