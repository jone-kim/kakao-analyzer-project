#ifndef MENU_H
#define MENU_H

#include "message.h"

// 메뉴 출력
void printMenu(void);

// 메뉴 번호 입력 (잘못된 입력이면 -1, 입력이 끝나면 0)
int readChoice(void);

// 1. 파일 불러오기
void menuLoadFile(Message** messages, int* count, int* capacity);

// 2. 기본 정보 출력
void menuBasicInfo(Message* messages, int count);

#endif
