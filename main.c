#pragma warning(disable:4996)
#include <stdio.h>
#include <string.h>
#include "message.h"
#include "parser.h"
#include "calcul.h"

// 메뉴 출력 함수 선언
void printMenu(void);

int main(void) {

    // 메시지 배열 및 변수 초기화
    Message* messages = NULL;
    int count = 0;
    int capacity = 0;
    int choice;
    int member;
    int ch;
    char filename[1024];

    // 종료를 선택할 때까지 반복
    while (1) {

        printMenu();

        // 메뉴 번호 입력
        if (scanf("%d", &choice) != 1) {

            if (feof(stdin)) {
                break;
            }

            printf("잘못된 입력입니다.\n");

            // 입력 버퍼 비우기
            while (1) {
                ch = getchar();

                if (ch == '\n' || ch == EOF) {
                    break;
                }
            }

            continue;
        }

        // 입력 버퍼에 남아 있는 문자 제거
        while (1) {
            ch = getchar();

            if (ch == '\n' || ch == EOF) {
                break;
            }
        }

        // 1. 파일 불러오기
        if (choice == 1) {

            printf("불러올 파일명을 입력하세요: ");

            if (fgets(filename, sizeof(filename), stdin) == NULL) {
                break;
            }

            // 파일명 끝의 줄바꿈 문자 제거
            filename[strcspn(filename, "\r\n")] = '\0';

            // 파일 불러오기
            if (loadFile(filename, &messages, &count, &capacity) == 1) {
                printf("총 %d개의 메시지를 불러왔습니다.\n", count);
            }
        }

        // 2. 기본 정보 출력
        else if (choice == 2) {

            // 저장된 메시지가 없는 경우
            if (messages == NULL || count == 0) {
                printf("먼저 대화 파일을 불러와 주세요.\n");
            }

            else {

                // 참여자 수 계산
                member = countMember(messages, count);

                // 기본 정보 출력
                printf("\n========== 기본 정보 ==========\n");
                printf("총 메시지 수: %d개\n", count);
                printf("참여자 수: %d명\n", member);
                printf("===============================\n");
            }
        }

        // 0. 프로그램 종료
        else if (choice == 0) {
            break;
        }

        // 잘못된 메뉴 번호 입력
        else {
            printf("잘못된 메뉴 번호입니다.\n");
        }
    }

    // 동적할당 메모리 해제
    freeMessages(&messages, &count, &capacity);

    printf("프로그램을 종료합니다.\n");

    return 0;
}

// 메뉴 출력 함수
void printMenu(void) {

    printf("\n========== 카카오톡 분석기 ==========\n");
    printf("1. 파일 불러오기\n");
    printf("2. 기본 정보 (총 메시지 수, 참여자 수)\n");
    printf("0. 종료\n");
    printf("선택 > ");
}