/* Program 1: Stack using an array - push, pop, display */
#include <stdio.h>
#define CAP 5

static int data[CAP];
static int top = -1;

static void push(int value) {
    if (top == CAP - 1) { printf("Stack overflow: %d not pushed.\n", value); return; }
    data[++top] = value;
    printf("Pushed %d.\n", value);
}

static void pop(void) {
    if (top < 0) { printf("Stack underflow: nothing to pop.\n"); return; }
    printf("Popped %d.\n", data[top--]);
}

static void show(void) {
    if (top < 0) { printf("Stack is empty.\n"); return; }
    printf("Stack (top first): ");
    for (int i = top; i >= 0; i--) printf("%d ", data[i]);
    printf("\n");
}

int main(void) {
    int choice, value;
    for (;;) {
        printf("\n[Stack] 1.Push 2.Pop 3.Display 4.Exit : ");
        if (scanf("%d", &choice) != 1) return 0;
        switch (choice) {
            case 1: printf("Value: "); scanf("%d", &value); push(value); break;
            case 2: pop(); break;
            case 3: show(); break;
            case 4: return 0;
            default: printf("Invalid option.\n");
        }
    }
}
