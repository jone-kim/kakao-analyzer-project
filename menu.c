#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "menu.h"
#include "parser.h"
#include "stats.h"
#include "word.h"

// 이전 입력의 남은 문자가 다음 입력에 영향을 주지 않도록 제거
static void clearInputBuffer(void) {
    int ch;

    while (1) {
        ch = getchar();

        if (ch == '\n' || ch == EOF) {
            break;
        }
    }
}

void printMenu(void) {

    printf("\n========== 카카오톡 분석기 ==========\n");
    printf("1. 파일 불러오기\n");
    printf("2. 기본 정보 (총 메시지 수, 참여자 수)\n");
    printf("3. 시간대 / 요일별 메시지 수\n");
    printf("4. 단어 빈도\n");
    printf("0. 종료\n");
    printf("선택 > ");
}

int readChoice(void) {
    int choice;

    if (scanf("%d", &choice) != 1) {

        // 입력이 끝나면 프로그램 종료로 처리
        if (feof(stdin)) {
            return 0;
        }

        clearInputBuffer();
        return -1;
    }

    clearInputBuffer();
    return choice;
}

void menuLoadFile(SList* list) {
    char filename[1024];

    printf("파일 경로를 입력하세요: ");

    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        return;
    }

    filename[strcspn(filename, "\r\n")] = '\0';

    if (loadFile(filename, list)) {
        printf("총 %d개의 메시지를 불러왔습니다.\n",
            list->count);
    }
}

void menuBasicInfo(const SList* list) {

    if (list->count == 0) {
        printf("먼저 대화 파일을 불러와 주세요.\n");
        return;
    }

    printf("\n========== 기본 정보 ==========\n");
    printf("총 메시지 수: %d개\n", list->count);
    printf("참여자 수: %d명\n", countMember(list));
}
void menuTimeStats(const SList* list) {
    int hourly[24];
    int weekday[7];

    const char* days[7] = {
        "월요일", "화요일", "수요일", "목요일",
        "금요일", "토요일", "일요일"
    };

    if (list->count == 0) {
        printf("먼저 대화 파일을 불러와 주세요.\n");
        return;
    }

    countHourly(list, hourly);
    countWeekday(list, weekday);

    printf("\n========== 시간대별 메시지 수 ==========\n");

    for (int i = 0; i < 24; i++) {
        printf("%02d시: %d개\n", i, hourly[i]);
    }

    printf("\n========== 요일별 메시지 수 ==========\n");

    for (int i = 0; i < 7; i++) {
        printf("%s: %d개\n", days[i], weekday[i]);
    }
}
void menuWordFrequency(const SList* list) {

    if (list->count == 0) {
        printf("먼저 대화 파일을 불러와 주세요.\n");
        return;
    }

    printWordFrequency(list);
}