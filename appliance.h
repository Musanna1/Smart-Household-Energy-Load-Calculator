#ifndef APPLIANCE_H
#define APPLIANCE_H

#include <string>
using namespace std;

const int MAX_APPLIANCES = 20;
const int HOURS = 24;

struct Appliance
{
    string name;
    double wattage;
    int startHour;
    double dailyHours;
    bool isShiftable;
};

void addAppliance(Appliance list[], int &count);
void showAppliances(const Appliance list[], int count);

#endif