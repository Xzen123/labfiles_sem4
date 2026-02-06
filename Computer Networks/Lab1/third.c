#include <stdio.h>

#define N 10

void initMatrix(int matrix[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = 0;
        }
    }
}

void addEdge(int matrix[N][N], char source, char dest) {
    int row = source - 'A';
    int col = dest - 'A';

    if (row >= 0 && row < N && col >= 0 && col < N) {
        matrix[row][col] = 1;
    }
}

void printMatrix(int matrix[N][N]) {
    printf("   A B C D E F G H I J\n"); 
    
    for (int i = 0; i < N; i++) {
        printf("%c ", 'A' + i);
        for (int j = 0; j < N; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int networkMatrix[N][N];

    initMatrix(networkMatrix);

    addEdge(networkMatrix, 'A', 'J');
    addEdge(networkMatrix, 'B', 'J');

    addEdge(networkMatrix, 'J', 'I');
    addEdge(networkMatrix, 'J', 'D');
    addEdge(networkMatrix, 'J', 'F');

    addEdge(networkMatrix, 'D', 'C');
    addEdge(networkMatrix, 'D', 'E');

    addEdge(networkMatrix, 'I', 'H');
    addEdge(networkMatrix, 'I', 'G');
    addEdge(networkMatrix, 'I', 'F');

    addEdge(networkMatrix, 'G', 'F');

    addEdge(networkMatrix, 'H', 'A');

    printf("Adjacency Matrix for the Network Diagram:\n\n");
    printMatrix(networkMatrix);

    return 0;
}