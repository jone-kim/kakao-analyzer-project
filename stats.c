#include <string.h>
#include "stats.h"

int countMember(const SList* list) {
    int memberCount = 0;

    for (Node* p = list->head->next;
        p != list->tail; p = p->next) {

        int duplicate = 0;

        // 현재 노드보다 앞에 같은 참여자가 등장했는지 확인
        for (Node* q = list->head->next;
            q != p; q = q->next) {

            if (strcmp(p->data.sender, q->data.sender) == 0) {
                duplicate = 1;
                break;
            }
        }

        if (!duplicate) {
            memberCount++;
        }
    }

    return memberCount;
}