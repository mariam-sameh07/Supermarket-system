/*
 * CafeSystem.h - Main system controller
 * ========================================
 * Orchestrates the entire cafe ordering system.
 * OOP Concepts: Composition, Abstraction
 */
#pragma once
#include "Menu.h"
#include "Order.h"
#include "Admin.h"
#include "Staff.h"
#include "RegisteredCustomer.h"
#include "Guest.h"
#include "Rating.h"
#include "DynamicArray.h"
#include <string>

class CafeSystem
{
private:
    Menu menu;
    DynamicArray<Order> orders;
    DynamicArray<Admin> admins;
    DynamicArray<Staff> staffMembers;
    DynamicArray<RegisteredCustomer> customers;
    DynamicArray<Rating> ratings;
    int nextOrderID;
    int nextUserID;

    // Data file paths
    std::string dataDir;

    // Input validation helpers
    int getValidInt(const std::string &message);
    std::string getValidString(const std::string &message);
    double getValidDouble(const std::string &message);
    void clearInput();
    void pauseScreen();

    // UI
    void showMainMenu() const;
    void showBanner() const;

    // Panel methods
    void adminPanel(Admin &admin);
    void staffPanel(Staff &staff);
    void customerPanel(RegisteredCustomer &customer);
    void guestPanel();

    // Admin operations
    void adminAddMenuItem();
    void adminRemoveMenuItem();
    void adminAddCustomer();
    void adminRemoveCustomer();
    void adminViewAllOrders() const;
    void adminViewSalesReport() const;
    void adminViewAllCustomers() const;
    void adminToggleAvailability();

    // Staff operations
    void staffViewActiveOrders() const;
    void staffUpdateOrderStatus();
    void staffProcessPayment();

    // Order operations
    Order createOrder(const std::string &customerName, const std::string &type);
    void addItemsToOrder(Order &order);

    // Rating operations
    void submitRating(const std::string &customerName);

    // File I/O
    void loadAllData();
    void saveAllData();
    void loadUsers(const std::string &filename);
    void saveUsers(const std::string &filename) const;
    void loadOrders(const std::string &filename);
    void saveOrders(const std::string &filename) const;
    void loadRatings(const std::string &filename);
    void saveRatings(const std::string &filename) const;

    // Find helpers
    Order *findOrder(int orderID);

public:
    CafeSystem();
    ~CafeSystem();

    void run();
};
