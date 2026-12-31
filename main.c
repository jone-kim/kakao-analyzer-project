#include <stdio.h>
#include "slist.h"
#include "menu.h"

int main(void) {
    SList list;
    int choice;

    if (!slist_init(&list)) {
        printf("메모리 할당에 실패했습니다.\n");
        return 1;
    }

    while (1) {
        printMenu();
        choice = readChoice();

        if (choice == 1) {
            menuLoadFile(&list);
        }

        else if (choice == 2) {
            menuBasicInfo(&list);
        }
        else if (choice == 3) {
            menuTimeStats(&list);
        }
        else if (choice == 4) {
            menuWordFrequency(&list);
        }
        else if (choice == 0) {
            break;
        }

        else {
            printf("잘못된 메뉴 선택입니다.\n");
        }
    }

    slist_destroy(&list);

    printf("프로그램을 종료합니다.\n");

    return 0;
}