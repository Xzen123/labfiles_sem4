#include <stdio.h>
#include <string.h>

int main()
{
    int states, symbols, startState, acceptStates;

    // --- 1. DFA Configuration (Happens once) ---
    printf("Enter number of states: ");
    scanf("%d", &states);
    
    printf("Enter number of symbols: ");
    scanf("%d", &symbols);
    
    printf("Enter start state: ");
    scanf("%d", &startState);
    
    int transition[states][symbols];
    printf("Enter transition table (row by row):\n");
    for (int i = 0; i < states; i++) {
        for (int j = 0; j < symbols; j++) {
            scanf("%d", &transition[i][j]);
        }
    }
    
    printf("Enter number of accepting states: ");
    scanf("%d", &acceptStates);
    
    int accepting[acceptStates];
    printf("Enter accepting states:\n");
    for (int i = 0; i < acceptStates; i++) {
        scanf("%d", &accepting[i]);
    }

    // --- 2. String Processing Loop (Repeats) ---
    char input[100];
    while (1) {
        printf("\nEnter the input string (or type 'exit' to quit): ");
        scanf("%s", input);

        // Check if user wants to stop
        if (strcmp(input, "exit") == 0) {
            break;
        }

        int currentState = startState; // Always reset to start state for new string
        int invalid = 0;

        for (int i = 0; i < strlen(input); i++) {
            int symbol = input[i] - '0';
            
            // Validation
            if (symbol < 0 || symbol >= symbols) {
                printf("Invalid input: contains symbol %c. Try again.\n", input[i]);
                invalid = 1;
                break;
            }
            
            currentState = transition[currentState][symbol];
        }

        if (invalid) continue; // Skip to next iteration if input was bad

        // Check acceptance
        int accepted = 0;
        for (int i = 0; i < acceptStates; i++) {
            if (currentState == accepting[i]) {
                accepted = 1;
                break;
            }
        }
        
        printf("String is %s by the DFA\n", accepted ? "ACCEPTED" : "REJECTED");
    }

    return 0;
}