/* Program 3b: Circular queue using an array - insert, delete, display */
#include <stdio.h>
#define CAP 5

static int q[CAP];
static int head = 0, count = 0;

static void insert(int v) {
    if (count == CAP) { printf("Circular queue full.\n"); return; }
    q[(head + count) % CAP] = v;
    count++;
    printf("Inserted %d.\n", v);
}

static void delete_front(void) {
    if (count == 0) { printf("Circular queue empty.\n"); return; }
    printf("Deleted %d.\n", q[head]);
    head = (head + 1) % CAP;
    count--;
}

static void show(void) {
    if (count == 0) { printf("Circular queue empty.\n"); return; }
    printf("Front -> ");
    for (int i = 0; i < count; i++) printf("%d ", q[(head + i) % CAP]);
    printf("<- Rear\n");
}

int main(void) {
    int c, v;
    for (;;) {
        printf("\n[Circular Queue] 1.Insert 2.Delete 3.Display 4.Exit : ");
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
