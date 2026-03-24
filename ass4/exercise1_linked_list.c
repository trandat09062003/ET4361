/*
 * Assignment 4 - Exercise 1: Singly linked list
 */

#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node* next;
};

void display(struct node* head) {
    struct node* p = head;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

struct node* addback(struct node* head, int data) {
    struct node* new_node = (struct node*)malloc(sizeof(struct node));
    if (new_node == NULL) {
        fprintf(stderr, "addback: malloc failed\n");
        return head;
    }
    new_node->data = data;
    new_node->next = NULL;

    if (head == NULL)
        return new_node;

    struct node* p = head;
    while (p->next != NULL)
        p = p->next;
    p->next = new_node;
    return head;
}

struct node* find(struct node* head, int data) {
    struct node* p = head;
    while (p != NULL) {
        if (p->data == data)
            return p;
        p = p->next;
    }
    return NULL;
}

struct node* delnode(struct node* head, struct node* pelement) {
    if (head == NULL || pelement == NULL)
        return head;

    if (pelement == head) {
        struct node* next = head->next;
        free(head);
        return next;
    }

    struct node* cur = head;
    while (cur->next != NULL && cur->next != pelement)
        cur = cur->next;
    if (cur->next == pelement) {
        cur->next = pelement->next;
        free(pelement);
    }
    return head;
}

void freelist(struct node* head) {
    struct node* p = head;
    while (p != NULL) {
        struct node* next = p->next;
        free(p);
        p = next;
    }
}

int main(void) {
    struct node* head = NULL;

    printf("--- Build list with addback ---\n");
    head = addback(head, 10);
    head = addback(head, 20);
    head = addback(head, 30);
    printf("display: ");
    display(head);

    printf("\n--- find(20) ---\n");
    struct node* n = find(head, 20);
    if (n != NULL)
        printf("found: data=%d\n", n->data);
    else
        printf("found: NULL\n");

    printf("\n--- find(99) (missing) ---\n");
    n = find(head, 99);
    printf("found: %s\n", n == NULL ? "NULL" : "unexpected");

    printf("\n--- delnode middle (20) ---\n");
    n = find(head, 20);
    head = delnode(head, n);
    printf("display: ");
    display(head);

    printf("\n--- delnode head (10) ---\n");
    n = find(head, 10);
    head = delnode(head, n);
    printf("display: ");
    display(head);

    printf("\n--- addback after deletes ---\n");
    head = addback(head, 40);
    printf("display: ");
    display(head);

    printf("\n--- freelist ---\n");
    freelist(head);
    head = NULL;
    printf("done (no use-after-free)\n");

    return 0;
}
