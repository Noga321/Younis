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
 *  File   : VipCustomer.cpp
 *  Purpose: Implementation of VipCustomer.
 * =============================================================================
 */
#include "VipCustomer.h"

#include <iostream>
#include <iomanip>

VipCustomer::VipCustomer() : Customer(), cashbackEGP(0.0)
{
}

VipCustomer::VipCustomer(int userId, const std::string& name, const std::string& area)
    : Customer(userId, name, area), cashbackEGP(0.0)
{
}

VipCustomer::VipCustomer(const Customer& customer, double initialCashbackEGP)
    : Customer(customer), cashbackEGP(initialCashbackEGP < 0.0 ? 0.0 : initialCashbackEGP)
{
}

VipCustomer::~VipCustomer()
{
}

// Reuses the Customer output, then adds the VIP-only data.
void VipCustomer::displayInfo() const
{
    Customer::displayInfo();
    std::cout << std::fixed << std::setprecision(2)
              << "    Cashback balance: " << cashbackEGP << " EGP\n";
}

std::string VipCustomer::getRole() const
{
    return "VIP";
}

// 2 points for every full 10 EGP (twice the regular rate).
int VipCustomer::calculatePoints(double amount) const
{
    return 2 * Customer::calculatePoints(amount);
}

// The regular bookkeeping is done by Customer::recordOrder (which calls the
// overridden calculatePoints above), then 2% of the amount becomes cashback.
void VipCustomer::recordOrder(double amount)
{
    Customer::recordOrder(amount);
    cashbackEGP += amount * 0.02;
}

double VipCustomer::getCashbackEGP() const { return cashbackEGP; }
