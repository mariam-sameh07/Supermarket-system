/*
 * RegisteredCustomer.h - Registered customer with login and loyalty points
 * =========================================================================
 * Inherits from User class
 * OOP Concepts: Inheritance, Polymorphism (overrides getDetails/getRole)
 */
#pragma once
#include "User.h"
#include "DynamicArray.h"
#include <string>

class RegisteredCustomer : public User
{
private:
    std::string contactNumber;
    std::string email;
    int loyaltyPoints;
    DynamicArray<int> orderHistory;

public:
    RegisteredCustomer();
    RegisteredCustomer(int id, const std::string &name, const std::string &pass,
                       const std::string &contact, const std::string &mail, int points = 0);
    ~RegisteredCustomer() override;

    // Required methods
    void placeOrder(int orderID);
    void viewOrderHistory() const;
    void getDetails() const override;
    void updateDetails(const std::string &newName, const std::string &newContact,
                       const std::string &newEmail);

    // Role identification (Polymorphism)
    std::string getRole() const override;

    // Loyalty points
    void updateLoyaltyPoints(int points);
    int getLoyaltyPoints() const;

    // Getters
    std::string getContactNumber() const;
    std::string getEmail() const;
    const DynamicArray<int> &getOrderHistory() const;

    // Setters
    void setContactNumber(const std::string &c);
    void setEmail(const std::string &e);
    void setOrderHistory(const DynamicArray<int> &history);
};
