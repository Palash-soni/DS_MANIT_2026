#include <stdio.h>

#define MAX 100

int q[MAX];
int front = 0;
int rear = -1;
int count = 0;

int empty() {
    return count == 0;
}

int full() {
    return count == MAX;
}

void enqueue(int x) {
    if (full()) {
        printf("Queue/Stack Overflow\n");
        return;
    }
    rear = (rear + 1) % MAX;
    q[rear] = x;
    count++;
}

int dequeue() {
    if (empty()) {
        printf("Queue/Stack Underflow\n");
        return -1;
    }
    int val = q[front];
    front = (front + 1) % MAX;
    count--;
    return val;
}

void push(int x) {
    if (full()) {
        printf("Stack Overflow\n");
        return;
    }
    int n = count;
    enqueue(x);
    for (int i = 0; i < n; i++) {
        enqueue(dequeue());
    }
}

int pop() {
    if (empty()) {
        printf("Stack Underflow\n");
        return -1;
    }
    return dequeue();
}

int peek() {
    if (empty()) {
        printf("Stack is empty\n");
        return -1;
    }
    return q[front];
}

void display() {
    if (empty()) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack (top to bottom): ");
    for (int i = 0; i < count; i++) {
        int idx = (front + i) % MAX;
        printf("%d ", q[idx]);
    }
    printf("\n");
}

int main() {
    push(10);
    push(20);
    push(30);
    display();

    printf("Top element: %d\n", peek());
    printf("Popped: %d\n", pop());
    display();

    return 0;
}