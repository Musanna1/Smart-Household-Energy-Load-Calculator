#ifndef ANALYTICS_H
#define ANALYTICS_H

#include "appliance.h"

// Analytics & Peak-Hour calculation prototypes
double calculateDailyKwh(const Appliance* appPtr);
void computeHourlyLoadProfile(const Appliance* list, int count, double* hourlyLoad);
void calculateCostBreakdown(const Appliance* list, int count, const TariffConfig* config,
                            double* totalKwh, double* offPeakCost, double* peakCost);
int findPeakHour(const double* hourlyLoad, double* maxLoadKw);
void detectSpikesAndRecommend(const Appliance* list, int count,
                              const double* hourlyLoad, const TariffConfig* config);

#endif