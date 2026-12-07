#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node *root = NULL;

struct Node *createNode(int x) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = x;
    n->left = NULL;
    n->right = NULL;
    return n;
}

int searchIndex(int inorder[], int start, int end, int val) {
    for (int i = start; i <= end; i++) {
        if (inorder[i] == val) {
            return i;
        }
    }
    return -1;
}

struct Node *buildFromInPost(int inorder[], int postorder[], int inStart, int inEnd, int *postIndex) {
    if (inStart > inEnd) {
        return NULL;
    }

    int rootVal = postorder[*postIndex];
    (*postIndex)--;

    struct Node *node = createNode(rootVal);

    if (inStart == inEnd) {
        return node;
    }

    int inIdx = searchIndex(inorder, inStart, inEnd, rootVal);

    /* Build right subtree first because postIndex moves backward from the end */
    node->right = buildFromInPost(inorder, postorder, inIdx + 1, inEnd, postIndex);
    node->left = buildFromInPost(inorder, postorder, inStart, inIdx - 1, postIndex);

    return node;
}

void inorderPrint(struct Node *curr) {
    if (curr == NULL) return;
    inorderPrint(curr->left);
    printf("%d ", curr->data);
    inorderPrint(curr->right);
}

void preorderPrint(struct Node *curr) {
    if (curr == NULL) return;
    printf("%d ", curr->data);
    preorderPrint(curr->left);
    preorderPrint(curr->right);
}

void postorderPrint(struct Node *curr) {
    if (curr == NULL) return;
    postorderPrint(curr->left);
    postorderPrint(curr->right);
    printf("%d ", curr->data);
}

int main() {
    int inorder[]   = {20, 30, 40, 50, 60, 70, 80};
    int postorder[] = {20, 40, 30, 60, 80, 70, 50};
    int n = 7;
    int postIndex = n - 1;

    root = buildFromInPost(inorder, postorder, 0, n - 1, &postIndex);

    printf("Inorder:   ");
    inorderPrint(root);
    printf("\n");

    printf("Postorder: ");
    postorderPrint(root);
    printf("\n");

    printf("Preorder:  ");
    preorderPrint(root);
    printf("\n");

    return 0;
}