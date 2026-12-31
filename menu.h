#ifndef MENU_H
#define MENU_H

#include "slist.h"

void printMenu(void);
int readChoice(void);
void menuLoadFile(SList* list);
void menuBasicInfo(const SList* list);
void menuTimeStats(const SList* list);
void menuWordFrequency(const SList* list);
#endif