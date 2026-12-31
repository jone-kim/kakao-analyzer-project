#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "stats.h"

int countMember(const SList* list) {
    int memberCount = 0;

    for (Node* p = list->head->next;
        p != list->tail; p = p->next) {

        int duplicate = 0;

        // 현재 노드보다 앞에 같은 참여자가 등장했는지 확인
        for (Node* q = list->head->next;
            q != p; q = q->next) {

            if (strcmp(p->data.sender, q->data.sender) == 0) {
                duplicate = 1;
                break;
            }
        }

        if (!duplicate) {
            memberCount++;
        }
    }

    return memberCount;
}

void countHourly(const SList* list, int hourly[24]) {
    char ampm[20];
    int hour, minute;

    for (int i = 0; i < 24; i++) {
        hourly[i] = 0;
    }

    for (Node* p = list->head->next;
        p != list->tail; p = p->next) {

        if (sscanf(p->data.time, "%19s %d:%d",
            ampm, &hour, &minute) != 3) {
            continue;
        }

        // 자정과 정오를 구분하여 24시간제로 변환
        if (strcmp(ampm, "오전") == 0) {
            if (hour == 12) {
                hour = 0;
            }
        }

        else if (strcmp(ampm, "오후") == 0) {
            if (hour != 12) {
                hour += 12;
            }
        }

        if (hour >= 0 && hour < 24) {
            hourly[hour]++;
        }
    }
}
void countWeekday(const SList* list, int weekday[7]) {
    int year, month, day;

    for (int i = 0; i < 7; i++) {
        weekday[i] = 0;
    }

    for (Node* p = list->head->next;
        p != list->tail; p = p->next) {

        if (sscanf(p->data.date, "%d년 %d월 %d일",
            &year, &month, &day) != 3) {
            continue;
        }

        struct tm date = { 0 };

        date.tm_year = year - 1900;
        date.tm_mon = month - 1;
        date.tm_mday = day;
        date.tm_isdst = -1;

        // 날짜 정보를 이용해 요일 계산
        if (mktime(&date) == (time_t)-1) {
            continue;
        }

        // 일요일부터 시작하는 요일 번호를 월요일 기준으로 변환
        int index = (date.tm_wday + 6) % 7;

        weekday[index]++;
    }
}