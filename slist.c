#include <stdio.h>
#include <stdlib.h>
#include "slist.h"

int slist_init(SList* list) {
    list->head = malloc(sizeof(Node));
    list->tail = malloc(sizeof(Node));

    if (list->head == NULL || list->tail == NULL) {
        free(list->head);
        free(list->tail);

        list->head = list->tail = list->last = NULL;
        list->count = 0;
        return 0;
    }

    list->head->next = list->tail;
    list->tail->next = NULL;
    list->last = list->head;
    list->count = 0;

    return 1;
}

static Node* new_node(Message data) {
    Node* node = malloc(sizeof(Node));

    if (node != NULL) {
        node->data = data;
    }

    return node;
}

int slist_push_back(SList* list, Message data) {
    Node* node = new_node(data);

    if (node == NULL) {
        return 0;
    }

    // last를 이용해 전체 순회 없이 마지막에 추가
    node->next = list->tail;
    list->last->next = node;
    list->last = node;
    list->count++;

    return 1;
}

void slist_print(const SList* list) {
    for (Node* p = list->head->next;
        p != list->tail; p = p->next) {

        printf("[%s] [%s] [%s] %s\n",
            p->data.date,
            p->data.sender,
            p->data.time,
            p->data.content);
    }

    printf("총 %d개의 메시지\n", list->count);
}

void slist_destroy(SList* list) {
    if (list->head == NULL) {
        return;
    }

    Node* p = list->head->next;

    // 실제 메시지 노드와 메시지 내용 해제
    while (p != list->tail) {
        Node* next = p->next;

        free(p->data.content);
        free(p);

        p = next;
    }

    // 더미 노드는 별도로 해제
    free(list->head);
    free(list->tail);

    list->head = list->tail = list->last = NULL;
    list->count = 0;
}