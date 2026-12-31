#ifndef MENU_H
#define MENU_H

#include "message.h"

void printMenu(void);

// 잘못된 입력이면 -1, 입력이 끝나면 0 반환
int readChoice(void);

void menuLoadFile(Message** messages, int* count, int* capacity);

void menuBasicInfo(Message* messages, int count);

#endif