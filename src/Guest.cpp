/*
 * Guest.cpp - Implementation of the Guest class
 */
#include "Guest.h"
using namespace std;

// Static member initialization
int Guest::nextGuestID = 1000;

// --- Constructors & Destructor ---

Guest::Guest() : guestID(nextGuestID++), tableNumber(0), currentOrderID(-1) {}

Guest::Guest(int table) : guestID(nextGuestID++), tableNumber(table), currentOrderID(-1) {}

Guest::~Guest() {}

// --- Getters ---

int Guest::getGuestID() const { return guestID; }
int Guest::getTableNumber() const { return tableNumber; }
int Guest::getCurrentOrderID() const { return currentOrderID; }

// --- Setters ---

void Guest::setTableNumber(int table) { tableNumber = table; }
void Guest::setCurrentOrderID(int orderID) { currentOrderID = orderID; }

// --- Display ---

void Guest::displayInfo() const
{
    cout << "  Guest #" << guestID << " | Table: " << tableNumber << endl;
}
