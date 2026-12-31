#pragma warning(disable:4996)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

// 날짜 구분선인지 확인하는 함수
int isDateLine(char* line) {
    int year, month, day;

    if (strncmp(line, "--------------- ", 16) == 0 &&
        sscanf(line + 16, "%d년 %d월 %d일",
            &year, &month, &day) == 3 &&
        strstr(line + 16, " ---------------") != NULL) {
        return 1;
    }

    return 0;
}

// 새로운 메시지인지 확인하는 함수
int isNewMessage(char* line) {
    char* p;
    char* q;
    char ampm[20];
    int hour, minute;
    int end = 0;

    // 첫 번째 문자가 '['인지 확인
    if (line[0] != '[') {
        return 0;
    }

    // 이름의 닫는 대괄호 찾기
    p = strchr(line, ']');

    if (p == NULL || p == line + 1) {
        return 0;
    }

    // 시각의 시작 대괄호 확인
    if (p[1] != ' ' || p[2] != '[') {
        return 0;
    }

    // 시각의 닫는 대괄호 찾기
    q = strchr(p + 3, ']');

    if (q == NULL) {
        return 0;
    }

    // 오전 또는 오후 시각 형식인지 확인
    if (sscanf(p + 3, "%19s %d:%d%n",
        ampm, &hour, &minute, &end) != 3) {
        return 0;
    }

    // 시각 정보가 끝나는 위치 확인
    if (p + 3 + end != q) {
        return 0;
    }

    // 오전 또는 오후인지 확인
    if (strcmp(ampm, "오전") != 0 &&
        strcmp(ampm, "오후") != 0) {
        return 0;
    }

    // 올바른 시각 범위인지 확인
    if (hour < 1 || hour > 12 ||
        minute < 0 || minute > 59) {
        return 0;
    }

    return 1;
}

// 날짜 구분선에서 날짜를 추출하는 함수
void extractDate(char* line, char* date) {
    int year, month, day;

    // 날짜 정보를 정수로 추출
    sscanf(line + 16, "%d년 %d월 %d일",
        &year, &month, &day);

    // 날짜를 문자열로 저장
    sprintf(date, "%d년 %d월 %d일",
        year, month, day);
}

// 이름, 날짜, 시각, 내용을 분리하는 함수
int splitMessage(char* line, char* date, Message* m) {
    char* p;
    char* q;
    char* start;
    int len;

    // 첫 번째 닫는 대괄호 찾기
    p = strchr(line, ']');

    // 보낸 사람 이름 길이 계산
    len = (int)(p - line - 1);

    // 이름의 저장 공간 확인
    if (len >= sizeof(m->sender)) {
        return 0;
    }

    // 보낸 사람 이름 저장
    strncpy(m->sender, line + 1, len);
    m->sender[len] = '\0';

    // 날짜 저장
    strcpy(m->date, date);

    // 시각의 시작과 끝 위치 찾기
    start = p + 3;
    q = strchr(start, ']');

    // 시각 문자열 길이 계산
    len = (int)(q - start);

    // 시각의 저장 공간 확인
    if (len >= sizeof(m->time)) {
        return 0;
    }

    // 시각 저장
    strncpy(m->time, start, len);
    m->time[len] = '\0';

    // 메시지 내용의 시작 위치 찾기
    start = q + 1;

    // 공백이 존재하면 한 칸 이동
    if (*start == ' ') {
        start++;
    }

    // 내용 길이 + '\0' 만큼만 동적할당
    m->content = malloc(strlen(start) + 1);

    if (m->content == NULL) {
        return 0;
    }

    // 메시지 내용 저장
    strcpy(m->content, start);

    return 1;
}

// 여러 줄인 메시지를 이어 붙이는 함수
int appendContent(Message* m, char* line) {

    // 기존 내용 + '\n' + 새 줄 + '\0' 만큼 공간 늘리기
    char* temp = realloc(m->content,
        strlen(m->content) + 1 + strlen(line) + 1);

    if (temp == NULL) {
        return 0;
    }

    m->content = temp;

    // 줄바꿈 후 새로운 내용 추가
    strcat(m->content, "\n");
    strcat(m->content, line);

    return 1;
}

// 파일을 열고 전체 메시지를 저장하는 함수
int loadFile(char* filename, Message** messages,
    int* count, int* capacity) {

    FILE* fp;
    char line[8192];
    char date[50] = "";
    Message m = { 0 };
    int hasMessage = 0;

    // 새 파일의 데이터를 저장할 임시 변수
    Message* newMessages = NULL;
    int newCount = 0;
    int newCapacity = 0;

    // 파일 열기
    fp = fopen(filename, "r");

    // 파일 열기 실패 확인
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 0;
    }

    // 파일을 끝까지 한 줄씩 읽기
    while (fgets(line, sizeof(line), fp) != NULL) {

        // 한 줄이 배열 크기를 초과하는 경우
        if (strchr(line, '\n') == NULL &&
            strlen(line) == sizeof(line) - 1) {
            goto fail;
        }

        // 문자열 끝의 줄바꿈 문자 제거
        line[strcspn(line, "\r\n")] = '\0';

        // 날짜 구분선인 경우
        if (isDateLine(line)) {

            // 날짜 갱신
            extractDate(line, date);
            hasMessage = 0;
        }

        // 새로운 메시지인 경우
        else if (isNewMessage(line)) {

            // 날짜가 나오기 전의 내용은 무시
            if (date[0] == '\0') {
                continue;
            }

            // 메시지 정보를 분리하여 구조체에 저장
            if (!splitMessage(line, date, &m)) {
                goto fail;
            }

            // 동적할당 배열에 메시지 추가
            if (!addMessage(&newMessages, &newCount,
                &newCapacity, m)) {
                free(m.content);   // 배열에 못 넣은 내용은 여기서 해제
                goto fail;
            }

            hasMessage = 1;
        }

        // 이전 메시지의 이어지는 내용인 경우
        else if (hasMessage) {

            // 이전 메시지에 내용 추가
            if (!appendContent(
                &newMessages[newCount - 1], line)) {
                goto fail;
            }
        }
    }

    // 파일 읽기 오류 확인
    if (ferror(fp)) {
        goto fail;
    }

    // 메시지를 하나도 못 찾은 경우 (형식이나 인코딩이 다른 파일)
    // 기존에 불러온 데이터는 그대로 둔다
    if (newCount == 0) {
        printf("메시지를 찾지 못했습니다. 파일 인코딩(ANSI)을 확인하세요.\n");
        goto fail;
    }

    // 파일 닫기
    fclose(fp);

    // 기존 메시지 배열의 메모리 해제
    freeMessages(messages, count, capacity);

    // 새로 읽은 메시지 배열 전달
    *messages = newMessages;
    *count = newCount;
    *capacity = newCapacity;

    printf("파일 불러오기 완료!\n");

    return 1;

fail:

    // 오류 발생 시 파일 닫기
    fclose(fp);

    // 임시 데이터의 메모리 해제
    freeMessages(&newMessages, &newCount, &newCapacity);

    printf("오류가 발생했습니다.\n");

    return 0;
}