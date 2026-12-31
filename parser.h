#ifndef PARSER_H
#define PARSER_H

#include "message.h"

// 파일 불러오기
int loadFile(char* filename, Message** messages,
    int* count, int* capacity);

// 날짜 구분선 확인
int isDateLine(char* line);

// 새로운 메시지인지 확인
int isNewMessage(char* line);

// 날짜 정보 추출
void extractDate(char* line, char* date);

// 이름, 시각, 내용 분리
int splitMessage(char* line, char* date, Message* m);

// 여러 줄 메시지 이어 붙이기
int appendContent(Message* m, char* line);

#endif