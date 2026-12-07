#include "appliance.h"
#include <iostream>
using namespace std;

void addAppliance(Appliance list[], int &count)
{
    cout << "Enter appliance name (e.g. AC, Inverter AC, Fridge): ";
    getline(cin, list[count].name);
    if (list[count].name == "")
    {
        getline(cin, list[count].name);
    }

    do
    {
        cout << "Enter power in Watts (e.g. 1500): ";
        cin >> list[count].wattage;
    } while (list[count].wattage <= 0);

    do
    {
        cout << "Enter start hour (0 to 23, e.g. 18 for 6 PM): ";
        cin >> list[count].startHour;
    } while (list[count].startHour < 0 || list[count].startHour > 23);

    do
    {
        cout << "Enter daily usage hours (1 to 24): ";
        cin >> list[count].dailyHours;
    } while (list[count].dailyHours <= 0 || list[count].dailyHours > 24);

    int shift;
    do
    {
        cout << "Can it be shifted to off-peak hours? (1 = Yes, 0 = No): ";
        cin >> shift;
    } while (shift != 0 && shift != 1);

    if (shift == 1)
        list[count].isShiftable = true;
    else
        list[count].isShiftable = false;

    count++;
    cout << "Appliance added!" << endl;
}

void showAppliances(const Appliance list[], int count)
{
    if (count == 0)
    {
        cout << "\nNo appliances added yet." << endl;
        return;
    }

    cout << "\nNo.\tName\t\tWatts\tStart\tHours\tShiftable" << endl;
    cout << "------------------------------------------------------" << endl;
    for (int i = 0; i < count; i++)
    {
        cout << (i + 1) << "\t"
             << list[i].name << "\t\t"
             << list[i].wattage << "\t"
             << list[i].startHour << ":00\t"
             << list[i].dailyHours << "\t";

        if (list[i].isShiftable)
            cout << "Yes" << endl;
        else
            cout << "No" << endl;
    }
}