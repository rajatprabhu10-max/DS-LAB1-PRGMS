/* Program 6a: Singly linked list - sort, reverse and concatenate two lists */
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

/* Bubble sort by swapping the stored values */
static void sort_list(Node *head) {
    int swapped;
    do {
        swapped = 0;
        for (Node *p = head; p && p->next; p = p->next)
            if (p->val > p->next->val) {
                int t = p->val; p->val = p->next->val; p->next->val = t;
                swapped = 1;
            }
    } while (swapped);
}

static void reverse_list(Node **head) {
    Node *prev = NULL, *cur = *head;
    while (cur) { Node *nx = cur->next; cur->next = prev; prev = cur; cur = nx; }
    *head = prev;
}

static void concat(Node **a, Node *b) {
    Node **pp = a;
    while (*pp) pp = &(*pp)->next;
    *pp = b;
}

static void show(const char *name, Node *h) {
    printf("%s: ", name);
    if (!h) { printf("(empty)\n"); return; }
    for (; h; h = h->next) printf("%d -> ", h->val);
    printf("NULL\n");
}

static void fill(Node **head) {
    int n, v;
    *head = NULL;
    printf("How many nodes? "); scanf("%d", &n);
    for (int i = 0; i < n; i++) { printf("Value %d: ", i + 1); scanf("%d", &v); append(head, v); }
}

int main(void) {
    Node *l1 = NULL, *l2 = NULL;
    int c;
    for (;;) {
        printf("\n[SLL Ops] 1.Create L1 2.Create L2 3.Sort L1 4.Reverse L1 5.Concatenate L2 onto L1 6.Display 7.Exit : ");
        if (scanf("%d", &c) != 1) return 0;
        switch (c) {
            case 1: fill(&l1); break;
            case 2: fill(&l2); break;
            case 3: sort_list(l1); show("L1 sorted", l1); break;
            case 4: reverse_list(&l1); show("L1 reversed", l1); break;
            case 5: concat(&l1, l2); l2 = NULL; show("L1 after concatenation", l1); break;
            case 6: show("L1", l1); show("L2", l2); break;
            case 7: return 0;
            default: printf("Invalid option.\n");
        }
    }
}
