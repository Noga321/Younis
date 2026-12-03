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
 *  File   : HomeTasteSystem.cpp
 *  Purpose: Implementation of the controller: finders, business rules R1-R10
 *           and C1-C4, and the 11-option console menu.
 * =============================================================================
 */
#include "HomeTasteSystem.h"

#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

#include "User.h"
#include "Customer.h"
#include "VipCustomer.h"
#include "Chef.h"
#include "Campaign.h"
#include "Order.h"
#include "DeliveryDetails.h"

// Small text helpers visible only inside this file.
namespace
{
    // Removes spaces, tabs and carriage returns from both ends of the text.
    std::string trim(const std::string& text)
    {
        const std::string blanks = " \t\r\n";
        const std::string::size_type first = text.find_first_not_of(blanks);
        if (first == std::string::npos)
        {
            return "";
        }
        const std::string::size_type last = text.find_last_not_of(blanks);
        return text.substr(first, last - first + 1);
    }

    // Case-insensitive comparison, so "Ahmed" and "ahmed" count as the same
    // name for the uniqueness rule (R1).
    bool sameText(const std::string& a, const std::string& b)
    {
        return toUpperText(a) == toUpperText(b);
    }

    // Converts the whole text to an int. Returns false for empty text, extra
    // characters ("12abc") or numbers that are out of range.
    bool parseInt(const std::string& text, int& value)
    {
        if (text.empty())
        {
            return false;
        }
        try
        {
            std::size_t used = 0;
            const int parsed = std::stoi(text, &used);
            if (used != text.size())
            {
                return false;
            }
            value = parsed;
            return true;
        }
        catch (...)   // std::invalid_argument or std::out_of_range
        {
            return false;
        }
    }

    // Converts the whole text to a finite double ("nan" and "inf" rejected).
    bool parseDouble(const std::string& text, double& value)
    {
        if (text.empty())
        {
            return false;
        }
        try
        {
            std::size_t used = 0;
            const double parsed = std::stod(text, &used);
            if (used != text.size())
            {
                return false;
            }
            const double biggest = std::numeric_limits<double>::max();
            if (parsed != parsed || parsed > biggest || parsed < -biggest)
            {
                return false;   // NaN or infinity
            }
            value = parsed;
            return true;
        }
        catch (...)
        {
            return false;
        }
    }
}

// =============================================================================
//  Construction / destruction
// =============================================================================

HomeTasteSystem::HomeTasteSystem()
    : customerCapacity(1000), campaignCapacity(50), chefCapacity(100), orderCapacity(5000),
      customers(nullptr), campaigns(nullptr), chefs(nullptr), orders(nullptr),
      customerCount(0), campaignCount(0), chefCount(0), orderCount(0),
      nextCustomerId(1), nextCampaignId(1), nextChefId(1), nextOrderId(1)
{
    customers = new Customer*[customerCapacity];
    campaigns = new Campaign*[campaignCapacity];
    chefs = new Chef*[chefCapacity];
    orders = new Order*[orderCapacity];

    // One campaign per CampaignType.
    addCampaign("None", CampaignType::NONE, 0.0);
    addCampaign("Ramadan", CampaignType::RAMADAN, 15.0);
    addCampaign("Eid", CampaignType::EID, 10.0);
    addCampaign("Weekend", CampaignType::WEEKEND, 5.0);
}

HomeTasteSystem::~HomeTasteSystem()
{
    for (int i = 0; i < orderCount; ++i)
    {
        delete orders[i];
    }
    for (int i = 0; i < chefCount; ++i)
    {
        delete chefs[i];        // Chef's destructor frees only its array
    }
    for (int i = 0; i < customerCount; ++i)
    {
        delete customers[i];    // virtual destructor: VIPs are destroyed correctly
    }
    for (int i = 0; i < campaignCount; ++i)
    {
        delete campaigns[i];
    }

    delete[] orders;
    delete[] chefs;
    delete[] customers;
    delete[] campaigns;
}

