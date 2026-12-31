#ifndef PARSER_H
#define PARSER_H

#include "message.h"

int loadFile(char* filename, Message** messages,
    int* count, int* capacity);

int isDateLine(char* line);
int isNewMessage(char* line);
void extractDate(char* line, char* date);

// isNewMessage()로 형식이 검증된 메시지를 전달해야 함
int splitMessage(char* line, char* date, Message* m);
int appendContent(Message* m, char* line);

#endif