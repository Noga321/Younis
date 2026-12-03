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
 *  File   : HomeTasteSystem.h
 *  Purpose: Declaration of HomeTasteSystem, the controller. It owns every
 *           Customer, VipCustomer, Chef, Campaign and Order and runs the menu.
 * =============================================================================
 */
#ifndef HOMETASTESYSTEM_H
#define HOMETASTESYSTEM_H

#include <string>
#include "Enums.h"

// Forward declarations: the controller stores only pointers.
class User;
class Customer;
class Chef;
class Campaign;
class Order;

// The controller of the application.
// It owns four fixed-capacity arrays of pointers and every object they point
// to: each object is created with new here and deleted in the destructor.
// Every business rule is checked BEFORE any data is changed, and the related
// objects (chef, customer, order) are updated exactly once per action.
class HomeTasteSystem
{
private:
    // Capacities of the fixed arrays (not static: the project allows exactly
    // two static members, in User and in Order).
    const int customerCapacity;   // 1000
    const int campaignCapacity;   // 50
    const int chefCapacity;       // 100
    const int orderCapacity;      // 5000

    Customer** customers;   // Customer and VipCustomer objects (owned)
    Campaign** campaigns;   // owned
    Chef** chefs;           // owned
    Order** orders;         // owned

    int customerCount;
    int campaignCount;
    int chefCount;
    int orderCount;

    // Automatic IDs, starting at 1 (rule C1).
    int nextCustomerId;
    int nextCampaignId;
    int nextChefId;
    int nextOrderId;

    // ----- internal helpers -----
    void showMenu() const;
    bool addCampaign(const std::string& name, CampaignType type, double discountPercent);
    // Calls displayInfo() through a base-class pointer (polymorphism).
    void printUser(const User* user) const;

    // Input helpers: they never crash on bad input (rule C4). The read*
    // functions return false when the text is not a valid number.
    std::string readLine(const std::string& prompt) const;
    bool readInt(const std::string& prompt, int& value) const;
    bool readDouble(const std::string& prompt, double& value) const;
    bool readChoice(const std::string& prompt, int minValue, int maxValue, int& value) const;

    // Lookups by ID used by the menu actions (nullptr if not found).
    Customer* findCustomerById(int customerId) const;
    Chef* findChefById(int chefId) const;
    Campaign* findCampaignById(int campaignId) const;

public:
    // Creates the arrays and the four default campaigns.
    HomeTasteSystem();
    // Deletes every owned object, then the arrays.
    ~HomeTasteSystem();

    // The controller owns raw pointers, so copying it would cause double
    // deletes. Copying is therefore disabled. (Assignment is already
    // impossible because the capacity members are const.)
    HomeTasteSystem(const HomeTasteSystem&) = delete;

    // Runs the console menu until the user chooses Exit.
    void run();

    // Finder functions: return nullptr when nothing is found (rule C2).
    Customer* findCustomer(const std::string& name) const;
    Chef* findChef(const std::string& name) const;
    Order* findOrder(int orderId) const;
    Campaign* findCampaign(CampaignType type) const;

    // Menu actions (options 1 to 10).
    void registerCustomer();
    void registerChef();
    void placeOrder();
    void deliverOrder();
    void cancelOrder();
    void compareOrders() const;
    void viewCampaigns() const;
    void viewChefs() const;
    void viewOrders() const;
    void displayAllCustomers() const;
};

#endif // HOMETASTESYSTEM_H
