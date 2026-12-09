#include <iostream>
#include "appliance.h"
#include "analytics.h"
#include "storage.h"
using namespace std;

int main()
{
    Appliance list[MAX_APPLIANCES];
    int count = 0;
    double hourlyLoad[HOURS];

    double offPeakRate = 35.0;
    double peakRate = 52.0;
    int peakStart = 18;
    int peakEnd = 22;

    double totalKwh = 0.0;
    double offPeakCost = 0.0;
    double peakCost = 0.0;

    int choice;

    do
    {
        cout << "\n=== Smart Household Energy Load & Peak-Hour Calculator ===\n";
        cout << "1. Add Appliance\n";
        cout << "2. View Appliances\n";
        cout << "3. Change Peak/Off-Peak Rates\n";
        cout << "4. Calculate Bill & Peak Analysis\n";
        cout << "5. Show 24-Hour Load Chart\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addAppliance(list, count);
            break;

        case 2:
            showAppliances(list, count);
            break;

        case 3:
            cout << "Enter Off-Peak Rate (Rs/kWh): ";
            cin >> offPeakRate;
            cout << "Enter Peak Rate (Rs/kWh): ";
            cin >> peakRate;
            cout << "Enter Peak Start Hour (0-23): ";
            cin >> peakStart;
            cout << "Enter Peak End Hour (0-23): ";
            cin >> peakEnd;

            if (offPeakRate <= 0 || peakRate <= 0 || peakStart < 0 || peakStart > 23 || peakEnd < 0 || peakEnd > 23)
            {
                cout << "Invalid input! Resetting to default rates (35 / 52, 18:00-22:00).\n";
                offPeakRate = 35.0;
                peakRate = 52.0;
                peakStart = 18;
                peakEnd = 22;
            }
            else
            {
                cout << "Rates and peak hours updated successfully.\n";
            }
            break;

        case 4:
            if (count == 0)
            {
                cout << "Please add at least one appliance first.\n";
            }
            else
            {
                calculateHourlyLoad(list, count, hourlyLoad);
                analyzeBillAndPeak(list, count, hourlyLoad, offPeakRate, peakRate, peakStart, peakEnd, &totalKwh, &offPeakCost, &peakCost);
                showMonthlySummary(offPeakCost, peakCost);
            }
            break;

        case 5:
            if (count == 0)
            {
                cout << "Please add at least one appliance first.\n";
            }
            else
            {
                calculateHourlyLoad(list, count, hourlyLoad);
                showHourlyChart(hourlyLoad, peakStart, peakEnd);
            }
            break;

        case 0:
            cout << "Exiting program. Goodbye!\n";
            break;

        default:
            cout << "Invalid choice. Please enter 0 to 5.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}