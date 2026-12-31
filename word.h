#ifndef WORD_H
#define WORD_H

#include "slist.h"

typedef struct {
    char* word;
    int count;
} Word;

void printWordFrequency(const SList* list);

#endif#pragma once
