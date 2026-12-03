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
 *  File   : User.cpp
 *  Purpose: Implementation of the abstract base class User.
 * =============================================================================
 */
#include "User.h"

// The static counter is declared in User.h and defined exactly once here.
int User::totalUsers = 0;

User::User() : userId(0), name(""), area("")
{
    ++totalUsers;
}

User::User(int userId, const std::string& name, const std::string& area)
    : userId(userId), name(name), area(area)
{
    ++totalUsers;
}

User::User(const User& other)
    : userId(other.userId), name(other.name), area(other.area)
{
    ++totalUsers;
}

User::~User()
{
    --totalUsers;
}

int User::getUserId() const { return userId; }
std::string User::getName() const { return name; }
std::string User::getArea() const { return area; }

void User::setName(const std::string& newName) { name = newName; }
void User::setArea(const std::string& newArea) { area = newArea; }

int User::getTotalUsers() { return totalUsers; }
