#include "storage.h"
#include <iostream>
using namespace std;

void showHourlyChart(const double *hourlyLoad, int peakStart, int peakEnd)
{
    cout << "\n--- 24-HOUR LOAD CHART (* = 0.25 kW) ---" << endl;

    for (int h = 0; h < HOURS; h++)
    {
        double load = *(hourlyLoad + h);
        int stars = (int)(load / 0.25);
        if (load > 0.0 && stars == 0)
            stars = 1;

        cout << h << ":00\t" << load << " kW\t";
        for (int s = 0; s < stars; s++)
        {
            cout << "*";
        }
        if (h >= peakStart && h < peakEnd)
            cout << " [PEAK]";
        cout << endl;
    }
}

void showMonthlySummary(double offPeakCost, double peakCost)
{
    double dailyTotal = offPeakCost + peakCost;
    cout << "\n--- MONTHLY PROJECTION (30 DAYS) ---" << endl;
    cout << "Monthly Off-Peak : Rs. " << offPeakCost * 30 << endl;
    cout << "Monthly Peak     : Rs. " << peakCost * 30 << endl;
    cout << "Estimated Bill   : Rs. " << dailyTotal * 30 << endl;
}