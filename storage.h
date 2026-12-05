#ifndef STORAGE_H
#define STORAGE_H

#include "appliance.h"
#include <string>
using namespace std;

// File handling & reporting prototypes
bool saveSessionToFile(const Appliance* list, int count, const TariffConfig* config, const string& filename);
int loadSessionFromFile(Appliance* list, int maxCount, TariffConfig* config, const string& filename);
void printHourlyLoadChart(const double* hourlyLoad, const TariffConfig* config);

#endif