/*
 * Order.h - Represents a customer order
 * ========================================
 * Status: Pending -> In Preparation -> Ready -> Served
 * OOP Concepts: Encapsulation, Composition (contains MenuItems)
 */
#pragma once
#include <string>
#include <iostream>
#include "MenuItem.h"
#include "DynamicArray.h"

class Order
{
private:
    int orderID;
    std::string customerName;
    DynamicArray<MenuItem> items;
    std::string status;
    double totalPrice;
    std::string orderType;

public:
    Order();
    Order(int id, const std::string &custName, const std::string &type);
    ~Order();

    // Order operations
    void addItem(const MenuItem &item);
    void removeItem(int itemID);
    double calculateTotal();
    void displayOrder() const;

    // Status management
    void updateStatus(const std::string &newStatus);

    // Getters
    int getOrderID() const;
    std::string getCustomerName() const;
    std::string getStatus() const;
    double getTotalPrice() const;
    std::string getOrderType() const;
    const DynamicArray<MenuItem> &getItems() const;
    int getItemCount() const;

    // Setters
    void setOrderID(int id);
    void setCustomerName(const std::string &name);
    void setTotalPrice(double p);
    void setStatus(const std::string &s);
    void setOrderType(const std::string &type);

};
