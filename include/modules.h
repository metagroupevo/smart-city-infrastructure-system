#ifndef MODULES_H
#define MODULES_H
#include "models.h"
void initializeCity(CityData& city, int utilityCapacity);
void showStatistics(const CityData& city);
void showSystemInformation(const CityData& city);
void releaseCity(CityData& city);
#endif
