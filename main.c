#pragma warning(disable:4996)
#include <stdio.h>
#include "message.h"
#include "menu.h"

int main(void) {

    // 메시지 배열 및 변수 초기화
    Message* messages = NULL;
    int count = 0;
    int capacity = 0;
    int choice;

    // 종료를 선택할 때까지 반복
    while (1) {

        printMenu();
        choice = readChoice();

        if (choice == 1) {
            menuLoadFile(&messages, &count, &capacity);
        }
        else if (choice == 2) {
            menuBasicInfo(messages, count);
        }
        else if (choice == 0) {
            break;
        }
        else {
            printf("잘못된 메뉴 번호입니다.\n");
        }
    }

    // 동적할당 메모리 해제
    freeMessages(&messages, &count, &capacity);

    printf("프로그램을 종료합니다.\n");

    return 0;
}
