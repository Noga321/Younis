/*
 * =============================================================================
 *  CS211 / SCS213 - C++ OOP Term Project | Version 4: HomeTaste Egypt
 *  Homemade Food Delivery System
 *
 *  Team members (full name - ID):
 *    1. <Student Full Name 1> - <ID1>
 *    2. <Student Full Name 2> - <ID2>
 *    3. <Student Full Name 3> - <ID3>
 *    4. <Student Full Name 4> - <ID4>
 *    5. <Student Full Name 5> - <ID5>
 *
 *  File   : Customer.h
 *  Purpose: Declaration of Customer, the middle level of the user hierarchy.
 * =============================================================================
 */
#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include "User.h"

// A regular customer who orders homemade food.
// Tracks how many orders were delivered, the loyalty points earned and the
// total money spent. Points and order recording are virtual so that
// VipCustomer can change the loyalty rule (R8) without any type checks.
class Customer : public User
{
private:
    int ordersPlaced;       // number of DELIVERED orders recorded
    int loyaltyPoints;      // whole loyalty points earned
    double totalSpentEGP;   // sum of final values of delivered orders

public:
    Customer();
    Customer(int userId, const std::string& name, const std::string& area);
    virtual ~Customer();

    // Overrides of the pure virtual functions of User.
    void displayInfo() const override;
    std::string getRole() const override;   // "Customer"

    // 1 loyalty point for every full 10 EGP of the amount.
    virtual int calculatePoints(double amount) const;

    // Records one delivered order: adds the amount to the total spent, counts
    // the order and adds calculatePoints(amount) to the loyalty points.
    virtual void recordOrder(double amount);

    // Total spent divided by orders placed (0 when there are no orders).
    double getAverageSpend() const;

    // Getters
    int getOrdersPlaced() const;
    int getLoyaltyPoints() const;
    double getTotalSpentEGP() const;
};

#endif // CUSTOMER_H
