#ifndef PARSER_H
#define PARSER_H

#include "slist.h"

int loadFile(char* filename, SList* list);
int isDateLine(char* line);
int isNewMessage(char* line);
void extractDate(char* line, char* date);
int splitMessage(char* line, char* date, Message* m);
int appendContent(Message* m, char* line);

#endif