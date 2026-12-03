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
 *  File   : Order.cpp
 *  Purpose: Implementation of Order.
 * =============================================================================
 */
#include "Order.h"

#include <iomanip>
#include "Customer.h"   // real headers are included in the .cpp only
#include "Chef.h"
#include "Campaign.h"

// The static counter is declared in Order.h and defined exactly once here.
int Order::totalOrders = 0;

Order::Order()
    : orderId(0), customer(nullptr), chef(nullptr), campaign(nullptr), details(),
      foodCategory(FoodCategory::KOSHARI), orderValueEGP(0.0), discountPercent(0.0),
      customerRating(0.0), status(OrderStatus::PENDING)
{
    ++totalOrders;
}

Order::Order(int orderId, Customer* customer, Chef* chef, Campaign* campaign,
             const DeliveryDetails& details, FoodCategory foodCategory,
             double orderValueEGP, double discountPercent)
    : orderId(orderId), customer(customer), chef(chef), campaign(campaign),
      details(details), foodCategory(foodCategory),
      orderValueEGP(orderValueEGP < 0.0 ? 0.0 : orderValueEGP),
      discountPercent(discountPercent), customerRating(0.0),
      status(OrderStatus::PENDING)
{
    // Keep the discount inside 0..100 even if a caller passes a bad value.
    if (this->discountPercent < 0.0)   this->discountPercent = 0.0;
    if (this->discountPercent > 100.0) this->discountPercent = 100.0;
    ++totalOrders;
}

// The order only points to its customer, chef and campaign, so it deletes
// nothing. The DeliveryDetails member is destroyed automatically.
Order::~Order()
{
}

double Order::calculateDiscountAmount() const
{
    return orderValueEGP * discountPercent / 100.0;
}

double Order::calculateFinalValue() const
{
    return orderValueEGP - calculateDiscountAmount();
}

void Order::markDelivered(double rating, double deliveryTimeMin)
{
    if (status != OrderStatus::PENDING)
    {
        return;
    }
    customerRating = rating;
    details.setDeliveryTimeMin(deliveryTimeMin);
    status = OrderStatus::DELIVERED;
}

void Order::cancel()
{
    if (status != OrderStatus::PENDING)
    {
        return;
    }
    status = OrderStatus::CANCELLED;
}

bool Order::operator==(const Order& other) const
{
    return customer == other.customer
        && chef == other.chef
        && orderValueEGP == other.orderValueEGP
        && details == other.details;          // uses DeliveryDetails::operator==
}

bool Order::operator>(const Order& other) const
{
    return calculateFinalValue() > other.calculateFinalValue();
}

std::ostream& operator<<(std::ostream& out, const Order& order)
{
    const std::string customerName = (order.customer != nullptr) ? order.customer->getName() : "N/A";
    const std::string chefName = (order.chef != nullptr) ? order.chef->getName() : "N/A";

    out << std::fixed << std::setprecision(2)
        << "Order #" << order.orderId
        << " | Customer: " << customerName
        << " | Chef: " << chefName
        << " | Category: " << foodCategoryToString(order.foodCategory)
        << " | Discount: " << order.discountPercent << "%"
        << " | Final value: " << order.calculateFinalValue() << " EGP"
        << " | Status: " << orderStatusToString(order.status);
    return out;
}

int Order::getTotalOrders() { return totalOrders; }

int Order::getOrderId() const { return orderId; }
Customer* Order::getCustomer() const { return customer; }
Chef* Order::getChef() const { return chef; }
Campaign* Order::getCampaign() const { return campaign; }
DeliveryDetails Order::getDetails() const { return details; }
FoodCategory Order::getFoodCategory() const { return foodCategory; }
double Order::getOrderValueEGP() const { return orderValueEGP; }
double Order::getDiscountPercent() const { return discountPercent; }
double Order::getCustomerRating() const { return customerRating; }
OrderStatus Order::getStatus() const { return status; }