bool HomeTasteSystem::addCampaign(const std::string& name, CampaignType type,
                                  double discountPercent)
{
    if (campaignCount >= campaignCapacity)
    {
        std::cout << "System full: no room for another campaign.\n";
        return false;
    }
    if (findCampaign(type) != nullptr)
    {
        return false;   // only one campaign per type
    }
    campaigns[campaignCount] = new Campaign(nextCampaignId, name, type, discountPercent);
    ++campaignCount;
    ++nextCampaignId;
    return true;
}

// =============================================================================
//  Finder functions (return nullptr when nothing is found)
// =============================================================================

Customer* HomeTasteSystem::findCustomer(const std::string& name) const
{
    for (int i = 0; i < customerCount; ++i)
    {
        if (sameText(customers[i]->getName(), name))
        {
            return customers[i];
        }
    }
    return nullptr;
}

Chef* HomeTasteSystem::findChef(const std::string& name) const
{
    for (int i = 0; i < chefCount; ++i)
    {
        if (sameText(chefs[i]->getName(), name))
        {
            return chefs[i];
        }
    }
    return nullptr;
}

Order* HomeTasteSystem::findOrder(int orderId) const
{
    for (int i = 0; i < orderCount; ++i)
    {
        if (orders[i]->getOrderId() == orderId)
        {
            return orders[i];
        }
    }
    return nullptr;
}

Campaign* HomeTasteSystem::findCampaign(CampaignType type) const
{
    for (int i = 0; i < campaignCount; ++i)
    {
        if (campaigns[i]->getType() == type)
        {
            return campaigns[i];
        }
    }
    return nullptr;
}

Customer* HomeTasteSystem::findCustomerById(int customerId) const
{
    for (int i = 0; i < customerCount; ++i)
    {
        if (customers[i]->getUserId() == customerId)
        {
            return customers[i];
        }
    }
    return nullptr;
}

Chef* HomeTasteSystem::findChefById(int chefId) const
{
    for (int i = 0; i < chefCount; ++i)
    {
        if (chefs[i]->getChefId() == chefId)
        {
            return chefs[i];
        }
    }
    return nullptr;
}

Campaign* HomeTasteSystem::findCampaignById(int campaignId) const
{
    for (int i = 0; i < campaignCount; ++i)
    {
        if (campaigns[i]->getCampaignId() == campaignId)
        {
            return campaigns[i];
        }
    }
    return nullptr;
}

// =============================================================================
//  Input helpers
// =============================================================================

std::string HomeTasteSystem::readLine(const std::string& prompt) const
{
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line))
    {
        return "";   // end of input: the caller treats it as invalid
    }
    return trim(line);
}

bool HomeTasteSystem::readInt(const std::string& prompt, int& value) const
{
    return parseInt(readLine(prompt), value);
}

bool HomeTasteSystem::readDouble(const std::string& prompt, double& value) const
{
    return parseDouble(readLine(prompt), value);
}

bool HomeTasteSystem::readChoice(const std::string& prompt, int minValue, int maxValue,
                                 int& value) const
{
    int number = 0;
    if (!readInt(prompt, number) || number < minValue || number > maxValue)
    {
        return false;
    }
    value = number;
    return true;
}

// =============================================================================
//  Polymorphic display
// =============================================================================

// Receives any kind of user through a base-class pointer; the virtual call
// runs Customer::displayInfo or VipCustomer::displayInfo as appropriate.
void HomeTasteSystem::printUser(const User* user) const
{
    if (user != nullptr)
    {
        user->displayInfo();
    }
}

// =============================================================================
//  Menu
// =============================================================================

