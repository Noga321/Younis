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
 *  File   : Customer.cpp
 *  Purpose: Implementation of Customer.
 * =============================================================================
 */
#include "Customer.h"

#include <iostream>
#include <iomanip>

Customer::Customer() : User(), ordersPlaced(0), loyaltyPoints(0), totalSpentEGP(0.0)
{
}

Customer::Customer(int userId, const std::string& name, const std::string& area)
    : User(userId, name, area), ordersPlaced(0), loyaltyPoints(0), totalSpentEGP(0.0)
{
}

Customer::~Customer()
{
}

// Prints the customer's details. getRole() is virtual, so a VipCustomer that
// reuses this function shows "VIP" automatically.
void Customer::displayInfo() const
{
    std::cout << std::fixed << std::setprecision(2)
              << "[" << getRole() << "] #" << userId << " " << name
              << " (" << area << ")\n"
              << "    Orders delivered: " << ordersPlaced
              << " | Loyalty points: " << loyaltyPoints
              << " | Total spent: " << totalSpentEGP << " EGP"
              << " | Average spend: " << getAverageSpend() << " EGP\n";
}

std::string Customer::getRole() const
{
    return "Customer";
}

// Whole points only: 59.9 EGP -> 5 points, 9.99 EGP -> 0 points.
int Customer::calculatePoints(double amount) const
{
    if (amount <= 0.0)
    {
        return 0;
    }
    return static_cast<int>(amount / 10.0);
}

void Customer::recordOrder(double amount)
{
    totalSpentEGP += amount;
    ++ordersPlaced;
    loyaltyPoints += calculatePoints(amount);   // virtual call (R8)
}

double Customer::getAverageSpend() const
{
    if (ordersPlaced == 0)
    {
        return 0.0;   // avoid dividing by zero
    }
    return totalSpentEGP / ordersPlaced;
}

int Customer::getOrdersPlaced() const { return ordersPlaced; }
int Customer::getLoyaltyPoints() const { return loyaltyPoints; }
double Customer::getTotalSpentEGP() const { return totalSpentEGP; }
