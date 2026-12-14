/* Program 6b: Stack and queue simulated with singly linked lists */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int val; struct Node *next; } Node;

static Node *stack_top = NULL;                   /* stack: insert and delete at the head */
static Node *q_front = NULL, *q_rear = NULL;     /* queue: insert at rear, delete at front */

static void push(int v) {
    Node *n = malloc(sizeof *n);
    n->val = v; n->next = stack_top;
    stack_top = n;
}

static void pop(void) {
    if (!stack_top) { printf("Stack underflow.\n"); return; }
    Node *dead = stack_top;
    printf("Popped %d.\n", dead->val);
    stack_top = dead->next;
    free(dead);
}

static void enqueue(int v) {
    Node *n = malloc(sizeof *n);
    n->val = v; n->next = NULL;
    if (q_rear) q_rear->next = n; else q_front = n;
    q_rear = n;
}

static void dequeue(void) {
    if (!q_front) { printf("Queue empty.\n"); return; }
    Node *dead = q_front;
    printf("Dequeued %d.\n", dead->val);
    q_front = dead->next;
    if (!q_front) q_rear = NULL;
    free(dead);
}

static void show(const char *label, Node *h) {
    if (!h) { printf("%s is empty.\n", label); return; }
    printf("%s: ", label);
    for (; h; h = h->next) printf("%d ", h->val);
    printf("\n");
}

int main(void) {
    int c, v;
    for (;;) {
        printf("\n[Stack/Queue via SLL] 1.Push 2.Pop 3.Show stack 4.Enqueue 5.Dequeue 6.Show queue 7.Exit : ");
        if (scanf("%d", &c) != 1) return 0;
        switch (c) {
            case 1: printf("Value: "); scanf("%d", &v); push(v); break;
            case 2: pop(); break;
            case 3: show("Stack (top first)", stack_top); break;
            case 4: printf("Value: "); scanf("%d", &v); enqueue(v); break;
            case 5: dequeue(); break;
            case 6: show("Queue (front first)", q_front); break;
            case 7: return 0;
            default: printf("Invalid option.\n");
        }
    }
}
