/* Program 3a: Linear queue using an array - insert, delete, display */
#include <stdio.h>
#define CAP 5

static int q[CAP];
static int head = 0, tail = -1;

static void insert(int v) {
    if (tail == CAP - 1) { printf("Queue full (linear queue does not reuse freed slots).\n"); return; }
    q[++tail] = v;
    printf("Inserted %d.\n", v);
}

static void delete_front(void) {
    if (head > tail) { printf("Queue empty.\n"); return; }
    printf("Deleted %d.\n", q[head++]);
    if (head > tail) { head = 0; tail = -1; }   /* reset once drained */
}

static void show(void) {
    if (head > tail) { printf("Queue empty.\n"); return; }
    printf("Front -> ");
    for (int i = head; i <= tail; i++) printf("%d ", q[i]);
    printf("<- Rear\n");
}

int main(void) {
    int c, v;
    for (;;) {
        printf("\n[Linear Queue] 1.Insert 2.Delete 3.Display 4.Exit : ");
        if (scanf("%d", &c) != 1) return 0;
        switch (c) {
            case 1: printf("Value: "); scanf("%d", &v); insert(v); break;
            case 2: delete_front(); break;
            case 3: show(); break;
            case 4: return 0;
            default: printf("Invalid option.\n");
        }
    }
}
