#ifndef MESSAGE_H
#define MESSAGE_H

// 메시지 한 건을 저장하는 구조체
typedef struct {
    char sender[100];
    char date[50];
    char time[30];
    char* content;    // 메시지 길이에 맞게 동적할당
} Message;

int addMessage(Message** messages, int* count,
    int* capacity, Message newMessage);

void freeMessages(Message** messages, int* count,
    int* capacity);

#endif