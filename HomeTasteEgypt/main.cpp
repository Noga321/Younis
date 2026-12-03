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
 *  File   : main.cpp
 *  Purpose: Program entry point. Creates the controller and runs the menu.
 * =============================================================================
 */
#include "HomeTasteSystem.h"

// The controller owns every object; when it goes out of scope at the end of
// main its destructor frees all dynamic memory.
int main()
{
    HomeTasteSystem homeTaste;
    homeTaste.run();
    return 0;
}
