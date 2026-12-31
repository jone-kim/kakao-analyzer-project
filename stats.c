#pragma warning(disable:4996)
#include <stdio.h>
#include <string.h>
#include "stats.h"

int countMember(Message* messages, int count) {

    int member = 0;
    int duplicate;

    for (int i = 0; i < count; i++) {

        duplicate = 0;

        // 동일한 참여자의 중복 집계를 방지하기 위해 이전 메시지 검사
        for (int j = 0; j < i; j++) {

            if (strcmp(messages[i].sender,
                messages[j].sender) == 0) {

                duplicate = 1;
                break;
            }
        }

        // 처음 등장한 참여자만 집계
        if (duplicate == 0) {
            member++;
        }
    }

    return member;
}