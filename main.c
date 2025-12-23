#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *head = NULL;

void display() {
    if (head == NULL) return;

    struct node *p = head;
    do {
        printf("%d ", p->data);
        p = p->next;
    } while (p != head);
    printf("\n");
}

void insertEnd(int x) {
    struct node *t = (struct node *)malloc(sizeof(struct node));
    t->data = x;
    if (head == NULL) {
        head = t;
        t->next = head;
        return;
    }

    struct node *p = head;
    while (p->next != head)
        p = p->next;

    p->next = t;
    t->next = head;
}

void insertAfter(int key, int x) {
    if (head == NULL) return;

    struct node *p = head;
    do {
        if (p->data == key) {
            struct node *t = (struct node *)malloc(sizeof(struct node));
            t->data = x;
            t->next = p->next;
            p->next = t;
            return;
        }
        p = p->next;
    } while (p != head);

    printf("Key %d not found\n", key);
}

void deleteNode(int key) {
    if (head == NULL) return;

    struct node *p = head;
    struct node *prev = NULL;

    do {
        if (p->data == key) {
            if (prev != NULL) {
                prev->next = p->next;
                if (p == head) head = p->next;
            } else {
                struct node *last = head;
                while (last->next != head)
                    last = last->next;
                if (head->next == head) {
                    free(head);
                    head = NULL;
                    return;
                }
                last->next = head->next;
                head = head->next;
            }
            free(p);
            return;
        }
        prev = p;
        p = p->next;
    } while (p != head);

    printf("Key %d not found\n", key);
}

int main() {
    insertEnd(10);
    insertEnd(20);
    insertEnd(30);

    display();

    insertAfter(20, 25);
    display();

    deleteNode(10);
    display();

    deleteNode(50);

    return 0;
}
