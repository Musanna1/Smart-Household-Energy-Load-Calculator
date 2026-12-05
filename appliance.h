#ifndef APPLIANCE_H
#define APPLIANCE_H

#include <string>
using namespace std;

const int MAX_APPLIANCES = 20;
const int HOURS_IN_DAY = 24;

// Structure to represent a single household appliance
struct Appliance {
    string name;
    double wattage;             // Power rating in Watts (W)
    int startHour;              // Daily start hour (0 - 23)
    double dailyHours;          // Average hours used per day (0 - 24)
    bool isShiftable;           // True if usage can be shifted to off-peak hours
};

// Structure to store electricity tariff settings (PKR per kWh)
struct TariffConfig {
    double offPeakRate;         // Normal rate per unit (kWh)
    double peakRate;            // Peak-hour rate per unit (kWh)
    int peakStartHour;          // Peak window start (e.g., 18 for 6 PM)
    int peakEndHour;            // Peak window end (e.g., 22 for 10 PM)
    double spikeThresholdKw;    // Load threshold (kW) to flag spikes
};

// Input & display function prototypes
void inputAppliance(Appliance* appPtr);
void displayAppliances(const Appliance* list, int count);
void configureTariff(TariffConfig* config);

#endif
