#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main()
{
    int n, i;
    char lhs, rhs1, rhs2;
    char buffer[100];

    printf("Enter number of productions: ");
    scanf("%d", &n);
    getchar(); // Consume newline after reading n

    printf("\nEnter productions (Example: S a A or S a):\n");
    printf("\nDFA Transitions:\n");
    printf("-----------------\n");

    for (i = 0; i < n; i++)
    {
        fgets(buffer, sizeof(buffer), stdin);
        sscanf(buffer, "%c %c %c", &lhs, &rhs1, &rhs2);

        // Check if production has non-terminal on RHS
        if (buffer[5] != '\0' && rhs2 >= 'A' && rhs2 <= 'Z')
        {
            // A → aB
            printf("δ(%c, %c) = %c\n", lhs, rhs1, rhs2);
        }
        else
        {
            // A → a
            printf("δ(%c, %c) = F\n", lhs, rhs1);
        }
    }

    printf("\nStart State: S");
    printf("\nFinal State: F\n");
    return 0;
}