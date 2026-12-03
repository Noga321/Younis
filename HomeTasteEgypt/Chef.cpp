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
 *  File   : Chef.cpp
 *  Purpose: Implementation of Chef (dynamic order book, big three, operators).
 * =============================================================================
 */
#include "Chef.h"

#include <iomanip>
#include "Order.h"   // real header included in the .cpp only

namespace
{
    const int INITIAL_ORDER_CAPACITY = 2;
}

Chef::Chef()
    : chefId(0), name(""), specialty(FoodCategory::KOSHARI), completedOrders(0),
      cumulativeRating(0.0), totalEarningsEGP(0.0), orderBook(nullptr),
      orderCount(0), orderCapacity(INITIAL_ORDER_CAPACITY)
{
    orderBook = new Order*[orderCapacity];
    for (int i = 0; i < orderCapacity; ++i)
    {
        orderBook[i] = nullptr;
    }
}

Chef::Chef(int chefId, const std::string& name, FoodCategory specialty)
    : chefId(chefId), name(name), specialty(specialty), completedOrders(0),
      cumulativeRating(0.0), totalEarningsEGP(0.0), orderBook(nullptr),
      orderCount(0), orderCapacity(INITIAL_ORDER_CAPACITY)
{
    orderBook = new Order*[orderCapacity];
    for (int i = 0; i < orderCapacity; ++i)
    {
        orderBook[i] = nullptr;
    }
}

// Copy constructor: a NEW array is created and the pointers are copied into
// it, so the two chefs never share the same array (the orders themselves are
// shared because the chef does not own them).
Chef::Chef(const Chef& other)
    : chefId(other.chefId), name(other.name), specialty(other.specialty),
      completedOrders(other.completedOrders), cumulativeRating(other.cumulativeRating),
      totalEarningsEGP(other.totalEarningsEGP), orderBook(nullptr),
      orderCount(other.orderCount), orderCapacity(other.orderCapacity)
{
    orderBook = new Order*[orderCapacity];
    for (int i = 0; i < orderCapacity; ++i)
    {
        orderBook[i] = (i < orderCount) ? other.orderBook[i] : nullptr;
    }
}

// Copy assignment with self-assignment check. The new array is built before
// the old one is released, so the object is never left without an array.
Chef& Chef::operator=(const Chef& other)
{
    if (this == &other)
    {
        return *this;
    }

    Order** newBook = new Order*[other.orderCapacity];
    for (int i = 0; i < other.orderCapacity; ++i)
    {
        newBook[i] = (i < other.orderCount) ? other.orderBook[i] : nullptr;
    }
    delete[] orderBook;   // free only the array, never the orders

    orderBook = newBook;
    orderCount = other.orderCount;
    orderCapacity = other.orderCapacity;
    chefId = other.chefId;
    name = other.name;
    specialty = other.specialty;
    completedOrders = other.completedOrders;
    cumulativeRating = other.cumulativeRating;
    totalEarningsEGP = other.totalEarningsEGP;
    return *this;
}

// The chef owns the array only: delete[] the array, not the orders.
Chef::~Chef()
{
    delete[] orderBook;
}

void Chef::growOrderBook()
{
    const int newCapacity = orderCapacity * 2;
    Order** bigger = new Order*[newCapacity];
    for (int i = 0; i < newCapacity; ++i)
    {
        bigger[i] = (i < orderCount) ? orderBook[i] : nullptr;
    }
    delete[] orderBook;
    orderBook = bigger;
    orderCapacity = newCapacity;
}

bool Chef::addOrder(Order* order)
{
    if (order == nullptr || hasOrder(order))
    {
        return false;
    }
    if (orderCount == orderCapacity)
    {
        growOrderBook();
    }
    orderBook[orderCount] = order;
    ++orderCount;
    return true;
}

bool Chef::removeOrder(Order* order)
{
    if (order == nullptr)
    {
        return false;
    }
    for (int i = 0; i < orderCount; ++i)
    {
        if (orderBook[i] == order)
        {
            // Shift the remaining pointers one place to the left.
            for (int j = i; j < orderCount - 1; ++j)
            {
                orderBook[j] = orderBook[j + 1];
            }
            --orderCount;
            orderBook[orderCount] = nullptr;
            return true;
        }
    }
    return false;
}

bool Chef::hasOrder(const Order* order) const
{
    for (int i = 0; i < orderCount; ++i)
    {
        if (orderBook[i] == order)
        {
            return true;
        }
    }
    return false;
}

Chef& Chef::operator+=(Order* order)
{
    addOrder(order);
    return *this;
}

Chef& Chef::operator-=(Order* order)
{
    removeOrder(order);
    return *this;
}

void Chef::recordDelivery(double netAmount, double rating)
{
    ++completedOrders;
    totalEarningsEGP += netAmount;
    cumulativeRating += rating;
}

double Chef::getAverageRating() const
{
    if (completedOrders == 0)
    {
        return 0.0;   // avoid dividing by zero (rule R10)
    }
    return cumulativeRating / completedOrders;
}

void Chef::displayChef() const
{
    std::cout << std::fixed << std::setprecision(2)
              << "Chef #" << chefId << " " << name
              << " (specialty: " << foodCategoryToString(specialty) << ")\n"
              << "    Completed orders: " << completedOrders
              << " | Average rating: " << getAverageRating()
              << " | Earnings: " << totalEarningsEGP << " EGP"
              << " | Order book: " << orderCount << "/" << orderCapacity << " slots used\n";
}

std::ostream& operator<<(std::ostream& out, const Chef& chef)
{
    out << std::fixed << std::setprecision(2)
        << "Chef #" << chef.chefId
        << " | " << chef.name
        << " | Specialty: " << foodCategoryToString(chef.specialty)
        << " | Avg rating: " << chef.getAverageRating()
        << " | Earnings: " << chef.totalEarningsEGP << " EGP"
        << " | Order book: [";
    for (int i = 0; i < chef.orderCount; ++i)
    {
        if (i > 0)
        {
            out << ", ";
        }
        out << chef.orderBook[i]->getOrderId();
    }
    out << "]";
    return out;
}

int Chef::getChefId() const { return chefId; }
std::string Chef::getName() const { return name; }
FoodCategory Chef::getSpecialty() const { return specialty; }
int Chef::getCompletedOrders() const { return completedOrders; }
double Chef::getCumulativeRating() const { return cumulativeRating; }
double Chef::getTotalEarningsEGP() const { return totalEarningsEGP; }
int Chef::getOrderCount() const { return orderCount; }
int Chef::getOrderCapacity() const { return orderCapacity; }

Order* Chef::getOrderAt(int index) const
{
    if (index < 0 || index >= orderCount)
    {
        return nullptr;
    }
    return orderBook[index];
}

void Chef::setName(const std::string& newName) { name = newName; }
void Chef::setSpecialty(FoodCategory newSpecialty) { specialty = newSpecialty; }
