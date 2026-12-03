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
 *  File   : VipCustomer.h
 *  Purpose: Declaration of VipCustomer, the special (third) level of the user
 *           hierarchy.
 * =============================================================================
 */
#ifndef VIPCUSTOMER_H
#define VIPCUSTOMER_H

#include <string>
#include "Customer.h"

// A VIP customer: earns double loyalty points and 2% cashback on every
// delivered order. Both rules are implemented by overriding the virtual
// functions that Customer already implements.
class VipCustomer : public Customer
{
private:
    double cashbackEGP;   // cashback balance, starts at 0

public:
    VipCustomer();
    VipCustomer(int userId, const std::string& name, const std::string& area);

    // Converting constructor: builds a VIP from an existing Customer (copying
    // its ID, name, area and history) plus the VIP's own extra data.
    VipCustomer(const Customer& customer, double initialCashbackEGP = 0.0);

    virtual ~VipCustomer();

    void displayInfo() const override;
    std::string getRole() const override;              // "VIP"
    int calculatePoints(double amount) const override; // 2 points per 10 EGP
    void recordOrder(double amount) override;          // + 2% cashback

    double getCashbackEGP() const;
};

#endif // VIPCUSTOMER_H
