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
 *  File   : Order.h
 *  Purpose: Declaration of Order, the event class. An order points to its
 *           Customer, Chef and Campaign (aggregation) and owns its
 *           DeliveryDetails (composition).
 * =============================================================================
 */
#ifndef ORDER_H
#define ORDER_H

#include <iostream>
#include <string>
#include "Enums.h"
#include "DeliveryDetails.h"   // full type needed: stored by value

// Forward declarations: Order only stores pointers to these classes.
// (Chef and Order point to each other, so including Chef.h here would create
// a circular include.)
class Customer;
class Chef;
class Campaign;

// One food order. Its status starts as PENDING and can change only once,
// to DELIVERED or CANCELLED (rule R5). The order never deletes the customer,
// chef or campaign it points to: the controller owns them.
class Order
{
private:
    int orderId;
    Customer* customer;        // non-owning
    Chef* chef;                // non-owning
    Campaign* campaign;        // non-owning
    DeliveryDetails details;   // composition: part of the order
    FoodCategory foodCategory;
    double orderValueEGP;      // > 0 (rule R2)
    double discountPercent;    // 0..100 (rule R3)
    double customerRating;     // 1.0..5.0 after delivery, 0 before
    OrderStatus status;

    static int totalOrders;    // number of Order objects created

public:
    Order();
    Order(int orderId, Customer* customer, Chef* chef, Campaign* campaign,
          const DeliveryDetails& details, FoodCategory foodCategory,
          double orderValueEGP, double discountPercent);
    ~Order();

    // orderValueEGP * discountPercent / 100
    double calculateDiscountAmount() const;
    // orderValueEGP - discount amount (rule R7)
    double calculateFinalValue() const;

    // Stores the rating and delivery time and sets the status to DELIVERED.
    // Does nothing if the order is not PENDING (rule R5).
    void markDelivered(double rating, double deliveryTimeMin);
    // Sets the status to CANCELLED. Does nothing if the order is not PENDING.
    void cancel();

    // Same customer, same chef, same order value and equal delivery details.
    bool operator==(const Order& other) const;
    // Compares the final values (after discount).
    bool operator>(const Order& other) const;
    // ID, customer name, chef name, category, discount, final value, status.
    friend std::ostream& operator<<(std::ostream& out, const Order& order);

    static int getTotalOrders();

    // Getters
    int getOrderId() const;
    Customer* getCustomer() const;
    Chef* getChef() const;
    Campaign* getCampaign() const;
    DeliveryDetails getDetails() const;
    FoodCategory getFoodCategory() const;
    double getOrderValueEGP() const;
    double getDiscountPercent() const;
    double getCustomerRating() const;
    OrderStatus getStatus() const;
};

#endif // ORDER_H
