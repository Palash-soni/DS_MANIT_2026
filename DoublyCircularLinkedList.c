#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

struct Node *head = NULL;

int empty() {
    return head == NULL;
}

void insertFront(int x) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = x;

    if (empty()) {
        newNode->next = newNode;
        newNode->prev = newNode;
        head = newNode;
        return;
    }

    struct Node *last = head->prev;
    newNode->next = head;
    newNode->prev = last;
    last->next = newNode;
    head->prev = newNode;
    head = newNode;
}

void insertRear(int x) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = x;

    if (empty()) {
        newNode->next = newNode;
        newNode->prev = newNode;
        head = newNode;
        return;
    }

    struct Node *last = head->prev;
    newNode->next = head;
    newNode->prev = last;
    last->next = newNode;
    head->prev = newNode;
}

int deleteFront() {
    if (empty()) {
        printf("List is empty\n");
        return -1;
    }

    int val = head->data;
    if (head->next == head) {
        free(head);
        head = NULL;
        return val;
    }

    struct Node *last = head->prev;
    struct Node *temp = head;
    head = head->next;
    head->prev = last;
    last->next = head;
    free(temp);
    return val;
}

int deleteRear() {
    if (empty()) {
        printf("List is empty\n");
        return -1;
    }

    struct Node *last = head->prev;
    int val = last->data;

    if (head->next == head) {
        free(head);
        head = NULL;
        return val;
    }

    struct Node *newLast = last->prev;
    newLast->next = head;
    head->prev = newLast;
    free(last);
    return val;
}

void displayForward() {
    if (empty()) {
        printf("List is empty\n");
        return;
    }

    printf("Forward: ");
    struct Node *curr = head;
    do {
        printf("%d ", curr->data);
        curr = curr->next;
    } while (curr != head);
    printf("\n");
}

void displayBackward() {
    if (empty()) {
        printf("List is empty\n");
        return;
    }

    printf("Backward: ");
    struct Node *last = head->prev;
    struct Node *curr = last;
    do {
        printf("%d ", curr->data);
        curr = curr->prev;
    } while (curr != last);
    printf("\n");
}

int main() {
    insertRear(10);
    insertRear(20);
    insertFront(5);
    displayForward();
    displayBackward();

    printf("Deleted Front: %d\n", deleteFront());
    printf("Deleted Rear: %d\n", deleteRear());
    displayForward();

    return 0;
}