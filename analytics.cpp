#include "analytics.h"
#include <iostream>
using namespace std;

void calculateHourlyLoad(const Appliance list[], int count, double *hourlyLoad)
{
    for (int h = 0; h < HOURS; h++)
    {
        *(hourlyLoad + h) = 0.0;
    }

    for (int i = 0; i < count; i++)
    {
        double kw = list[i].wattage / 1000.0;
        double hoursLeft = list[i].dailyHours;
        int currentHour = list[i].startHour;

        while (hoursLeft > 0.0001)
        {
            double used;
            if (hoursLeft >= 1.0)
                used = 1.0;
            else
                used = hoursLeft;

            int index = currentHour % HOURS;
            *(hourlyLoad + index) = *(hourlyLoad + index) + (kw * used);

            hoursLeft = hoursLeft - used;
            currentHour++;
        }
    }
}

void analyzeBillAndPeak(const Appliance list[], int count, const double *hourlyLoad,
                        double offPeakRate, double peakRate, int peakStart, int peakEnd,
                        double *totalKwh, double *offPeakCost, double *peakCost)
{
    *totalKwh = 0.0;
    *offPeakCost = 0.0;
    *peakCost = 0.0;

    int highestHour = 0;
    double highestKw = *hourlyLoad;

    for (int h = 0; h < HOURS; h++)
    {
        double kwh = *(hourlyLoad + h);
        *totalKwh = *totalKwh + kwh;

        if (kwh > highestKw)
        {
            highestKw = kwh;
            highestHour = h;
        }

        if (h >= peakStart && h < peakEnd)
            *peakCost = *peakCost + (kwh * peakRate);
        else
            *offPeakCost = *offPeakCost + (kwh * offPeakRate);
    }

    cout << "\n--- DAILY COST SUMMARY ---" << endl;
    cout << "Total Energy Used : " << *totalKwh << " kWh" << endl;
    cout << "Off-Peak Cost     : Rs. " << *offPeakCost << endl;
    cout << "Peak-Hour Cost    : Rs. " << *peakCost << endl;
    cout << "Total Daily Bill  : Rs. " << (*offPeakCost + *peakCost) << endl;
    cout << "Highest Load Hour : " << highestHour << ":00 (" << highestKw << " kW)" << endl;

    cout << "\n--- SPIKE & SAVING TIPS ---" << endl;
    for (int h = 0; h < HOURS; h++)
    {
        if (*(hourlyLoad + h) > 3.5)
        {
            cout << "Spike alert at " << h << ":00 (" << *(hourlyLoad + h) << " kW)" << endl;
        }
    }

    for (int i = 0; i < count; i++)
    {
        if (list[i].isShiftable && list[i].startHour >= peakStart && list[i].startHour < peakEnd)
        {
            double kw = list[i].wattage / 1000.0;
            double savePerHour = kw * (peakRate - offPeakRate);
            cout << "Tip: Shift " << list[i].name << " after " << peakEnd
                 << ":00 to save Rs. " << savePerHour << " per peak hour!" << endl;
        }
    }
}