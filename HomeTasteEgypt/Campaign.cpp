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
 *  File   : Campaign.cpp
 *  Purpose: Implementation of Campaign.
 * =============================================================================
 */
#include "Campaign.h"

#include <iostream>
#include <iomanip>

Campaign::Campaign()
    : campaignId(0), name(""), type(CampaignType::NONE), defaultDiscountPercent(0.0)
{
}

Campaign::Campaign(int campaignId, const std::string& name, CampaignType type,
                   double defaultDiscountPercent)
    : campaignId(campaignId), name(name), type(type), defaultDiscountPercent(0.0)
{
    setDefaultDiscountPercent(defaultDiscountPercent);   // invalid value -> 0
}

void Campaign::displayCampaign() const
{
    std::cout << std::fixed << std::setprecision(2)
              << "Campaign #" << campaignId << " | " << std::left << std::setw(10) << name
              << std::right << " | Type: " << std::left << std::setw(8)
              << campaignTypeToString(type) << std::right
              << " | Default discount: " << defaultDiscountPercent << "%\n";
}

int Campaign::getCampaignId() const { return campaignId; }
std::string Campaign::getName() const { return name; }
CampaignType Campaign::getType() const { return type; }
double Campaign::getDefaultDiscountPercent() const { return defaultDiscountPercent; }

void Campaign::setName(const std::string& newName) { name = newName; }
void Campaign::setType(CampaignType newType) { type = newType; }

bool Campaign::setDefaultDiscountPercent(double percent)
{
    if (percent < 0.0 || percent > 100.0)
    {
        return false;
    }
    defaultDiscountPercent = percent;
    return true;
}
