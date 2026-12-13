#include <stdio.h>
#include <stdlib.h>
#include "message.h"

// 새로운 메시지를 배열에 저장하는 함수
int addMessage(Message** messages, int* count,
    int* capacity, Message newMessage) {

    // 저장 공간이 부족한 경우
    if (*count == *capacity) {

        // 처음 저장하는 경우 10칸 할당
        // 기존 공간이 있다면 2배로 확장
        int newCapacity;

        if (*capacity == 0) {
            newCapacity = 10;
        }
        else {
            newCapacity = (*capacity) * 2;
        }

        // 메시지 저장 공간 동적할당 및 확장
        Message* temp = realloc(
            *messages, sizeof(Message) * newCapacity
        );

        // 동적할당 실패 여부 확인
        if (temp == NULL) {
            printf("메모리 할당에 실패했습니다.\n");
            return 0;
        }

        // 새로운 메모리 주소와 공간 크기 저장
        *messages = temp;
        *capacity = newCapacity;
    }

    // 새로운 메시지를 구조체 배열에 저장
    (*messages)[*count] = newMessage;

    // 저장된 메시지 개수 증가
    (*count)++;

    return 1;
}

// 동적할당한 메모리를 해제하는 함수
void freeMessages(Message** messages, int* count,
    int* capacity) {

    // 메시지마다 따로 할당한 내용(content) 먼저 해제
    for (int i = 0; i < *count; i++) {
        free((*messages)[i].content);
    }

    // 동적할당한 메시지 배열 해제
    free(*messages);

    // 포인터 및 변수 초기화
    *messages = NULL;
    *count = 0;
    *capacity = 0;
}

//realloc()으로 최초할당과 이후 공간 확장을 구현하려고 malloc을 쓰지 않았습니다