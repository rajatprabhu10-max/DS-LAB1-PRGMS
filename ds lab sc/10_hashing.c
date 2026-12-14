/* Program 10: Hash table with H(K) = K mod m and linear probing; keys are 4-digit employee IDs */
#include <stdio.h>
#define MAXM 100
#define VACANT -1

int main(void) {
    int table[MAXM], m, n, key;

    printf("Table size m: ");
    scanf("%d", &m);
    for (int i = 0; i < m; i++) table[i] = VACANT;

    printf("Number of employee records: ");
    scanf("%d", &n);

    for (int r = 1; r <= n; r++) {
        printf("Key for record %d: ", r);
        scanf("%d", &key);
        int slot = key % m, tries = 0;
        while (table[slot] != VACANT && tries < m) {
            printf("  collision at %d, probing next slot\n", slot);
            slot = (slot + 1) % m;
            tries++;
        }
        if (tries == m) printf("  table full, %04d not stored\n", key);
        else { table[slot] = key; printf("  %04d stored at %d\n", key, slot); }
    }

    printf("\nAddress  Key\n");
    for (int i = 0; i < m; i++) {
        if (table[i] == VACANT) printf("%5d    ----\n", i);
        else printf("%5d    %04d\n", i, table[i]);
    }
    return 0;
}
