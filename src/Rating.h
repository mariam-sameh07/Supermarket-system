/*
 * Rating.h - Customer feedback and rating for orders (Bonus)
 * =============================================================
 * OOP Concepts: Encapsulation
 */
#pragma once
#include <string>
#include <iostream>

class Rating
{
private:
    int orderID;
    std::string customerName;
    int rating; // 1-5 stars
    std::string feedback;

public:
    Rating();
    Rating(int oID, const std::string &cName, int r,
           const std::string &fb);
    ~Rating();

    // Display
    void displayRating() const;

    // Getters
    int getOrderID() const;
    std::string getCustomerName() const;
    int getRating() const;
    std::string getFeedback() const;

    // Setters
    void setRating(int r);
    void setFeedback(const std::string &fb);
};
