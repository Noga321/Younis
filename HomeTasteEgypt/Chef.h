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
 *  File   : Chef.h
 *  Purpose: Declaration of Chef, the container class. A chef owns a dynamic
 *           array of Order pointers (the order book) but not the orders.
 * =============================================================================
 */
#ifndef CHEF_H
#define CHEF_H

#include <iostream>
#include <string>
#include "Enums.h"

// Forward declaration: Chef and Order point to each other.
class Order;

// A home chef. The order book is a raw dynamic array of non-owning Order
// pointers that starts with capacity 2 and doubles whenever it is full.
// The chef owns the array itself (delete[] in the destructor) but never
// deletes the orders: the controller owns them.
class Chef
{
private:
    int chefId;
    std::string name;
    FoodCategory specialty;
    int completedOrders;        // DELIVERED orders only (rule R10)
    double cumulativeRating;    // sum of ratings of delivered orders
    double totalEarningsEGP;    // sum of final values of delivered orders
    Order** orderBook;          // owned array of non-owning pointers
    int orderCount;             // used slots
    int orderCapacity;          // allocated slots (starts at 2)

    // Creates an array of double the capacity, copies the pointers and
    // deletes the old array.
    void growOrderBook();

public:
    Chef();
    Chef(int chefId, const std::string& name, FoodCategory specialty);

    // Big three: deep copy of the pointer array (the orders are shared).
    Chef(const Chef& other);
    Chef& operator=(const Chef& other);
    ~Chef();

    // Adds an order; false if it is nullptr or already in the book.
    bool addOrder(Order* order);
    // Removes an order and shifts the remaining pointers; false if not found.
    bool removeOrder(Order* order);
    // True if the order is currently in the book.
    bool hasOrder(const Order* order) const;

    Chef& operator+=(Order* order);   // calls addOrder, returns *this
    Chef& operator-=(Order* order);   // calls removeOrder, returns *this

    // Called once per delivered order (rule R6).
    void recordDelivery(double netAmount, double rating);

    // Cumulative rating / completed orders (0 if no completed orders).
    double getAverageRating() const;

    // Prints a short multi-line summary of the chef.
    void displayChef() const;

    // ID, name, specialty, average rating, earnings and the IDs of the orders
    // in the order book.
    friend std::ostream& operator<<(std::ostream& out, const Chef& chef);

    // Getters
    int getChefId() const;
    std::string getName() const;
    FoodCategory getSpecialty() const;
    int getCompletedOrders() const;
    double getCumulativeRating() const;
    double getTotalEarningsEGP() const;
    int getOrderCount() const;
    int getOrderCapacity() const;
    Order* getOrderAt(int index) const;   // nullptr if the index is invalid

    // Setters
    void setName(const std::string& newName);
    void setSpecialty(FoodCategory newSpecialty);
};

#endif // CHEF_H
