#pragma warning(disable:4996)
#include <stdio.h>
#include <string.h>
#include "menu.h"
#include "parser.h"
#include "calcul.h"

// 입력 버퍼에 남아 있는 문자를 '\n'까지 버리는 함수
static void clearInputBuffer(void) {
    int ch;

    while (1) {
        ch = getchar();

        if (ch == '\n' || ch == EOF) {
            break;
        }
    }
}

// 메뉴 출력 함수
void printMenu(void) {

    printf("\n========== 카카오톡 분석기 ==========\n");
    printf("1. 파일 불러오기\n");
    printf("2. 기본 정보 (총 메시지 수, 참여자 수)\n");
    printf("0. 종료\n");
    printf("선택 > ");
}

// 메뉴 번호를 입력받는 함수
int readChoice(void) {
    int choice;

    if (scanf("%d", &choice) != 1) {

        // 입력이 끝났으면 종료(0)로 처리
        if (feof(stdin)) {
            return 0;
        }

        clearInputBuffer();
        return -1;
    }

    clearInputBuffer();
    return choice;
}

// 1. 파일 불러오기
void menuLoadFile(Message** messages, int* count, int* capacity) {
    char filename[1024];

    printf("불러올 파일명을 입력하세요: ");

    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        return;
    }

    // 파일명 끝의 줄바꿈 문자 제거
    filename[strcspn(filename, "\r\n")] = '\0';

    if (loadFile(filename, messages, count, capacity) == 1) {
        printf("총 %d개의 메시지를 불러왔습니다.\n", *count);
    }
}

// 2. 기본 정보 출력
void menuBasicInfo(Message* messages, int count) {

    // 저장된 메시지가 없는 경우
    if (messages == NULL || count == 0) {
        printf("먼저 대화 파일을 불러와 주세요.\n");
        return;
    }

    printf("\n========== 기본 정보 ==========\n");
    printf("총 메시지 수: %d개\n", count);
    printf("참여자 수: %d명\n", countMember(messages, count));
    printf("===============================\n");
}
