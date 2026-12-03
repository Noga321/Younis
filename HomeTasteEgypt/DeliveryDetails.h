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
 *  File   : DeliveryDetails.h
 *  Purpose: Declaration of DeliveryDetails, the small value class that every
 *           Order contains by composition.
 * =============================================================================
 */
#ifndef DELIVERYDETAILS_H
#define DELIVERYDETAILS_H

#include <string>
#include "Enums.h"

// Where and in what conditions an order is delivered, and how long the
// delivery took. Stored by value inside Order (composition).
class DeliveryDetails
{
private:
    std::string area;           // one of the five served areas (rule R4)
    WeatherCondition weather;   // weather at delivery time
    double deliveryTimeMin;     // minutes; 0 until the order is delivered

public:
    DeliveryDetails();
    DeliveryDetails(const std::string& area, WeatherCondition weather,
                    double deliveryTimeMin = 0.0);

    // True if the area is Dokki, New Cairo, Shubra, Sheikh Zayed or Heliopolis.
    bool isValid() const;

    // Two delivery details are equal when they have the same area and weather.
    bool operator==(const DeliveryDetails& other) const;

    // For example "Shubra, DUSTY, 64.2 min".
    std::string toString() const;

    // Getters
    std::string getArea() const;
    WeatherCondition getWeather() const;
    double getDeliveryTimeMin() const;

    // Setters. setArea stores a known area with its official spelling even if
    // it was typed in another letter case ("new cairo" -> "New Cairo").
    void setArea(const std::string& newArea);
    void setWeather(WeatherCondition newWeather);
    void setDeliveryTimeMin(double minutes);
};

#endif // DELIVERYDETAILS_H
