#include <iostream>
#include <iomanip> // Required for std::setw (to format spacing)

using namespace std;

const int N = 8;

void addEdge(int matrix[N][N], int src, int dest, int weight) {
    // Subtract 1 because arrays are 0-indexed, but inputs are 1-indexed
    matrix[src - 1][dest - 1] = weight;
}

void printMatrix(int matrix[N][N]) {
    cout << "Network Adjacency Matrix:\n\n";

    // Print Column Headers
    cout << "     ";
    for (int i = 1; i <= N; i++) {
        // setw(4) ensures the number takes up 4 spaces, similar to %4d
        cout << setw(4) << i << " ";
    }
    cout << "\n\n";

    // Print Rows
    for (int i = 0; i < N; i++) {
        // Print Row Header
        cout << setw(2) << i + 1 << "  ";
        
        // Print Matrix Values
        for (int j = 0; j < N; j++) {
            cout << setw(4) << matrix[i][j] << " ";
        }
        cout << "\n";
    }
}

int main() {
    // Initialize matrix with 0s
    int adjMatrix[N][N] = {0};

    addEdge(adjMatrix, 1, 2, 9);
    addEdge(adjMatrix, 1, 3, 5);

    addEdge(adjMatrix, 2, 1, 3);
    addEdge(adjMatrix, 2, 4, 18);

    addEdge(adjMatrix, 3, 4, 12);

    addEdge(adjMatrix, 4, 2, 2);
    addEdge(adjMatrix, 4, 8, 8);

    addEdge(adjMatrix, 5, 4, 9);
    addEdge(adjMatrix, 5, 8, 3);
    addEdge(adjMatrix, 5, 7, 5);
    addEdge(adjMatrix, 5, 6, 2);

    addEdge(adjMatrix, 6, 7, 1);

    addEdge(adjMatrix, 7, 5, 4);

    addEdge(adjMatrix, 8, 5, 3);
    addEdge(adjMatrix, 8, 7, 6);

    printMatrix(adjMatrix);

    return 0;
}