/* Program 5: Singly linked list - create, delete (first / specified value / last), display */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int val; struct Node *next; } Node;

static void append(Node **head, int v) {
    Node *n = malloc(sizeof *n);
    n->val = v; n->next = NULL;
    Node **pp = head;
    while (*pp) pp = &(*pp)->next;
    *pp = n;
}

static void delete_first(Node **head) {
    if (!*head) { printf("List is empty.\n"); return; }
    Node *dead = *head;
    printf("Deleted %d.\n", dead->val);
    *head = dead->next;
    free(dead);
}

static void delete_last(Node **head) {
    if (!*head) { printf("List is empty.\n"); return; }
    Node **pp = head;
    while ((*pp)->next) pp = &(*pp)->next;
    printf("Deleted %d.\n", (*pp)->val);
    free(*pp);
    *pp = NULL;
}

static void delete_value(Node **head, int key) {
    for (Node **pp = head; *pp; pp = &(*pp)->next) {
        if ((*pp)->val == key) {
            Node *dead = *pp;
            *pp = dead->next;
            free(dead);
            printf("Deleted %d.\n", key);
            return;
        }
    }
    printf("%d not found.\n", key);
}

static void show(Node *h) {
    if (!h) { printf("List is empty.\n"); return; }
    for (; h; h = h->next) printf("%d -> ", h->val);
    printf("NULL\n");
}

int main(void) {
    Node *head = NULL;
    int c, v, n;
    for (;;) {
        printf("\n[SLL Delete] 1.Create 2.Delete first 3.Delete value 4.Delete last 5.Display 6.Exit : ");
        if (scanf("%d", &c) != 1) return 0;
        switch (c) {
            case 1:
                printf("How many nodes? "); scanf("%d", &n);
                for (int i = 0; i < n; i++) { printf("Value %d: ", i + 1); scanf("%d", &v); append(&head, v); }
                break;
            case 2: delete_first(&head); break;
            case 3: printf("Value to delete: "); scanf("%d", &v); delete_value(&head, v); break;
            case 4: delete_last(&head); break;
            case 5: show(head); break;
            case 6: return 0;
            default: printf("Invalid option.\n");
        }
    }
}
