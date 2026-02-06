#include <stdio.h>
#include <string.h>

#define MAX_STATES 10
#define MAX_SYMBOLS 5

int nfa[MAX_STATES][MAX_SYMBOLS][MAX_STATES];
int nfa_states, symbols;

// This array stores the Sets (definitions of DFA states)
// dfa_states_list[i] is the bitmask for DFA state 'i'
int dfa_states_list[MAX_STATES][MAX_STATES];
int dfa_state_count = 0;

// This array stores the actual transitions: 
// final_dfa[from_state][symbol] = to_state_index
int final_dfa[MAX_STATES][MAX_SYMBOLS];

/* Check if a DFA state already exists. Returns index if found, -1 otherwise */
int isPresent(int state_set[MAX_STATES]) {
    for (int i = 0; i < dfa_state_count; i++) {
        // Compare the memory of the sets
        if (memcmp(dfa_states_list[i], state_set, sizeof(int) * MAX_STATES) == 0)
            return i;
    }
    return -1;
}

int main() {
    int i, j, k;

    // --- INPUT ---
    printf("Enter number of NFA states: ");
    scanf("%d", &nfa_states);

    printf("Enter number of input symbols: ");
    scanf("%d", &symbols);

    printf("Enter NFA transition table:\n");
    printf("(Enter 1 if transition exists, else 0)\n");

    for (i = 0; i < nfa_states; i++) {
        for (j = 0; j < symbols; j++) {
            printf("From state %d on symbol %d:\n", i, j);
            for (k = 0; k < nfa_states; k++) {
                scanf("%d", &nfa[i][j][k]);
            }
        }
    }

    // --- INITIALIZATION ---
    int queue[MAX_STATES][MAX_STATES];
    int front = 0, rear = 0;

    /* Start DFA state = {0} (assuming 0 is start state) */
    int start_node[MAX_STATES] = {0};
    start_node[0] = 1;

    // Add start node to queue and DFA list
    memcpy(queue[rear], start_node, sizeof(start_node));
    memcpy(dfa_states_list[dfa_state_count], start_node, sizeof(start_node));
    rear++;
    dfa_state_count++;

    // --- SUBSET CONSTRUCTION ---
    while (front < rear) {
        int current[MAX_STATES];
        memcpy(current, queue[front++], sizeof(current));

        // Find the index of the 'current' state in our DFA list
        // We need this index to fill the transition table
        int current_dfa_idx = isPresent(current);

        for (j = 0; j < symbols; j++) {
            int new_state[MAX_STATES] = {0};
            
            // Calculate Union of Reachable NFA States
            for (i = 0; i < nfa_states; i++) {
                if (current[i] == 1) { // If NFA state 'i' is in current set
                    for (k = 0; k < nfa_states; k++) {
                        if (nfa[i][j][k] == 1) // If transition exists
                            new_state[k] = 1;
                    }
                }
            }

            // Check if this new subset already exists as a DFA state
            int found_index = isPresent(new_state);

            if (found_index == -1) {
                // It's a new state! Add to queue and list
                memcpy(queue[rear], new_state, sizeof(new_state));
                memcpy(dfa_states_list[dfa_state_count], new_state, sizeof(new_state));
                
                found_index = dfa_state_count; // The index of the new state
                rear++;
                dfa_state_count++;
            }
            
            // **CRITICAL FIX**: Save the transition
            final_dfa[current_dfa_idx][j] = found_index;
        }
    }

    // --- OUTPUT ---
    printf("\nEquivalent DFA:\n");
    printf("------------------------------------------------------\n");
    printf("%-10s | ", "DFA State");
    for(j=0; j<symbols; j++) printf("Sym %d | ", j);
    printf("Contains NFA States\n");
    printf("------------------------------------------------------\n");

    for (i = 0; i < dfa_state_count; i++) {
        printf("State %-4d | ", i);
        
        // Print Transitions
        for (j = 0; j < symbols; j++) {
            printf("  %d   | ", final_dfa[i][j]);
        }
        
        // Print the Set contents
        printf("{ ");
        for (k = 0; k < nfa_states; k++) {
            if (dfa_states_list[i][k])
                printf("%d ", k);
        }
        printf("}\n");
    }

    return 0;
}