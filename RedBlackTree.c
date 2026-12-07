#include <stdio.h>
#include <stdlib.h>

#define RED 0
#define BLACK 1

struct Node {
    int data;
    int color;
    struct Node *left;
    struct Node *right;
    struct Node *parent;
};

struct Node *root = NULL;

struct Node *createNode(int x) {
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    n->data = x;
    n->color = RED;
    n->left = NULL;
    n->right = NULL;
    n->parent = NULL;
    return n;
}

int getColor(struct Node *n) {
    return n == NULL ? BLACK : n->color;
}

void leftRotate(struct Node *x) {
    struct Node *y = x->right;
    if (y == NULL) return;

    x->right = y->left;
    if (y->left != NULL) {
        y->left->parent = x;
    }

    y->parent = x->parent;
    if (x->parent == NULL) {
        root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }

    y->left = x;
    x->parent = y;
}

void rightRotate(struct Node *y) {
    struct Node *x = y->left;
    if (x == NULL) return;

    y->left = x->right;
    if (x->right != NULL) {
        x->right->parent = y;
    }

    x->parent = y->parent;
    if (y->parent == NULL) {
        root = x;
    } else if (y == y->parent->left) {
        y->parent->left = x;
    } else {
        y->parent->right = x;
    }

    x->right = y;
    y->parent = x;
}

void insertFixup(struct Node *z) {
    while (z != root && z->parent != NULL && z->parent->color == RED) {
        struct Node *p = z->parent;
        struct Node *gp = p->parent;
        if (gp == NULL) break;

        if (p == gp->left) {
            struct Node *u = gp->right;
            /* Case 1: Uncle is RED */
            if (getColor(u) == RED) {
                p->color = BLACK;
                u->color = BLACK;
                gp->color = RED;
                z = gp;
            } else {
                /* Case 2: z is right child -> left rotate p */
                if (z == p->right) {
                    z = p;
                    leftRotate(z);
                    p = z->parent;
                    gp = p->parent;
                }
                /* Case 3: z is left child -> recolor and right rotate gp */
                p->color = BLACK;
                gp->color = RED;
                rightRotate(gp);
            }
        } else {
            struct Node *u = gp->left;
            /* Mirror Case 1: Uncle is RED */
            if (getColor(u) == RED) {
                p->color = BLACK;
                u->color = BLACK;
                gp->color = RED;
                z = gp;
            } else {
                /* Mirror Case 2: z is left child -> right rotate p */
                if (z == p->left) {
                    z = p;
                    rightRotate(z);
                    p = z->parent;
                    gp = p->parent;
                }
                /* Mirror Case 3: z is right child -> recolor and left rotate gp */
                p->color = BLACK;
                gp->color = RED;
                leftRotate(gp);
            }
        }
    }
    if (root != NULL) {
        root->color = BLACK;
    }
}

void insertNode(int x) {
    struct Node *z = createNode(x);
    struct Node *curr = root;
    struct Node *parent = NULL;

    while (curr != NULL) {
        parent = curr;
        if (x < curr->data) {
            curr = curr->left;
        } else if (x > curr->data) {
            curr = curr->right;
        } else {
            free(z);
            return;
        }
    }

    z->parent = parent;
    if (parent == NULL) {
        root = z;
    } else if (x < parent->data) {
        parent->left = z;
    } else {
        parent->right = z;
    }

    insertFixup(z);
}

void transplant(struct Node *u, struct Node *v) {
    if (u->parent == NULL) {
        root = v;
    } else if (u == u->parent->left) {
        u->parent->left = v;
    } else {
        u->parent->right = v;
    }
    if (v != NULL) {
        v->parent = u->parent;
    }
}

struct Node *treeMinimum(struct Node *n) {
    while (n != NULL && n->left != NULL) {
        n = n->left;
    }
    return n;
}

