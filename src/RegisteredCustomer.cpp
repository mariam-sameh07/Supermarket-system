/*
 * RegisteredCustomer.cpp - Implementation of RegisteredCustomer
 */
#include "RegisteredCustomer.h"
#include <iostream>
using namespace std;

// --- Constructors & Destructor ---

RegisteredCustomer::RegisteredCustomer()
    : User(), contactNumber(""), email(""), loyaltyPoints(0) {}

RegisteredCustomer::RegisteredCustomer(int id, const string &name, const string &pass,
                                       const string &contact, const string &mail, int points)
    : User(id, name, pass), contactNumber(contact),
      email(mail), loyaltyPoints(points) {}

RegisteredCustomer::~RegisteredCustomer() {}

// --- Required Methods ---

void RegisteredCustomer::placeOrder(int orderID)
{
    orderHistory.push_back(orderID);
    updateLoyaltyPoints(10);
    cout << "  Order #" << orderID << " placed successfully!" << endl;
    cout << "  You earned 10 loyalty points! Total: " << loyaltyPoints << endl;
}

void RegisteredCustomer::viewOrderHistory() const
{
    cout << "\n  --- Order History for " << getName() << " ---" << endl;
    if (orderHistory.isEmpty())
    {
        cout << "  No orders found." << endl;
        return;
    }
    cout << "  Order IDs: ";
    for (int i = 0; i < orderHistory.getSize(); i++)
    {
        cout << "#" << orderHistory[i];
        if (i < orderHistory.getSize() - 1)
            cout << ", ";
    }
    cout << endl;
    cout << "  Total orders placed: " << orderHistory.getSize() << endl;
}

void RegisteredCustomer::getDetails() const
{
    cout << "\n  --- Customer Details ---" << endl;
    cout << "  User ID:      " << getUserID() << endl;
    cout << "  Name:         " << getName() << endl;
    cout << "  Contact:      " << contactNumber << endl;
    cout << "  Email:        " << email << endl;
    cout << "  Loyalty Pts:  " << loyaltyPoints << endl;
    cout << "  Total Orders: " << orderHistory.getSize() << endl;
}

void RegisteredCustomer::updateDetails(const string &newName, const string &newContact,
                                       const string &newEmail)
{
    if (!newName.empty())
        setName(newName);
    if (!newContact.empty())
        contactNumber = newContact;
    if (!newEmail.empty())
        email = newEmail;
    cout << "  Details updated successfully!" << endl;
}

// --- Polymorphic Methods ---

string RegisteredCustomer::getRole() const { return "Customer"; }

// --- Loyalty Points ---

void RegisteredCustomer::updateLoyaltyPoints(int points)
{
    loyaltyPoints += points;
    if (loyaltyPoints < 0)
        loyaltyPoints = 0;
}

int RegisteredCustomer::getLoyaltyPoints() const { return loyaltyPoints; }

// --- Getters ---

string RegisteredCustomer::getContactNumber() const { return contactNumber; }
string RegisteredCustomer::getEmail() const { return email; }
const DynamicArray<int> &RegisteredCustomer::getOrderHistory() const { return orderHistory; }

// --- Setters ---

void RegisteredCustomer::setContactNumber(const string &c) { contactNumber = c; }
void RegisteredCustomer::setEmail(const string &e) { email = e; }
void RegisteredCustomer::setOrderHistory(const DynamicArray<int> &history) { orderHistory = history; }
