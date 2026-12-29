#ifndef MESSAGE_H
#define MESSAGE_H

// 메시지 한 건을 저장하는 구조체
typedef struct {
    char sender[100];     // 보낸 사람
    char date[50];        // 보낸 날짜
    char time[30];        // 보낸 시각
    char* content;        // 메시지 내용 (길이에 맞게 동적할당)
} Message;

// 메시지 저장 함수 선언
int addMessage(Message** messages, int* count,
    int* capacity, Message newMessage);

// 동적할당 메모리 해제 함수 선언
void freeMessages(Message** messages, int* count,
    int* capacity);

#endif
