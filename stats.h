#ifndef STATS_H
#define STATS_H

#include "slist.h"

int countMember(const SList* list);
void countHourly(const SList* list, int hourly[24]);

void countWeekday(const SList* list, int weekday[7]);
#endif