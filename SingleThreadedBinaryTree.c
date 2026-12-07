#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
    int rthread;
};

struct Node *root = NULL;

struct Node *createNode(int x) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = x;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->rthread = 0;
    return newNode;
}

void insert(int x) {
    struct Node *curr = root;
    struct Node *parent = NULL;

    while (curr != NULL) {
        parent = curr;
        if (x < curr->data) {
            curr = curr->left;
        } else if (x > curr->data) {
            if (curr->rthread == 0) {
                curr = curr->right;
            } else {
                break;
            }
        } else {
            return;
        }
    }

    struct Node *newNode = createNode(x);

    if (parent == NULL) {
        root = newNode;
    } else if (x < parent->data) {
        parent->left = newNode;
        newNode->right = parent;
        newNode->rthread = 1;
    } else {
        if (parent->rthread == 1) {
            newNode->right = parent->right;
            newNode->rthread = 1;
            parent->rthread = 0;
        }
        parent->right = newNode;
    }
}

struct Node *leftmost(struct Node *curr) {
    if (curr == NULL) return NULL;
    while (curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

void inorder() {
    if (root == NULL) {
        printf("Tree is empty\n");
        return;
    }

    printf("Inorder: ");
    struct Node *curr = leftmost(root);

    while (curr != NULL) {
        printf("%d ", curr->data);
        if (curr->rthread == 1) {
            curr = curr->right;
        } else {
            curr = leftmost(curr->right);
        }
    }
    printf("\n");
}

int main() {
    insert(50);
    insert(30);
    insert(70);
    insert(20);
    insert(40);
    insert(60);
    insert(80);

    inorder();

    return 0;
}