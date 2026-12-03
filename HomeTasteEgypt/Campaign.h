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
 *  File   : Campaign.h
 *  Purpose: Declaration of Campaign, the catalogue class (Ramadan, Eid, ...).
 * =============================================================================
 */
#ifndef CAMPAIGN_H
#define CAMPAIGN_H

#include <string>
#include "Enums.h"

// A marketing campaign with a default discount that is used when the user
// does not type a discount for an order (rule R3).
class Campaign
{
private:
    int campaignId;
    std::string name;
    CampaignType type;
    double defaultDiscountPercent;   // always between 0 and 100

public:
    Campaign();
    Campaign(int campaignId, const std::string& name, CampaignType type,
             double defaultDiscountPercent);

    // Prints one line with the campaign's ID, name, type and default discount.
    void displayCampaign() const;

    // Getters
    int getCampaignId() const;
    std::string getName() const;
    CampaignType getType() const;
    double getDefaultDiscountPercent() const;

    // Setters. The discount setter rejects values outside 0..100 and returns
    // false in that case (the old value is kept).
    void setName(const std::string& newName);
    void setType(CampaignType newType);
    bool setDefaultDiscountPercent(double percent);
};

#endif // CAMPAIGN_H
