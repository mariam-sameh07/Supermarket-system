/*
 * Order.cpp - Implementation of the Order class
 */
#include "Order.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>
using namespace std;

// --- Constructors & Destructor ---

Order::Order()
    : orderID(0), customerName(""), status("Pending"),
      totalPrice(0.0), orderType("Dine-in") {}

Order::Order(int id, const string &custName, const string &type)
    : orderID(id), customerName(custName), status("Pending"),
      totalPrice(0.0), orderType(type)
{
}
    
Order::~Order() {}

// --- Order Operations ---

void Order::addItem(const MenuItem &item)
{
    if (!item.isavailability())
    {
        throw runtime_error("Item '" + item.getNameItem() + "' is currently unavailable.");
    }
    items.push_back(item);
    calculateTotal();
}

void Order::removeItem(int itemID)
{
    bool found = false;
    for (int i = 0; i < items.getSize(); i++)
    {
        if (items[i].getId() == itemID)
        {
            items.erase(i);
            found = true;
            break;
        }
    }
    if (!found)
    {
        throw runtime_error("Item ID " + to_string(itemID) + " not found in this order.");
    }
    calculateTotal();
}

double Order::calculateTotal()
{
    totalPrice = 0.0;
    for (int i = 0; i < items.getSize(); i++)
    {
        totalPrice += items[i].getPrice();
    }
    return totalPrice;
}

void Order::displayOrder() const
{
    cout << "\n  +------------------------------------------+" << endl;
    cout << "  |         ORDER #" << setw(4) << setfill('0') << orderID
         << setfill(' ') << "                     |" << endl;
    cout << "  +------------------------------------------+" << endl;
    cout << "  | Customer: " << left << setw(30) << customerName << " |" << endl;
    cout << "  | Type:     " << setw(30) << orderType << " |" << endl;
    cout << "  | Status:   " << setw(30) << status << " |" << endl;
    cout << "  +------------------------------------------+" << endl;
    cout << "  | Items:                                   |" << endl;
    for (int i = 0; i < items.getSize(); i++)
    {
        string line = "  - " + items[i].getNameItem();
        cout << "  | " << left << setw(26) << line
             << "$" << right << setw(7) << fixed << setprecision(2) << items[i].getPrice()
             << "      |" << endl;
    }
    cout << "  +------------------------------------------+" << endl;
    cout << "  | TOTAL: $" << right << setw(7) << fixed << setprecision(2) << totalPrice
         << "                          |" << endl;
    cout << "  +------------------------------------------+" << endl;
}

void Order::updateStatus(const string &newStatus)
{
    if (newStatus != "Pending" && newStatus != "In Preparation" &&
        newStatus != "Ready" && newStatus != "Served")
    {
        throw invalid_argument("Invalid order status: " + newStatus);
    }
    status = newStatus;
}

// --- Getters ---

int Order::getOrderID() const { return orderID; }
string Order::getCustomerName() const { return customerName; }
string Order::getStatus() const { return status; }
double Order::getTotalPrice() const { return totalPrice; }
string Order::getOrderType() const { return orderType; }
const DynamicArray<MenuItem> &Order::getItems() const { return items; }
int Order::getItemCount() const { return items.getSize(); }

// --- Setters ---

void Order::setOrderID(int id) { orderID = id; }
void Order::setCustomerName(const string &name) { customerName = name; }
void Order::setTotalPrice(double p) { totalPrice = p; }
void Order::setStatus(const string &s) { status = s; }
void Order::setOrderType(const string &type) { orderType = type; }


