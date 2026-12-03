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
 *  File   : DeliveryDetails.cpp
 *  Purpose: Implementation of DeliveryDetails.
 * =============================================================================
 */
#include "DeliveryDetails.h"

// Helpers visible only inside this file.
namespace
{
    const int KNOWN_AREA_COUNT = 5;
    const std::string KNOWN_AREAS[KNOWN_AREA_COUNT] =
        { "Dokki", "New Cairo", "Shubra", "Sheikh Zayed", "Heliopolis" };

    // Formats a non-negative number with exactly one decimal (64.25 -> "64.3").
    std::string formatOneDecimal(double value)
    {
        if (value < 0.0)
        {
            value = 0.0;
        }
        const long long tenths = static_cast<long long>(value * 10.0 + 0.5);
        return std::to_string(tenths / 10) + "." + std::to_string(tenths % 10);
    }
}

DeliveryDetails::DeliveryDetails()
    : area(""), weather(WeatherCondition::CLEAR), deliveryTimeMin(0.0)
{
}

DeliveryDetails::DeliveryDetails(const std::string& area, WeatherCondition weather,
                                 double deliveryTimeMin)
    : area(""), weather(weather), deliveryTimeMin(0.0)
{
    setArea(area);
    setDeliveryTimeMin(deliveryTimeMin);
}

bool DeliveryDetails::isValid() const
{
    for (int i = 0; i < KNOWN_AREA_COUNT; ++i)
    {
        if (area == KNOWN_AREAS[i])
        {
            return true;
        }
    }
    return false;
}

bool DeliveryDetails::operator==(const DeliveryDetails& other) const
{
    return area == other.area && weather == other.weather;
}

std::string DeliveryDetails::toString() const
{
    std::string text = area + ", " + weatherConditionToString(weather) + ", ";
    if (deliveryTimeMin > 0.0)
    {
        text += formatOneDecimal(deliveryTimeMin) + " min";
    }
    else
    {
        text += "time not recorded yet";
    }
    return text;
}

std::string DeliveryDetails::getArea() const { return area; }
WeatherCondition DeliveryDetails::getWeather() const { return weather; }
double DeliveryDetails::getDeliveryTimeMin() const { return deliveryTimeMin; }

void DeliveryDetails::setArea(const std::string& newArea)
{
    area = newArea;
    const std::string typed = toUpperText(newArea);
    for (int i = 0; i < KNOWN_AREA_COUNT; ++i)
    {
        if (typed == toUpperText(KNOWN_AREAS[i]))
        {
            area = KNOWN_AREAS[i];   // keep the official spelling
            return;
        }
    }
}

void DeliveryDetails::setWeather(WeatherCondition newWeather) { weather = newWeather; }

void DeliveryDetails::setDeliveryTimeMin(double minutes)
{
    deliveryTimeMin = (minutes < 0.0) ? 0.0 : minutes;
}
