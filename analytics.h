#ifndef ANALYTICS_H
#define ANALYTICS_H

#include "appliance.h"

void calculateHourlyLoad(const Appliance list[], int count, double *hourlyLoad);
void analyzeBillAndPeak(const Appliance list[], int count, const double *hourlyLoad,
                        double offPeakRate, double peakRate, int peakStart, int peakEnd,
                        double *totalKwh, double *offPeakCost, double *peakCost);

#endif