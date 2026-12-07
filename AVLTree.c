#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
    int height;
};

struct Node *root = NULL;

int height(struct Node *n) {
    return n == NULL ? 0 : n->height;
}

int maxInt(int a, int b) {
    return a > b ? a : b;
}

struct Node *createNode(int x) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = x;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->height = 1;
    return newNode;
}

int getBalance(struct Node *n) {
    if (n == NULL) return 0;
    return height(n->left) - height(n->right);
}

struct Node *rightRotate(struct Node *y) {
    struct Node *x = y->left;
    struct Node *t2 = x->right;

    x->right = y;
    y->left = t2;

    y->height = 1 + maxInt(height(y->left), height(y->right));
    x->height = 1 + maxInt(height(x->left), height(x->right));

    return x;
}

struct Node *leftRotate(struct Node *x) {
    struct Node *y = x->right;
    struct Node *t2 = y->left;

    y->left = x;
    x->right = t2;

    x->height = 1 + maxInt(height(x->left), height(x->right));
    y->height = 1 + maxInt(height(y->left), height(y->right));

    return y;
}

struct Node *insertNode(struct Node *curr, int x) {
    if (curr == NULL) return createNode(x);

    if (x < curr->data) {
        curr->left = insertNode(curr->left, x);
    } else if (x > curr->data) {
        curr->right = insertNode(curr->right, x);
    } else {
        return curr;
    }

    curr->height = 1 + maxInt(height(curr->left), height(curr->right));
    int bf = getBalance(curr);

    /* Left-Left case */
    if (bf > 1 && x < curr->left->data) {
        return rightRotate(curr);
    }
    /* Right-Right case */
    if (bf < -1 && x > curr->right->data) {
        return leftRotate(curr);
    }
    /* Left-Right case */
    if (bf > 1 && x > curr->left->data) {
        curr->left = leftRotate(curr->left);
        return rightRotate(curr);
    }
    /* Right-Left case */
    if (bf < -1 && x < curr->right->data) {
        curr->right = rightRotate(curr->right);
        return leftRotate(curr);
    }

    return curr;
}

struct Node *minValueNode(struct Node *curr) {
    struct Node *temp = curr;
    while (temp != NULL && temp->left != NULL) {
        temp = temp->left;
    }
    return temp;
}

struct Node *deleteNode(struct Node *curr, int key) {
    if (curr == NULL) return NULL;

    if (key < curr->data) {
        curr->left = deleteNode(curr->left, key);
    } else if (key > curr->data) {
        curr->right = deleteNode(curr->right, key);
    } else {
        if (curr->left == NULL || curr->right == NULL) {
            struct Node *temp = curr->left ? curr->left : curr->right;
            if (temp == NULL) {
                temp = curr;
                curr = NULL;
            } else {
                *curr = *temp;
            }
            free(temp);
        } else {
            struct Node *succ = minValueNode(curr->right);
            curr->data = succ->data;
            curr->right = deleteNode(curr->right, succ->data);
        }
    }

    if (curr == NULL) return NULL;

    curr->height = 1 + maxInt(height(curr->left), height(curr->right));
    int bf = getBalance(curr);

    /* Left-Left case */
    if (bf > 1 && getBalance(curr->left) >= 0) {
        return rightRotate(curr);
    }
    /* Left-Right case */
    if (bf > 1 && getBalance(curr->left) < 0) {
        curr->left = leftRotate(curr->left);
        return rightRotate(curr);
    }
    /* Right-Right case */
    if (bf < -1 && getBalance(curr->right) <= 0) {
        return leftRotate(curr);
    }
    /* Right-Left case */
    if (bf < -1 && getBalance(curr->right) > 0) {
        curr->right = rightRotate(curr->right);
        return leftRotate(curr);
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

int main() {
    int keys[] = {30, 20, 40, 10, 25, 50, 5};
    for (int i = 0; i < 7; i++) {
        root = insertNode(root, keys[i]);
    }

    printf("Preorder after insertions: ");
    preorder(root);
    printf("\n");

    printf("Inorder (sorted): ");
    inorder(root);
    printf("\n");

    root = deleteNode(root, 40);
    printf("Preorder after deleting 40: ");
    preorder(root);
    printf("\n");

    return 0;
}