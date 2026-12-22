/*
 * Guest.h - Walk-in guest customer (no login required)
 * ======================================================
 * OOP Concepts: Encapsulation, Static members
 */
#pragma once
#include <string>
#include <iostream>

class Guest {
private:
    int guestID;
    int tableNumber;
    int currentOrderID;
    static int nextGuestID;

public:
    Guest();
    Guest(int table);
    ~Guest();

    // Getters
    int getGuestID() const;
    int getTableNumber() const;
    int getCurrentOrderID() const;

    // Setters
    void setTableNumber(int table);
    void setCurrentOrderID(int orderID);

    // Display
    void displayInfo() const;
};
