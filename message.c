#include <stdio.h>
#include <stdlib.h>
#include "message.h"

int addMessage(Message** messages, int* count,
    int* capacity, Message newMessage) {

    if (*count == *capacity) {

        int newCapacity;

        // 메모리 재할당 횟수를 줄이기 위해 기존 용량의 2배로 확장
        if (*capacity == 0) {
            newCapacity = 10;
        }
        else {
            newCapacity = (*capacity) * 2;
        }

        // 최초 할당과 이후 공간 확장을 하나의 함수로 처리하기 위해 realloc 사용
        Message* temp = realloc(
            *messages, sizeof(Message) * newCapacity
        );

        if (temp == NULL) {
            printf("메모리 할당에 실패했습니다.\n");
            return 0;
        }

        *messages = temp;
        *capacity = newCapacity;
    }

    (*messages)[*count] = newMessage;
    (*count)++;

    return 1;
}

void freeMessages(Message** messages, int* count,
    int* capacity) {

    // 메모리 누수를 방지하기 위해 메시지별 content를 먼저 해제
    for (int i = 0; i < *count; i++) {
        free((*messages)[i].content);
    }

    free(*messages);

    *messages = NULL;
    *count = 0;
    *capacity = 0;
}