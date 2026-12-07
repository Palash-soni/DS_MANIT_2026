#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
    int lthread; /* 1 means left points to inorder predecessor, 0 means child */
    int rthread; /* 1 means right points to inorder successor, 0 means child */
};

struct Node *root = NULL;

struct Node *createNode(int x) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = x;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->lthread = 1;
    newNode->rthread = 1;
    return newNode;
}

void insert(int x) {
    struct Node *curr = root;
    struct Node *parent = NULL;

    while (curr != NULL) {
        if (x == curr->data) {
            return;
        }
        parent = curr;
        if (x < curr->data) {
            if (curr->lthread == 0) {
                curr = curr->left;
            } else {
                break;
            }
        } else {
            if (curr->rthread == 0) {
                curr = curr->right;
            } else {
                break;
            }
        }
    }

    struct Node *newNode = createNode(x);

    if (parent == NULL) {
        root = newNode;
        return;
    }

    if (x < parent->data) {
        newNode->left = parent->left;
        newNode->right = parent;
        parent->lthread = 0;
        parent->left = newNode;
    } else {
        newNode->left = parent;
        newNode->right = parent->right;
        parent->rthread = 0;
        parent->right = newNode;
    }
}

struct Node *leftmost(struct Node *curr) {
    if (curr == NULL) return NULL;
    while (curr->lthread == 0 && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

struct Node *rightmost(struct Node *curr) {
    if (curr == NULL) return NULL;
    while (curr->rthread == 0 && curr->right != NULL) {
        curr = curr->right;
    }
    return curr;
}

void inorderForward() {
    if (root == NULL) {
        printf("Tree is empty\n");
        return;
    }
    printf("Inorder Forward: ");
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

void inorderReverse() {
    if (root == NULL) {
        printf("Tree is empty\n");
        return;
    }
    printf("Inorder Reverse: ");
    struct Node *curr = rightmost(root);
    while (curr != NULL) {
        printf("%d ", curr->data);
        if (curr->lthread == 1) {
            curr = curr->left;
        } else {
            curr = rightmost(curr->left);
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

    inorderForward();
    inorderReverse();

    return 0;
}