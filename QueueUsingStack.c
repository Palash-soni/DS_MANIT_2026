#include <stdio.h>

#define MAX 100

int s1[MAX], top1 = -1;
int s2[MAX], top2 = -1;

int empty() {
    return top1 == -1 && top2 == -1;
}

int full() {
    return (top1 + 1) + (top2 + 1) >= MAX;
}

void push(int x) {
    if (top1 == MAX - 1) {
        printf("Stack Overflow\n");
        return;
    }
    s1[++top1] = x;
}

int pop() {
    if (top1 == -1) {
        printf("Stack Underflow\n");
        return -1;
    }
    return s1[top1--];
}

void enqueue(int x) {
    if (full()) {
        printf("Queue Overflow\n");
        return;
    }
    push(x);
}

int dequeue() {
    if (empty()) {
        printf("Queue Underflow\n");
        return -1;
    }
    if (top2 == -1) {
        while (top1 != -1) {
            s2[++top2] = pop();
        }
    }
    return s2[top2--];
}

int peek() {
    if (empty()) {
        printf("Queue is empty\n");
        return -1;
    }
    if (top2 == -1) {
        while (top1 != -1) {
            s2[++top2] = pop();
        }
    }
    return s2[top2];
}

void display() {
    if (empty()) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue (front to rear): ");
    for (int i = top2; i >= 0; i--) {
        printf("%d ", s2[i]);
    }
    for (int i = 0; i <= top1; i++) {
        printf("%d ", s1[i]);
    }
    printf("\n");
}

int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);
    display();

    printf("Front element: %d\n", peek());
    printf("Dequeued: %d\n", dequeue());
    display();

    return 0;
}