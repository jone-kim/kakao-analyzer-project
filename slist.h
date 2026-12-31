#ifndef SLIST_H
#define SLIST_H

#include "message.h"

typedef struct Node {
    Message data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;   // 맨앞 더미 노드
    Node* tail;   // 맨뒤 더미 노드
    Node* last;   // 마지막 실제 노드, 비어 있으면 head
    int count;
} SList;

int slist_init(SList* list);

int slist_push_back(SList* list, Message data);

void slist_print(const SList* list);

void slist_destroy(SList* list);

#endif#pragma once
