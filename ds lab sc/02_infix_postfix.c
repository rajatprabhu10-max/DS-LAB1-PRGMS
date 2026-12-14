/* Program 2: Convert a parenthesised infix expression to postfix and evaluate a postfix expression */
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#define N 100

static char opstack[N];
static int otop = -1;

static int rank(char op) {
    switch (op) {
        case '^': return 3;
        case '*': case '/': case '%': return 2;
        case '+': case '-': return 1;
        default: return 0;
    }
}

static void to_postfix(const char *in, char *out) {
    int k = 0;
    otop = -1;
    for (int i = 0; in[i]; i++) {
        char c = in[i];
        if (isspace((unsigned char)c)) continue;
        if (isalnum((unsigned char)c)) {
            out[k++] = c;
        } else if (c == '(') {
            opstack[++otop] = c;
        } else if (c == ')') {
            while (otop >= 0 && opstack[otop] != '(') out[k++] = opstack[otop--];
            if (otop >= 0) otop--;               /* discard '(' */
        } else {
            /* '^' is right-associative, everything else is left-associative */
            while (otop >= 0 && opstack[otop] != '(' &&
                   (rank(opstack[otop]) > rank(c) ||
                    (rank(opstack[otop]) == rank(c) && c != '^')))
                out[k++] = opstack[otop--];
            opstack[++otop] = c;
        }
    }
    while (otop >= 0) out[k++] = opstack[otop--];
    out[k] = '\0';
}

static int power(int b, int e) { int r = 1; while (e-- > 0) r *= b; return r; }

static int eval_postfix(const char *p, int *ok) {
    int st[N], t = -1;
    *ok = 1;
    for (int i = 0; p[i]; i++) {
        char c = p[i];
        if (isspace((unsigned char)c)) continue;
        if (isdigit((unsigned char)c)) { st[++t] = c - '0'; continue; }
        if (t < 1) { *ok = 0; return 0; }
        int b = st[t--], a = st[t--], r;
        switch (c) {
            case '+': r = a + b; break;
            case '-': r = a - b; break;
            case '*': r = a * b; break;
            case '/': if (b == 0) { *ok = 0; return 0; } r = a / b; break;
            case '%': if (b == 0) { *ok = 0; return 0; } r = a % b; break;
            case '^': r = power(a, b); break;
            default: *ok = 0; return 0;
        }
        st[++t] = r;
    }
    if (t != 0) *ok = 0;
    return *ok ? st[0] : 0;
}

int main(void) {
    int choice;
    char line[N], result[N];
    for (;;) {
        printf("\n[Expressions] 1.Infix->Postfix 2.Evaluate postfix 3.Exit : ");
        if (scanf("%d", &choice) != 1) return 0;
        if (choice == 3) return 0;
        printf("Expression: ");
        scanf(" %99[^\n]", line);
        if (choice == 1) {
            to_postfix(line, result);
            printf("Postfix: %s\n", result);
        } else if (choice == 2) {
            int ok, v = eval_postfix(line, &ok);
            if (ok) printf("Value = %d\n", v); else printf("Malformed postfix expression.\n");
        } else printf("Invalid option.\n");
    }
}
