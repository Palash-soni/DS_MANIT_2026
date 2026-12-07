#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node *root = NULL;

struct Node *createNode(int x) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = x;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct Node *insertNode(struct Node *curr, int x) {
    if (curr == NULL) {
        return createNode(x);
    }
    if (x < curr->data) {
        curr->left = insertNode(curr->left, x);
    } else if (x > curr->data) {
        curr->right = insertNode(curr->right, x);
    }
    return curr;
}

int searchNode(struct Node *curr, int key) {
    while (curr != NULL) {
        if (key == curr->data) {
            return 1;
        } else if (key < curr->data) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return 0;
}

struct Node *findMin(struct Node *curr) {
    while (curr != NULL && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

struct Node *deleteNode(struct Node *curr, int key) {
    if (curr == NULL) {
        return NULL;
    }
    if (key < curr->data) {
        curr->left = deleteNode(curr->left, key);
    } else if (key > curr->data) {
        curr->right = deleteNode(curr->right, key);
    } else {
        if (curr->left == NULL) {
            struct Node *temp = curr->right;
            free(curr);
            return temp;
        }
        if (curr->right == NULL) {
            struct Node *temp = curr->left;
            free(curr);
            return temp;
        }
        struct Node *succ = findMin(curr->right);
        curr->data = succ->data;
        curr->right = deleteNode(curr->right, succ->data);
    }
    return curr;
}

void inorder(struct Node *curr) {
    if (curr == NULL) return;
    inorder(curr->left);
    printf("%d ", curr->data);
    inorder(curr->right);
}

void preorder(struct Node *curr) {
    if (curr == NULL) return;
    printf("%d ", curr->data);
    preorder(curr->left);
    preorder(curr->right);
}

void postorder(struct Node *curr) {
    if (curr == NULL) return;
    postorder(curr->left);
    postorder(curr->right);
    printf("%d ", curr->data);
}

void levelOrder(struct Node *curr) {
    if (curr == NULL) {
        printf("Tree is empty");
        return;
    }
    struct Node *q[MAX];
    int front = 0, rear = 0;
    q[rear++] = curr;

    while (front < rear) {
        struct Node *node = q[front++];
        printf("%d ", node->data);
        if (node->left != NULL && rear < MAX) {
            q[rear++] = node->left;
        }
        if (node->right != NULL && rear < MAX) {
            q[rear++] = node->right;
        }
    }
}

int main() {
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++) {
        root = insertNode(root, keys[i]);
    }

    printf("Inorder:    ");
    inorder(root);
    printf("\n");

    printf("Preorder:   ");
    preorder(root);
    printf("\n");

    printf("Postorder:  ");
    postorder(root);
    printf("\n");

    printf("Level-order:");
    levelOrder(root);
    printf("\n");

    printf("Search 40: %s\n", searchNode(root, 40) ? "Found" : "Not Found");

    root = deleteNode(root, 30);
    printf("Inorder after deleting 30: ");
    inorder(root);
    printf("\n");

    return 0;
}