/* Program 4: Singly linked list - create, insert (first / any position / end), display */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int val; struct Node *next; } Node;

static Node *make(int v) {
    Node *n = malloc(sizeof *n);
    if (!n) { printf("Out of memory.\n"); exit(1); }
    n->val = v; n->next = NULL;
    return n;
}

static void insert_first(Node **head, int v) {
    Node *n = make(v);
    n->next = *head;
    *head = n;
}

static void insert_end(Node **head, int v) {
    Node *n = make(v), *p = *head;
    if (!p) { *head = n; return; }
    while (p->next) p = p->next;
    p->next = n;
}

static int length(Node *h) { int c = 0; for (; h; h = h->next) c++; return c; }

/* position is 1-based; 1 means before the current first node */
static void insert_at(Node **head, int v, int pos) {
    if (pos < 1 || pos > length(*head) + 1) { printf("Position out of range.\n"); return; }
    if (pos == 1) { insert_first(head, v); return; }
    Node *p = *head;
    for (int i = 1; i < pos - 1; i++) p = p->next;
    Node *n = make(v);
    n->next = p->next;
    p->next = n;
}

static void show(Node *h) {
    if (!h) { printf("List is empty.\n"); return; }
    for (; h; h = h->next) printf("%d -> ", h->val);
    printf("NULL\n");
}

int main(void) {
    Node *head = NULL;
    int c, v, pos, n;
    for (;;) {
        printf("\n[SLL Insert] 1.Create 2.Insert first 3.Insert at position 4.Insert end 5.Display 6.Exit : ");
        if (scanf("%d", &c) != 1) return 0;
        switch (c) {
            case 1:
                printf("How many nodes? "); scanf("%d", &n);
                for (int i = 0; i < n; i++) { printf("Value %d: ", i + 1); scanf("%d", &v); insert_end(&head, v); }
                break;
            case 2: printf("Value: "); scanf("%d", &v); insert_first(&head, v); break;
            case 3: printf("Value and position: "); scanf("%d %d", &v, &pos); insert_at(&head, v, pos); break;
            case 4: printf("Value: "); scanf("%d", &v); insert_end(&head, v); break;
            case 5: show(head); break;
            case 6: return 0;
            default: printf("Invalid option.\n");
        }
    }
}