void HomeTasteSystem::showMenu() const
{
    std::cout << "\n=============== HomeTaste Egypt ===============\n"
              << "  1. Register Customer\n"
              << "  2. Register Chef\n"
              << "  3. Place New Order\n"
              << "  4. Deliver an Order\n"
              << "  5. Cancel an Order\n"
              << "  6. Compare Two Orders\n"
              << "  7. View Campaigns\n"
              << "  8. View Chefs\n"
              << "  9. View Orders\n"
              << " 10. View All Customers\n"
              << " 11. Exit\n"
              << "===============================================\n";
}

void HomeTasteSystem::run()
{
    std::cout << "Welcome to HomeTaste Egypt - homemade food across Cairo and Giza!\n";

    int choice = 0;
    do
    {
        showMenu();
        std::cout << "Enter your choice (1-11): ";
        if (!(std::cin >> choice))
        {
            if (std::cin.eof())
            {
                std::cout << "\nNo more input. Exiting.\n";
                break;   // the destructor still frees all memory
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            choice = 0;
        }
        else
        {
            std::cin.ignore(10000, '\n');   // drop the rest of the line before getline
        }

        std::cout << '\n';
        switch (choice)
        {
        case 1:  registerCustomer();     break;
        case 2:  registerChef();         break;
        case 3:  placeOrder();           break;
        case 4:  deliverOrder();         break;
        case 5:  cancelOrder();          break;
        case 6:  compareOrders();        break;
        case 7:  viewCampaigns();        break;
        case 8:  viewChefs();            break;
        case 9:  viewOrders();           break;
        case 10: displayAllCustomers();  break;
        case 11: std::cout << "Thank you for using HomeTaste Egypt. Goodbye!\n"; break;
        default: std::cout << "Invalid choice. Please enter a number from 1 to 11.\n"; break;
        }
    } while (choice != 11);
}

// =============================================================================
//  Option 1: Register Customer
// =============================================================================

void HomeTasteSystem::registerCustomer()
{
    std::cout << "--- Register Customer ---\n";
    if (customerCount >= customerCapacity)   // C3
    {
        std::cout << "System full: cannot register more than " << customerCapacity
                  << " customers.\n";
        return;
    }

    const std::string name = readLine("Customer name: ");
    if (name.empty())
    {
        std::cout << "Error: the name cannot be empty.\n";
        return;
    }
    if (findCustomer(name) != nullptr)   // R1
    {
        std::cout << "Error (R1): a customer named \"" << name << "\" already exists.\n";
        return;
    }

    const std::string area = readLine("Home area: ");
    if (area.empty())
    {
        std::cout << "Error: the area cannot be empty.\n";
        return;
    }

    int type = 0;
    if (!readChoice("Customer type (1 = Regular, 2 = VIP): ", 1, 2, type))
    {
        std::cout << "Error: please enter 1 or 2.\n";
        return;
    }

    // All checks passed: create the object and only then use the next ID.
    Customer* customer = nullptr;
    if (type == 1)
    {
        customer = new Customer(nextCustomerId, name, area);
    }
    else
    {
        // A VIP is built from a regular customer with the converting
        // constructor; the temporary regular customer is destroyed at the end
        // of this block.
        Customer regular(nextCustomerId, name, area);
        customer = new VipCustomer(regular);
    }

    customers[customerCount] = customer;
    ++customerCount;
    ++nextCustomerId;

    std::cout << "Customer registered successfully:\n";
    printUser(customer);
}

// =============================================================================
//  Option 2: Register Chef
// =============================================================================

void HomeTasteSystem::registerChef()
{
    std::cout << "--- Register Chef ---\n";
    if (chefCount >= chefCapacity)   // C3
    {
        std::cout << "System full: cannot register more than " << chefCapacity << " chefs.\n";
        return;
    }

    const std::string name = readLine("Chef name: ");
    if (name.empty())
    {
        std::cout << "Error: the name cannot be empty.\n";
        return;
    }
    if (findChef(name) != nullptr)   // R1
    {
        std::cout << "Error (R1): a chef named \"" << name << "\" already exists.\n";
        return;
    }

    int specialty = 0;
    if (!readChoice("Specialty (1 = KOSHARI, 2 = MAHSHI, 3 = SEAFOOD): ", 1, 3, specialty))
    {
        std::cout << "Error: please enter a number from 1 to 3.\n";
        return;
    }

    Chef* chef = new Chef(nextChefId, name, stringToFoodCategory(std::to_string(specialty)));
    chefs[chefCount] = chef;
    ++chefCount;
    ++nextChefId;

    std::cout << "Chef registered successfully:\n";
    chef->displayChef();
}

// =============================================================================
//  Option 3: Place New Order
// =============================================================================

void HomeTasteSystem::placeOrder()
{
    std::cout << "--- Place New Order ---\n";
    if (orderCount >= orderCapacity)   // C3
    {
        std::cout << "System full: cannot store more than " << orderCapacity << " orders.\n";
        return;
    }
    if (customerCount == 0 || chefCount == 0)
    {
        std::cout << "You need at least one customer and one chef before placing an order.\n";
        return;
    }

    // ---- customer, chef and campaign (C2) ----
    int customerId = 0;
    if (!readInt("Customer ID: ", customerId))
    {
        std::cout << "Error: the customer ID must be a whole number.\n";
        return;
    }
    Customer* customer = findCustomerById(customerId);
    if (customer == nullptr)
    {
        std::cout << "Customer with ID " << customerId << " was not found.\n";
        return;
    }

    int chefId = 0;
    if (!readInt("Chef ID: ", chefId))
    {
        std::cout << "Error: the chef ID must be a whole number.\n";
        return;
    }
    Chef* chef = findChefById(chefId);
    if (chef == nullptr)
    {
        std::cout << "Chef with ID " << chefId << " was not found.\n";
        return;
    }

    std::cout << std::fixed << std::setprecision(0) << "Campaigns:";
    for (int i = 0; i < campaignCount; ++i)
    {
        std::cout << "  " << campaigns[i]->getCampaignId() << " = " << campaigns[i]->getName()
                  << " (" << campaigns[i]->getDefaultDiscountPercent() << "%)";
    }
    std::cout << std::setprecision(2) << '\n';

    int campaignId = 0;
    if (!readInt("Campaign ID: ", campaignId))
    {
        std::cout << "Error: the campaign ID must be a whole number.\n";
        return;
    }
    Campaign* campaign = findCampaignById(campaignId);
    if (campaign == nullptr)
    {
        std::cout << "Campaign with ID " << campaignId << " was not found.\n";
        return;
    }

    // ---- delivery details (R4) ----
    DeliveryDetails details;
    const std::string area =
        readLine("Delivery area (Dokki, New Cairo, Shubra, Sheikh Zayed, Heliopolis): ");
    details.setArea(area);
    if (!details.isValid())
    {
        std::cout << "Error (R4): \"" << area << "\" is not a served area. Choose Dokki, "
                  << "New Cairo, Shubra, Sheikh Zayed or Heliopolis.\n";
        return;
    }
    int weatherChoice = 0;
    if (!readChoice("Weather (1 = CLEAR, 2 = HOT, 3 = DUSTY): ", 1, 3, weatherChoice))
    {
        std::cout << "Error: please enter a number from 1 to 3.\n";
        return;
    }
    details.setWeather(stringToWeatherCondition(std::to_string(weatherChoice)));

    // ---- category, value (R2) and discount (R3) ----
    int categoryChoice = 0;
    if (!readChoice("Food category (1 = KOSHARI, 2 = MAHSHI, 3 = SEAFOOD): ", 1, 3, categoryChoice))
    {
        std::cout << "Error: please enter a number from 1 to 3.\n";
        return;
    }
    const FoodCategory category = stringToFoodCategory(std::to_string(categoryChoice));

    double value = 0.0;
    if (!readDouble("Order value (EGP): ", value))
    {
        std::cout << "Error: the order value must be a number.\n";
        return;
    }
    if (value <= 0.0)
    {
        std::cout << "Error (R2): the order value must be greater than zero.\n";
        return;
    }

    double discount = campaign->getDefaultDiscountPercent();
    const std::string discountText =
        readLine("Discount % (0-100, press Enter for the campaign default): ");
    if (!discountText.empty())
    {
        if (!parseDouble(discountText, discount))
        {
            std::cout << "Error (R3): the discount must be a number.\n";
            return;
        }
        if (discount < 0.0 || discount > 100.0)
        {
            std::cout << "Error (R3): the discount must be between 0 and 100.\n";
            return;
        }
    }

    // ---- every rule passed: create the order and add it to the chef (R9) ----
    Order* order = new Order(nextOrderId, customer, chef, campaign, details, category,
                             value, discount);
    orders[orderCount] = order;
    ++orderCount;
    ++nextOrderId;
    *chef += order;

    std::cout << "Order placed successfully:\n" << *order << '\n'
              << "    Delivery: " << order->getDetails().toString() << '\n';
}

// =============================================================================
//  Option 4: Deliver an Order
// =============================================================================

void HomeTasteSystem::deliverOrder()
{
    std::cout << "--- Deliver an Order ---\n";
    int orderId = 0;
    if (!readInt("Order ID: ", orderId))
    {
        std::cout << "Error: the order ID must be a whole number.\n";
        return;
    }
    Order* order = findOrder(orderId);
    if (order == nullptr)
    {
        std::cout << "Order with ID " << orderId << " was not found.\n";
        return;
    }
    if (order->getStatus() != OrderStatus::PENDING)   // R5 + R6
    {
        std::cout << "Error (R5): order #" << orderId << " is already "
                  << orderStatusToString(order->getStatus()) << " and cannot change.\n";
        return;
    }

    double deliveryTime = 0.0;
    if (!readDouble("Delivery time (minutes): ", deliveryTime) || deliveryTime <= 0.0)
    {
        std::cout << "Error (R4): the delivery time must be a number greater than zero.\n";
        return;
    }
    double rating = 0.0;
    if (!readDouble("Customer rating (1.0 - 5.0): ", rating) || rating < 1.0 || rating > 5.0)
    {
        std::cout << "Error (R4): the rating must be a number from 1.0 to 5.0.\n";
        return;
    }

    Customer* customer = order->getCustomer();
    Chef* chef = order->getChef();
    if (customer == nullptr || chef == nullptr)
    {
        std::cout << "Error: order #" << orderId << " has no customer or chef.\n";
        return;
    }

    // Every rule passed: update the order, the chef and the customer exactly
    // once (R6). recordOrder is virtual, so VIP points and cashback are
    // applied without any type check (R8).
    const double finalValue = order->calculateFinalValue();
    const int pointsBefore = customer->getLoyaltyPoints();

    order->markDelivered(rating, deliveryTime);
    chef->recordDelivery(finalValue, rating);
    customer->recordOrder(finalValue);

    std::cout << "Order delivered:\n" << *order << '\n'
              << "    Delivery: " << order->getDetails().toString() << '\n'
              << "    " << customer->getName() << " earned "
              << (customer->getLoyaltyPoints() - pointsBefore) << " loyalty point(s).\n"
              << "Updated customer:\n";
    printUser(customer);
}

// =============================================================================
//  Option 5: Cancel an Order
// =============================================================================

void HomeTasteSystem::cancelOrder()
{
    std::cout << "--- Cancel an Order ---\n";
    int orderId = 0;
    if (!readInt("Order ID: ", orderId))
    {
        std::cout << "Error: the order ID must be a whole number.\n";
        return;
    }
    Order* order = findOrder(orderId);
    if (order == nullptr)
    {
        std::cout << "Order with ID " << orderId << " was not found.\n";
        return;
    }
    if (order->getStatus() != OrderStatus::PENDING)   // R5
    {
        std::cout << "Error (R5): order #" << orderId << " is already "
                  << orderStatusToString(order->getStatus()) << " and cannot be cancelled.\n";
        return;
    }

    order->cancel();
    Chef* chef = order->getChef();
    if (chef != nullptr)
    {
        *chef -= order;   // R9: a cancelled order leaves the order book
    }
    std::cout << "Order cancelled:\n" << *order << '\n';
}

// =============================================================================
//  Option 6: Compare Two Orders
// =============================================================================

void HomeTasteSystem::compareOrders() const
{
    std::cout << "--- Compare Two Orders ---\n";
    if (orderCount < 2)
    {
        std::cout << "At least two orders are needed for a comparison.\n";
        return;
    }

    int firstId = 0;
    int secondId = 0;
    if (!readInt("First order ID: ", firstId) || !readInt("Second order ID: ", secondId))
    {
        std::cout << "Error: order IDs must be whole numbers.\n";
        return;
    }
    if (firstId == secondId)
    {
        std::cout << "Please choose two different orders.\n";
        return;
    }
    const Order* first = findOrder(firstId);
    const Order* second = findOrder(secondId);
    if (first == nullptr || second == nullptr)
    {
        std::cout << "Order with ID " << (first == nullptr ? firstId : secondId)
                  << " was not found.\n";
        return;
    }

    std::cout << *first << '\n' << *second << '\n' << std::fixed << std::setprecision(2);
    if (*first > *second)
    {
        std::cout << "Order #" << firstId << " has the larger final value ("
                  << first->calculateFinalValue() << " EGP).\n";
    }
    else if (*second > *first)
    {
        std::cout << "Order #" << secondId << " has the larger final value ("
                  << second->calculateFinalValue() << " EGP).\n";
    }
    else
    {
        std::cout << "Both orders have the same final value ("
                  << first->calculateFinalValue() << " EGP).\n";
    }

    if (*first == *second)
    {
        std::cout << "Note: both orders have the same customer, chef, value and delivery details.\n";
    }
}

// =============================================================================
//  Options 7-10: views
// =============================================================================

void HomeTasteSystem::viewCampaigns() const
{
    std::cout << "--- Campaigns (" << campaignCount << ") ---\n";
    for (int i = 0; i < campaignCount; ++i)
    {
        campaigns[i]->displayCampaign();
    }
}

void HomeTasteSystem::viewChefs() const
{
    std::cout << "--- Chefs (" << chefCount << ") ---\n";
    if (chefCount == 0)
    {
        std::cout << "No chefs registered yet.\n";
        return;
    }
    for (int i = 0; i < chefCount; ++i)
    {
        std::cout << *chefs[i] << '\n';
    }
}

void HomeTasteSystem::viewOrders() const
{
    std::cout << "--- Orders (" << orderCount << ") ---\n";
    if (orderCount == 0)
    {
        std::cout << "No orders placed yet.\n";
        return;
    }
    for (int i = 0; i < orderCount; ++i)
    {
        std::cout << *orders[i] << '\n'
                  << "    Delivery: " << orders[i]->getDetails().toString();
        if (orders[i]->getStatus() == OrderStatus::DELIVERED)
        {
            std::cout << std::fixed << std::setprecision(1)
                      << " | Rating: " << orders[i]->getCustomerRating() << "/5"
                      << std::setprecision(2);
        }
        std::cout << '\n';
    }
    std::cout << "Total orders created: " << Order::getTotalOrders() << '\n';
}

void HomeTasteSystem::displayAllCustomers() const
{
    std::cout << "--- Customers (" << customerCount << ") ---\n";
    if (customerCount == 0)
    {
        std::cout << "No customers registered yet.\n";
        return;
    }
    for (int i = 0; i < customerCount; ++i)
    {
        printUser(customers[i]);   // Customer* -> const User* (base-class pointer)
    }
    std::cout << "Total users: " << User::getTotalUsers() << '\n';
}
