#include <stdio.h>
int main() {
    int n, m, i, j;
    int start;
    int dfa[20][20];
    int final[20];
    char symbols[20];
    printf("Enter number of states: ");
    scanf("%d", &n);
    printf("Enter number of input symbols: ");
    scanf("%d", &m);
    printf("Enter input symbols (e.g., a b): ");
    for (i = 0; i < m; i++) {
        scanf(" %c", &symbols[i]);
    }
    printf("\n-- Enter DFA transition table (Use State Numbers 0 to %d) \n", n-1);
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            printf("State q%d on input %c goes to: ", i, symbols[j]);
            scanf("%d", &dfa[i][j]);
        }
    }
    printf("\nEnter start state (0 to %d): ", n-1);
    scanf("%d", &start);

    printf("\nEnter final states (1 if final, 0 otherwise):\n");
    for (i = 0; i < n; i++) {
        printf("Is q%d final? ", i);
        scanf("%d", &final[i]);
    }
    printf("Regular Grammar Productions:\n");

    // 1. Handle transitions
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            int target = dfa[i][j];
            
            // Basic Production: A -> aB
            printf("Q%d -> %cQ%d", i, symbols[j], target);

            // Optimization: If target is final, add A -> a
            if (final[target] == 1) {
                printf(" | %c", symbols[j]);
            }
            printf("\n");
        }
    }
    if (final[start] == 1) {
        printf("Q%d -> epsilon\n", start);
    }
    printf("\nStart Symbol: Q%d\n", start);

    return 0;
}