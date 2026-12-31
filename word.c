#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "word.h"

// 같은 단어가 있으면 빈도를 증가시키고, 없으면 새로 저장
static int addWord(Word** words, int* count,
    int* capacity, const char* token) {

    for (int i = 0; i < *count; i++) {
        if (strcmp((*words)[i].word, token) == 0) {
            (*words)[i].count++;
            return 1;
        }
    }

    // 단어 종류를 미리 알 수 없으므로 필요할 때 배열 확장
    if (*count == *capacity) {
        int newCapacity = (*capacity == 0) ? 10 : *capacity * 2;

        Word* temp = realloc(*words,
            sizeof(Word) * newCapacity);

        if (temp == NULL) {
            return 0;
        }

        *words = temp;
        *capacity = newCapacity;
    }

    char* copy = malloc(strlen(token) + 1);

    if (copy == NULL) {
        return 0;
    }

    strcpy(copy, token);

    (*words)[*count].word = copy;
    (*words)[*count].count = 1;

    (*count)++;

    return 1;
}

// 등장 횟수 기준 내림차순 정렬
static int compareWords(const void* a, const void* b) {
    const Word* w1 = a;
    const Word* w2 = b;

    if (w1->count != w2->count) {
        return w2->count - w1->count;
    }

    return strcmp(w1->word, w2->word);
}

static void freeWords(Word* words, int count) {
    for (int i = 0; i < count; i++) {
        free(words[i].word);
    }

    free(words);
}

void printWordFrequency(const SList* list) {
    Word* words = NULL;
    int count = 0;
    int capacity = 0;

    const char* delimiters =
        " \t\r\n.,!?;:()[]\"";

    for (Node* p = list->head->next;
        p != list->tail; p = p->next) {

        // strtok이 원본 메시지를 변경하지 않도록 복사본 사용
        char* copy = malloc(strlen(p->data.content) + 1);

        if (copy == NULL) {
            goto fail;
        }

        strcpy(copy, p->data.content);

        char* token = strtok(copy, delimiters);

        while (token != NULL) {

            if (!addWord(&words, &count, &capacity, token)) {
                free(copy);
                goto fail;
            }

            token = strtok(NULL, delimiters);
        }

        free(copy);
    }

    if (count == 0) {
        printf("분석할 단어가 없습니다.\n");
        freeWords(words, count);
        return;
    }

    qsort(words, count, sizeof(Word), compareWords);

    printf("\n========== 단어 빈도 TOP 10 ==========\n");

    int limit = (count < 10) ? count : 10;

    for (int i = 0; i < limit; i++) {
        printf("%d. %s: %d회\n",
            i + 1, words[i].word, words[i].count);
    }

    freeWords(words, count);

    return;

fail:
    freeWords(words, count);
    printf("단어 빈도 분석 중 오류가 발생했습니다.\n");
}