#include <stdio.h>

#define MAX 100

int dq[MAX];
int front = -1;
int rear = -1;

int empty() {
    return front == -1;
}

int full() {
    return (front == 0 && rear == MAX - 1) || (front == (rear + 1) % MAX);
}

void insertFront(int x) {
    if (full()) {
        printf("Deque Overflow\n");
        return;
    }
    if (empty()) {
        front = rear = 0;
    } else if (front == 0) {
        front = MAX - 1;
    } else {
        front--;
    }
    dq[front] = x;
}

void insertRear(int x) {
    if (full()) {
        printf("Deque Overflow\n");
        return;
    }
    if (empty()) {
        front = rear = 0;
    } else if (rear == MAX - 1) {
        rear = 0;
    } else {
        rear++;
    }
    dq[rear] = x;
}

int deleteFront() {
    if (empty()) {
        printf("Deque Underflow\n");
        return -1;
    }
    int val = dq[front];
    if (front == rear) {
        front = rear = -1;
    } else if (front == MAX - 1) {
        front = 0;
    } else {
        front++;
    }
    return val;
}

int deleteRear() {
    if (empty()) {
        printf("Deque Underflow\n");
        return -1;
    }
    int val = dq[rear];
    if (front == rear) {
        front = rear = -1;
    } else if (rear == 0) {
        rear = MAX - 1;
    } else {
        rear--;
    }
    return val;
}

int peekFront() {
    if (empty()) {
        printf("Deque is empty\n");
        return -1;
    }
    return dq[front];
}

int peekRear() {
    if (empty()) {
        printf("Deque is empty\n");
        return -1;
    }
    return dq[rear];
}

void display() {
    if (empty()) {
        printf("Deque is empty\n");
        return;
    }
    printf("Deque (front to rear): ");
    int i = front;
    while (1) {
        printf("%d ", dq[i]);
        if (i == rear) break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}

int main() {
    insertRear(10);
    insertRear(20);
    insertFront(5);
    display();

    printf("Front: %d, Rear: %d\n", peekFront(), peekRear());
    printf("Deleted Front: %d\n", deleteFront());
    printf("Deleted Rear: %d\n", deleteRear());
    display();

    return 0;
}