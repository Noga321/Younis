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
 *  File   : Enums.h
 *  Purpose: The four enum class types used by the system, and for each one a
 *           function that turns it into text and a function that turns text
 *           (or a 1-based menu number) back into the enum.
 * =============================================================================
 */
#ifndef ENUMS_H
#define ENUMS_H

#include <string>

// Weather at the delivery location.
enum class WeatherCondition { CLEAR, HOT, DUSTY };

// Kind of homemade food a chef cooks / an order contains.
enum class FoodCategory { KOSHARI, MAHSHI, SEAFOOD };

// Marketing campaign a discount comes from.
enum class CampaignType { NONE, RAMADAN, EID, WEEKEND };

// Life cycle of an order: PENDING -> DELIVERED or PENDING -> CANCELLED.
enum class OrderStatus { PENDING, DELIVERED, CANCELLED };

// Returns an upper-case copy of text (ASCII only). Used so that the text-to-enum
// functions accept "hot", "Hot" and "HOT" alike.
inline std::string toUpperText(const std::string& text)
{
    std::string result = text;
    for (std::string::size_type i = 0; i < result.size(); ++i)
    {
        if (result[i] >= 'a' && result[i] <= 'z')
        {
            result[i] = static_cast<char>(result[i] - 'a' + 'A');
        }
    }
    return result;
}

// ----------------------------- WeatherCondition ------------------------------

inline std::string weatherConditionToString(WeatherCondition weather)
{
    switch (weather)
    {
    case WeatherCondition::CLEAR: return "CLEAR";
    case WeatherCondition::HOT:   return "HOT";
    case WeatherCondition::DUSTY: return "DUSTY";
    }
    return "UNKNOWN";
}

// Accepts a name ("HOT", case-insensitive) or a menu number ("1".."3").
// Unrecognised text gives the first value (CLEAR); callers validate input first.
inline WeatherCondition stringToWeatherCondition(const std::string& text)
{
    const std::string upper = toUpperText(text);
    if (upper == "2" || upper == "HOT")   return WeatherCondition::HOT;
    if (upper == "3" || upper == "DUSTY") return WeatherCondition::DUSTY;
    return WeatherCondition::CLEAR;
}

// ------------------------------- FoodCategory --------------------------------

inline std::string foodCategoryToString(FoodCategory category)
{
    switch (category)
    {
    case FoodCategory::KOSHARI: return "KOSHARI";
    case FoodCategory::MAHSHI:  return "MAHSHI";
    case FoodCategory::SEAFOOD: return "SEAFOOD";
    }
    return "UNKNOWN";
}

// Accepts a name or a menu number ("1".."3"); unrecognised text gives KOSHARI.
inline FoodCategory stringToFoodCategory(const std::string& text)
{
    const std::string upper = toUpperText(text);
    if (upper == "2" || upper == "MAHSHI")  return FoodCategory::MAHSHI;
    if (upper == "3" || upper == "SEAFOOD") return FoodCategory::SEAFOOD;
    return FoodCategory::KOSHARI;
}

// ------------------------------- CampaignType --------------------------------

inline std::string campaignTypeToString(CampaignType type)
{
    switch (type)
    {
    case CampaignType::NONE:    return "NONE";
    case CampaignType::RAMADAN: return "RAMADAN";
    case CampaignType::EID:     return "EID";
    case CampaignType::WEEKEND: return "WEEKEND";
    }
    return "UNKNOWN";
}

// Accepts a name or a menu number ("1".."4"); unrecognised text gives NONE.
inline CampaignType stringToCampaignType(const std::string& text)
{
    const std::string upper = toUpperText(text);
    if (upper == "2" || upper == "RAMADAN") return CampaignType::RAMADAN;
    if (upper == "3" || upper == "EID")     return CampaignType::EID;
    if (upper == "4" || upper == "WEEKEND") return CampaignType::WEEKEND;
    return CampaignType::NONE;
}

// -------------------------------- OrderStatus --------------------------------

inline std::string orderStatusToString(OrderStatus status)
{
    switch (status)
    {
    case OrderStatus::PENDING:   return "PENDING";
    case OrderStatus::DELIVERED: return "DELIVERED";
    case OrderStatus::CANCELLED: return "CANCELLED";
    }
    return "UNKNOWN";
}

// Accepts a name or a menu number ("1".."3"); unrecognised text gives PENDING.
inline OrderStatus stringToOrderStatus(const std::string& text)
{
    const std::string upper = toUpperText(text);
    if (upper == "2" || upper == "DELIVERED") return OrderStatus::DELIVERED;
    if (upper == "3" || upper == "CANCELLED") return OrderStatus::CANCELLED;
    return OrderStatus::PENDING;
}

#endif // ENUMS_H
