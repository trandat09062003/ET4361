/*
 * Assignment 4 - Exercise 2: Binary search tree
 */

#include <stdio.h>
#include <stdlib.h>

struct tnode {
    int data;
    struct tnode* left;
    struct tnode* right;
};

struct tnode* talloc(int data) {
    struct tnode* n = (struct tnode*)malloc(sizeof(struct tnode));
    if (n == NULL) {
        fprintf(stderr, "talloc: malloc failed\n");
        return NULL;
    }
    n->data = data;
    n->left = NULL;
    n->right = NULL;
    return n;
}

struct tnode* addnode(struct tnode* root, int data) {
    if (root == NULL)
        return talloc(data);
    if (data < root->data)
        root->left = addnode(root->left, data);
    else if (data > root->data)
        root->right = addnode(root->right, data);
    return root;
}

void preorder(struct tnode* root) {
    if (root == NULL)
        return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void inorder(struct tnode* root) {
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

int deltree(struct tnode* root) {
    if (root == NULL)
        return 0;
    int n = deltree(root->left) + deltree(root->right) + 1;
    free(root);
    return n;
}

int main(void) {
    struct tnode* root = NULL;
    int values[] = {3, 1, 0, 2, 8, 6, 5, 9};
    size_t n = sizeof(values) / sizeof(values[0]);

    printf("--- Insert sequence: ");
    for (size_t i = 0; i < n; i++) {
        printf("%d ", values[i]);
        root = addnode(root, values[i]);
    }
    printf("---\n");

    printf("preorder:  ");
    preorder(root);
    printf("\n");

    printf("inorder:   ");
    inorder(root);
    printf("\n");

    int deleted = deltree(root);
    root = NULL;
    printf("deltree: deleted %d nodes\n", deleted);

    return 0;
}
