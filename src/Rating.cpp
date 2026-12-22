/*
 * Rating.cpp - Implementation of the Rating class
 */
#include "Rating.h"
#include <stdexcept>
using namespace std;

// --- Constructors & Destructor ---

Rating::Rating()
    : orderID(0), customerName(""), rating(0), feedback("") {}

Rating::Rating(int oID, const string &cName, int r, const string &fb)
    : orderID(oID), customerName(cName), rating(r), feedback(fb)
{
    if (r < 1 || r > 5)
    {
        throw invalid_argument("Rating must be between 1 and 5.");
    }
}

Rating::~Rating() {}

// --- Display ---

void Rating::displayRating() const
{
    cout << "  Order #" << orderID << " | By: " << customerName << " | ";
    for (int i = 0; i < rating; i++)
        cout << "*";
    for (int i = rating; i < 5; i++)
        cout << ".";
    cout << " (" << rating << "/5)" << endl;
    if (!feedback.empty())
    {
        cout << "    Feedback: " << feedback << endl;
    }
}

// --- Getters ---

int Rating::getOrderID() const { return orderID; }
string Rating::getCustomerName() const { return customerName; }
int Rating::getRating() const { return rating; }
string Rating::getFeedback() const { return feedback; }

// --- Setters ---

void Rating::setRating(int r)
{
    if (r < 1 || r > 5)
    {
        throw invalid_argument("Rating must be between 1 and 5.");
    }
    rating = r;
}

void Rating::setFeedback(const string &fb) { feedback = fb; }
