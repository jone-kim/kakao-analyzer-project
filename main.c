#pragma warning(disable:4996)
#include <stdio.h>
#include "message.h"
#include "menu.h"

int main(void) {

    Message* messages = NULL;
    int count = 0;
    int capacity = 0;
    int choice;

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

    freeMessages(&messages, &count, &capacity);

    printf("프로그램을 종료합니다.\n");

    return 0;
}