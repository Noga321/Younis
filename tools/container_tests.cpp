#include <iostream>
#include "Chef.h"
#include "Order.h"
#include "Customer.h"
#include "VipCustomer.h"
#include "Campaign.h"
#include "DeliveryDetails.h"
static int failures = 0;
#define CHECK(c) do { if (!(c)) { ++failures; std::cout << "FAIL line " << __LINE__ << ": " #c "\n"; } } while (0)
int main() {
  {
    Customer c(1, "A", "Dokki"); VipCustomer v(2, "B", "Shubra"); Campaign camp(1, "None", CampaignType::NONE, 0);
    Chef chef(1, "Chef", FoodCategory::KOSHARI);
    DeliveryDetails d("dokki", WeatherCondition::HOT);
    CHECK(d.getArea() == "Dokki" && d.isValid());
    CHECK(!DeliveryDetails("Maadi", WeatherCondition::HOT).isValid());
    CHECK(d == DeliveryDetails("Dokki", WeatherCondition::HOT, 99));
    CHECK(!(d == DeliveryDetails("Dokki", WeatherCondition::CLEAR)));
    CHECK(DeliveryDetails("Shubra", WeatherCondition::DUSTY, 64.24).toString() == "Shubra, DUSTY, 64.2 min");
    Order* o[6];
    for (int i = 0; i < 6; ++i) o[i] = new Order(i + 1, &c, &chef, &camp, d, FoodCategory::MAHSHI, 100.0 * (i + 1), 10);
    CHECK(chef.getOrderCapacity() == 2);
    for (int i = 0; i < 5; ++i) chef += o[i];
    CHECK(chef.getOrderCount() == 5 && chef.getOrderCapacity() == 8);
    CHECK(!chef.addOrder(o[0]) && !chef.addOrder(nullptr));
    Chef copy(chef);
    Chef assigned; assigned = chef; assigned = assigned;
    chef -= o[1];
    CHECK(chef.getOrderCount() == 4 && chef.getOrderAt(1) == o[2]);
    CHECK(copy.getOrderCount() == 5 && copy.getOrderAt(1) == o[1]);
    CHECK(assigned.getOrderCount() == 5 && assigned.hasOrder(o[1]));
    chef += o[5];
    CHECK(!copy.hasOrder(o[5]));
    CHECK(o[0]->calculateFinalValue() == 90.0 && o[0]->calculateDiscountAmount() == 10.0);
    CHECK(*o[1] > *o[0] && !(*o[0] > *o[1]));
    Order twin(99, &c, &chef, &camp, DeliveryDetails("Dokki", WeatherCondition::HOT), FoodCategory::SEAFOOD, 100, 50);
    CHECK(twin == *o[0]);
    CHECK(!(*o[1] == *o[0]));
    o[0]->markDelivered(4, 30); o[0]->cancel();
    CHECK(o[0]->getStatus() == OrderStatus::DELIVERED);
    CHECK(chef.getAverageRating() == 0.0);
    chef.recordDelivery(90, 4); chef.recordDelivery(10, 5);
    CHECK(chef.getAverageRating() == 4.5 && chef.getTotalEarningsEGP() == 100);
    // polymorphism, no type checks
    Customer* p = &v;
    p->recordOrder(99.9);
    CHECK(v.getLoyaltyPoints() == 18 && v.getCashbackEGP() > 1.997 && v.getCashbackEGP() < 1.999);
    c.recordOrder(99.9); CHECK(c.getLoyaltyPoints() == 9);
    CHECK(Customer().getAverageSpend() == 0.0);
    // converting constructor
    int before = User::getTotalUsers();
    { VipCustomer up(c, 5.0); CHECK(up.getName() == "A" && up.getLoyaltyPoints() == 9 && up.getCashbackEGP() == 5.0 && up.getRole() == "VIP");
      CHECK(User::getTotalUsers() == before + 1); }
    CHECK(User::getTotalUsers() == before);
    std::cout << chef << "\n" << *o[2] << "\n";
    // enums
    CHECK(stringToWeatherCondition("dusty") == WeatherCondition::DUSTY && stringToWeatherCondition("2") == WeatherCondition::HOT);
    CHECK(stringToCampaignType("4") == CampaignType::WEEKEND && campaignTypeToString(CampaignType::EID) == "EID");
    CHECK(stringToOrderStatus("cancelled") == OrderStatus::CANCELLED && foodCategoryToString(stringToFoodCategory("3")) == "SEAFOOD");
    for (int i = 0; i < 6; ++i) delete o[i];
  }
  CHECK(User::getTotalUsers() == 0);
  std::cout << (failures ? "TESTS FAILED: " : "ALL TESTS PASSED") << (failures ? std::to_string(failures) : "") << "\n";
  return failures;
}
