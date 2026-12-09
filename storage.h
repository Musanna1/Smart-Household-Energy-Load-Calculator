#ifndef STORAGE_H
#define STORAGE_H

#include "appliance.h"

void showHourlyChart(const double *hourlyLoad, int peakStart, int peakEnd);
void showMonthlySummary(double offPeakCost, double peakCost);

#endif