/* Helper tracks a temporary double-black marker when x is NULL */
void deleteFixup(struct Node *x, struct Node *xParent) {
    while (x != root && getColor(x) == BLACK && xParent != NULL) {
        if (x == xParent->left) {
            struct Node *w = xParent->right;
            /* Case 1: Sibling w is RED */
            if (getColor(w) == RED) {
                w->color = BLACK;
                xParent->color = RED;
                leftRotate(xParent);
                w = xParent->right;
            }
            if (w == NULL) break;

            /* Case 2: w and both children of w are BLACK */
            if (getColor(w->left) == BLACK && getColor(w->right) == BLACK) {
                w->color = RED;
                x = xParent;
                xParent = x->parent;
            } else {
                /* Case 3: w->right is BLACK, w->left is RED */
                if (getColor(w->right) == BLACK) {
                    if (w->left != NULL) w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(w);
                    w = xParent->right;
                }
                /* Case 4: w->right is RED */
                w->color = xParent->color;
                xParent->color = BLACK;
                if (w->right != NULL) w->right->color = BLACK;
                leftRotate(xParent);
                x = root;
                break;
            }
        } else {
            struct Node *w = xParent->left;
            /* Mirror Case 1: Sibling w is RED */
            if (getColor(w) == RED) {
                w->color = BLACK;
                xParent->color = RED;
                rightRotate(xParent);
                w = xParent->left;
            }
            if (w == NULL) break;

            /* Mirror Case 2: w and both children of w are BLACK */
            if (getColor(w->left) == BLACK && getColor(w->right) == BLACK) {
                w->color = RED;
                x = xParent;
                xParent = x->parent;
            } else {
                /* Mirror Case 3: w->left is BLACK, w->right is RED */
                if (getColor(w->left) == BLACK) {
                    if (w->right != NULL) w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(w);
                    w = xParent->left;
                }
                /* Mirror Case 4: w->left is RED */
                w->color = xParent->color;
                xParent->color = BLACK;
                if (w->left != NULL) w->left->color = BLACK;
                rightRotate(xParent);
                x = root;
                break;
            }
        }
    }
    if (x != NULL) {
        x->color = BLACK;
    }
}

void deleteNode(int key) {
    struct Node *z = root;
    while (z != NULL && z->data != key) {
        if (key < z->data) {
            z = z->left;
        } else {
            z = z->right;
        }
    }
    if (z == NULL) return;

    struct Node *y = z;
    int yOrigColor = y->color;
    struct Node *x = NULL;
    struct Node *xParent = NULL;

    if (z->left == NULL) {
        x = z->right;
        xParent = z->parent;
        transplant(z, z->right);
    } else if (z->right == NULL) {
        x = z->left;
        xParent = z->parent;
        transplant(z, z->left);
    } else {
        y = treeMinimum(z->right);
        yOrigColor = y->color;
        x = y->right;
        if (y->parent == z) {
            xParent = y;
        } else {
            xParent = y->parent;
            transplant(y, y->right);
            y->right = z->right;
            if (y->right != NULL) y->right->parent = y;
        }
        transplant(z, y);
        y->left = z->left;
        if (y->left != NULL) y->left->parent = y;
        y->color = z->color;
    }

    free(z);

    if (yOrigColor == BLACK) {
        deleteFixup(x, xParent);
    }
}

void inorder(struct Node *curr) {
    if (curr == NULL) return;
    inorder(curr->left);
    printf("%d(%c) ", curr->data, curr->color == RED ? 'R' : 'B');
    inorder(curr->right);
}

int main() {
    int keys[] = {20, 15, 25, 10, 5, 30, 22, 27};
    for (int i = 0; i < 8; i++) {
        insertNode(keys[i]);
    }

    printf("Inorder after insertions: ");
    inorder(root);
    printf("\n");

    deleteNode(15);
    deleteNode(20);

    printf("Inorder after deletions:  ");
    inorder(root);
    printf("\n");

    return 0;
}