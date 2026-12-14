/* Program 7: Doubly linked list - create, insert to the left of a value, delete a value, display */
#include <stdio.h>
#include <stdlib.h>

typedef struct DNode { int val; struct DNode *prev, *next; } DNode;

static DNode *head = NULL;

static DNode *make(int v) {
    DNode *n = malloc(sizeof *n);
    n->val = v; n->prev = n->next = NULL;
    return n;
}

static void append(int v) {
    DNode *n = make(v);
    if (!head) { head = n; return; }
    DNode *p = head;
    while (p->next) p = p->next;
    p->next = n;
    n->prev = p;
}

static DNode *find(int key) {
    for (DNode *p = head; p; p = p->next) if (p->val == key) return p;
    return NULL;
}

static void insert_left(int key, int v) {
    DNode *target = find(key);
    if (!target) { printf("%d not found.\n", key); return; }
    DNode *n = make(v);
    n->next = target;
    n->prev = target->prev;
    if (target->prev) target->prev->next = n; else head = n;
    target->prev = n;
    printf("Inserted %d to the left of %d.\n", v, key);
}

static void delete_value(int key) {
    DNode *t = find(key);
    if (!t) { printf("%d not found.\n", key); return; }
    if (t->prev) t->prev->next = t->next; else head = t->next;
    if (t->next) t->next->prev = t->prev;
    free(t);
    printf("Deleted %d.\n", key);
}

static void show(void) {
    if (!head) { printf("List is empty.\n"); return; }
    printf("NULL <-> ");
    for (DNode *p = head; p; p = p->next) printf("%d <-> ", p->val);
    printf("NULL\n");
}

int main(void) {
    int c, v, key, n;
    for (;;) {
        printf("\n[DLL] 1.Create 2.Insert left of a value 3.Delete a value 4.Display 5.Exit : ");
        if (scanf("%d", &c) != 1) return 0;
        switch (c) {
            case 1:
                printf("How many nodes? "); scanf("%d", &n);
                for (int i = 0; i < n; i++) { printf("Value %d: ", i + 1); scanf("%d", &v); append(v); }
                break;
            case 2: printf("New value and the value it goes before: "); scanf("%d %d", &v, &key); insert_left(key, v); break;
            case 3: printf("Value to delete: "); scanf("%d", &v); delete_value(v); break;
            case 4: show(); break;
            case 5: return 0;
            default: printf("Invalid option.\n");
        }
    }
}
