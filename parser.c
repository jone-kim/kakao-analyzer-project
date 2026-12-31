#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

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

int isNewMessage(char* line) {
    char* p;
    char* q;
    char ampm[20];
    int hour, minute;
    int end = 0;

    // 카카오톡 메시지 형식: [이름] [오전/오후 시:분] 내용
    if (line[0] != '[') {
        return 0;
    }

    // 이름의 닫는 대괄호
    p = strchr(line, ']');

    if (p == NULL || p == line + 1) {
        return 0;
    }

    if (p[1] != ' ' || p[2] != '[') {
        return 0;
    }

    // 시각의 닫는 대괄호
    q = strchr(p + 3, ']');

    if (q == NULL) {
        return 0;
    }

    if (sscanf(p + 3, "%19s %d:%d%n",
        ampm, &hour, &minute, &end) != 3) {
        return 0;
    }

    // 시각 뒤에 불필요한 문자가 포함된 경우 제외
    if (p + 3 + end != q) {
        return 0;
    }

    if (strcmp(ampm, "오전") != 0 &&
        strcmp(ampm, "오후") != 0) {
        return 0;
    }

    if (hour < 1 || hour > 12 ||
        minute < 0 || minute > 59) {
        return 0;
    }

    return 1;
}

void extractDate(char* line, char* date) {
    int year, month, day;

    sscanf(line + 16, "%d년 %d월 %d일",
        &year, &month, &day);

    sprintf(date, "%d년 %d월 %d일",
        year, month, day);
}

int splitMessage(char* line, char* date, Message* m) {
    char* p;
    char* q;
    char* start;
    size_t len;

    p = strchr(line, ']');

    len = (size_t)(p - line - 1);

    if (len >= sizeof(m->sender)) {
        return 0;
    }

    strncpy(m->sender, line + 1, len);
    m->sender[len] = '\0';

    strcpy(m->date, date);

    start = p + 3;
    q = strchr(start, ']');

    len = (size_t)(q - start);

    if (len >= sizeof(m->time)) {
        return 0;
    }

    strncpy(m->time, start, len);
    m->time[len] = '\0';

    start = q + 1;

    // 시각과 메시지 내용을 구분하는 공백 제거
    if (*start == ' ') {
        start++;
    }

    // 메모리 낭비를 줄이기 위해 실제 내용 길이와 '\0'만큼 할당
    m->content = malloc(strlen(start) + 1);

    if (m->content == NULL) {
        return 0;
    }

    strcpy(m->content, start);

    return 1;
}

int appendContent(Message* m, char* line) {

    // 기존 내용 + '\n' + 새 줄 + '\0'만큼 공간 확장
    char* temp = realloc(m->content,
        strlen(m->content) + 1 + strlen(line) + 1);

    if (temp == NULL) {
        return 0;
    }

    m->content = temp;

    strcat(m->content, "\n");
    strcat(m->content, line);

    return 1;
}

int loadFile(char* filename, Message** messages,
    int* count, int* capacity) {

    FILE* fp;
    char line[8192];
    char date[50] = "";
    Message m = { 0 };
    int hasMessage = 0;

    // 파일 불러오기에 실패해도 기존 데이터를 유지하기 위해 임시 배열 사용
    Message* newMessages = NULL;
    int newCount = 0;
    int newCapacity = 0;

    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {

        // 버퍼 크기를 초과한 줄이 여러 메시지로 잘못 처리되는 것을 방지
        if (strchr(line, '\n') == NULL &&
            strlen(line) == sizeof(line) - 1) {
            goto fail;
        }

        // 운영체제별 줄바꿈 문자 제거
        line[strcspn(line, "\r\n")] = '\0';

        if (isDateLine(line)) {

            extractDate(line, date);
            hasMessage = 0;
        }

        else if (isNewMessage(line)) {

            // 날짜가 나오기 전의 내용은 무시
            if (date[0] == '\0') {
                continue;
            }

            if (!splitMessage(line, date, &m)) {
                goto fail;
            }

            if (!addMessage(&newMessages, &newCount,
                &newCapacity, m)) {
                free(m.content);   // 배열에 저장되지 않은 내용은 직접 해제
                goto fail;
            }

            hasMessage = 1;
        }

        // 새로운 메시지 형식이 아니면 이전 메시지의 이어지는 내용으로 처리
        else if (hasMessage) {

            if (!appendContent(
                &newMessages[newCount - 1], line)) {
                goto fail;
            }
        }
    }

    if (ferror(fp)) {
        goto fail;
    }

    // 형식이나 인코딩이 다른 파일을 불러온 경우 기존 데이터 유지
    if (newCount == 0) {
        printf("메시지를 찾지 못했습니다. 파일 인코딩(ANSI)을 확인하세요.\n");
        goto fail;
    }

    fclose(fp);

    // 파일을 정상적으로 읽은 경우에만 기존 데이터를 새 데이터로 교체
    freeMessages(messages, count, capacity);

    *messages = newMessages;
    *count = newCount;
    *capacity = newCapacity;

    printf("파일 불러오기 완료!\n");

    return 1;

fail:

    // 오류 발생 시 임시 데이터만 해제하여 기존 데이터 유지
    fclose(fp);

    freeMessages(&newMessages, &newCount, &newCapacity);

    printf("오류가 발생했습니다.\n");

    return 0;
}