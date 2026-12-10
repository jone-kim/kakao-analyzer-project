#pragma warning(disable:4996)
#include <stdio.h>
#include <string.h>
#include "calcul.h"

// 참여자 수 계산 함수
int countMember(Message* messages, int count) {

    int member = 0;
    int duplicate;

    // 전체 메시지를 순서대로 검사
    for (int i = 0; i < count; i++) {

        // 중복 여부 초기화
        duplicate = 0;

        // 현재 메시지보다 앞에 있는 메시지 검사
        for (int j = 0; j < i; j++) {

            // 보낸 사람의 이름 비교
            if (strcmp(messages[i].sender,
                messages[j].sender) == 0) {

                duplicate = 1;
                break;
            }
        }

        // 중복되지 않는 이름이면 참여자 수 증가
        if (duplicate == 0) {
            member++;
        }
    }

    return member;
}