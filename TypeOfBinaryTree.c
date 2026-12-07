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

int countNodes(struct Node *curr) {
    if (curr == NULL) return 0;
    return 1 + countNodes(curr->left) + countNodes(curr->right);
}

int height(struct Node *curr) {
    if (curr == NULL) return 0;
    int lh = height(curr->left);
    int rh = height(curr->right);
    return 1 + (lh > rh ? lh : rh);
}

/* Every node has 0 or 2 children */
int isFull(struct Node *curr) {
    if (curr == NULL) return 1;
    if (curr->left == NULL && curr->right == NULL) return 1;
    if (curr->left != NULL && curr->right != NULL) {
        return isFull(curr->left) && isFull(curr->right);
    }
    return 0;
}

/* All levels except possibly the last are full; last level filled left-to-right */
int isComplete(struct Node *curr) {
    if (curr == NULL) return 1;
    struct Node *q[MAX];
    int front = 0, rear = 0;
    int seenNull = 0;

    q[rear++] = curr;
    while (front < rear) {
        struct Node *node = q[front++];
        if (node == NULL) {
            seenNull = 1;
        } else {
            if (seenNull) return 0;
            if (rear + 1 < MAX) {
                q[rear++] = node->left;
                q[rear++] = node->right;
            }
        }
    }
    return 1;
}

/* All internal nodes have 2 children and all leaves are at the same level */
int isPerfectRec(struct Node *curr, int depth, int level) {
    if (curr == NULL) return 1;
    if (curr->left == NULL && curr->right == NULL) {
        return depth == level + 1;
    }
    if (curr->left == NULL || curr->right == NULL) return 0;
    return isPerfectRec(curr->left, depth, level + 1) &&
           isPerfectRec(curr->right, depth, level + 1);
}

int isPerfect(struct Node *curr) {
    int d = height(curr);
    return isPerfectRec(curr, d, 0);
}

/* Height difference of left and right subtrees is at most 1 for every node */
int isBalanced(struct Node *curr) {
    if (curr == NULL) return 1;
    int lh = height(curr->left);
    int rh = height(curr->right);
    int diff = lh - rh;
    if (diff < 0) diff = -diff;
    return diff <= 1 && isBalanced(curr->left) && isBalanced(curr->right);
}

/* Every node has at most one child (left-skewed or right-skewed) */
int isSkewed(struct Node *curr) {
    if (curr == NULL || (curr->left == NULL && curr->right == NULL)) return 1;
    if (curr->left != NULL && curr->right != NULL) return 0;
    if (curr->left != NULL) return isSkewed(curr->left);
    return isSkewed(curr->right);
}

void checkTreeTypes(struct Node *curr) {
    if (curr == NULL) {
        printf("Tree is empty.\n");
        return;
    }
    printf("Nodes: %d, Height: %d\n", countNodes(curr), height(curr));
    printf("Full:     %s\n", isFull(curr) ? "Yes" : "No");
    printf("Complete: %s\n", isComplete(curr) ? "Yes" : "No");
    printf("Perfect:  %s\n", isPerfect(curr) ? "Yes" : "No");
    printf("Balanced: %s\n", isBalanced(curr) ? "Yes" : "No");
    printf("Skewed:   %s\n", isSkewed(curr) ? "Yes" : "No");
}

int main() {
    /* Example tree:
            1
           / \
          2   3
         / \
        4   5
    */
    root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);

    checkTreeTypes(root);

    return 0;
}