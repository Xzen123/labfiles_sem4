#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
long long normal_ops = 0;
long long strassen_ops = 0;
int** allocate(int n) {
    int** M = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
        M[i] = (int*)calloc(n, sizeof(int));
    return M;
}
void deallocate(int** M, int n) {
    for (int i = 0; i < n; i++)
        free(M[i]);
    free(M);
}
void print(int** M, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%4d ", M[i][j]);
        printf("\n");
    }
}
void add(int** A, int** B, int** C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}
void sub(int** A, int** B, int** C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
}
void normalMultiply(int** A, int** B, int** C, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i][j] = 0;
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
                normal_ops++;
            }
        }
    }
}
void strassen(int** A, int** B, int** C, int n) {
    // Base case
    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        strassen_ops++;
        return;
    }
    int k = n / 2;
    int **A11 = allocate(k), **A12 = allocate(k);
    int **A21 = allocate(k), **A22 = allocate(k);
    int **B11 = allocate(k), **B12 = allocate(k);
    int **B21 = allocate(k), **B22 = allocate(k);
    int **C11 = allocate(k), **C12 = allocate(k);
    int **C21 = allocate(k), **C22 = allocate(k);
    int **M1 = allocate(k), **M2 = allocate(k);
    int **M3 = allocate(k), **M4 = allocate(k);
    int **M5 = allocate(k), **M6 = allocate(k);
    int **M7 = allocate(k);
    int **T1 = allocate(k), **T2 = allocate(k);
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j+k];
            A21[i][j] = A[i+k][j];
            A22[i][j] = A[i+k][j+k];
            
            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j+k];
            B21[i][j] = B[i+k][j];
            B22[i][j] = B[i+k][j+k];
        }
    }
    add(A11, A22, T1, k);
    add(B11, B22, T2, k);
    strassen(T1, T2, M1, k);
    add(A21, A22, T1, k);
    strassen(T1, B11, M2, k);
    sub(B12, B22, T1, k);
    strassen(A11, T1, M3, k);
    sub(B21, B11, T1, k);
    strassen(A22, T1, M4, k);
    add(A11, A12, T1, k);
    strassen(T1, B22, M5, k);
    sub(A21, A11, T1, k);
    add(B11, B12, T2, k);
    strassen(T1, T2, M6, k);
    sub(A12, A22, T1, k);
    add(B21, B22, T2, k);
    strassen(T1, T2, M7, k);
    add(M1, M4, T1, k);
    sub(T1, M5, T2, k);
    add(T2, M7, C11, k);
    add(M3, M5, C12, k);
    add(M2, M4, C21, k);
    sub(M1, M2, T1, k);
    add(T1, M3, T2, k);
    add(T2, M6, C22, k);
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j] = C11[i][j];
            C[i][j+k] = C12[i][j];
            C[i+k][j] = C21[i][j];
            C[i+k][j+k] = C22[i][j];
        }
    }
    deallocate(A11,k); deallocate(A12,k); deallocate(A21,k); deallocate(A22,k);
    deallocate(B11,k); deallocate(B12,k); deallocate(B21,k); deallocate(B22,k);
    deallocate(C11,k); deallocate(C12,k); deallocate(C21,k); deallocate(C22,k);
    deallocate(M1,k); deallocate(M2,k); deallocate(M3,k); deallocate(M4,k);
    deallocate(M5,k); deallocate(M6,k); deallocate(M7,k);
    deallocate(T1,k); deallocate(T2,k);
}

int main() {

    srand(time(NULL));
    
    // Demo with 4×4 matrix
    int n = 4;
    int** A = allocate(n);
    int** B = allocate(n);
    int** C1 = allocate(n);
    int** C2 = allocate(n);
    
    // Initialize matrices
    printf("Matrix A:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            A[i][j] = rand() % 10;
    print(A, n);
    
    printf("\nMatrix B:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            B[i][j] = rand() % 10;
    print(B, n);
    
    // Normal multiplication
    normal_ops = 0;
    clock_t start = clock();
    normalMultiply(A, B, C1, n);
    double t1 = (double)(clock() - start) / CLOCKS_PER_SEC;
    
    printf("\nNormal Result (O(n³)):\n");
    print(C1, n);
    printf("Operations: %lld, Time: %.6f sec\n", normal_ops, t1);
    
    // Strassen multiplication
    strassen_ops = 0;
    start = clock();
    strassen(A, B, C2, n);
    double t2 = (double)(clock() - start) / CLOCKS_PER_SEC;
    
    printf("\nStrassen Result (O(n^2.807)):\n");
    print(C2, n);
    printf("Operations: %lld, Time: %.6f sec\n", strassen_ops, t2);
    
    
    // int sizes[] = {4, 8, 16, 32, 64};
    
    // for (int idx = 0; idx < 5; idx++) {
    //     n = sizes[idx];
        
    //     int** X = allocate(n);
    //     int** Y = allocate(n);
    //     int** Z1 = allocate(n);
    //     int** Z2 = allocate(n);
        
    //     for (int i = 0; i < n; i++)
    //         for (int j = 0; j < n; j++) {
    //             X[i][j] = rand() % 10;
    //             Y[i][j] = rand() % 10;
    //         }
        
    //     normal_ops = 0;
    //     start = clock();
    //     normalMultiply(X, Y, Z1, n);
    //     t1 = (double)(clock() - start) / CLOCKS_PER_SEC;
    //     long long n_ops = normal_ops;
        
    //     strassen_ops = 0;
    //     start = clock();
    //     strassen(X, Y, Z2, n);
    //     t2 = (double)(clock() - start) / CLOCKS_PER_SEC;
    //     long long s_ops = strassen_ops;
        
    //     printf("│ %3d×%-3d│ %10.6f │ %10.6f │ %10lld │ %10lld │\n",
    //            n, n, t1, t2, n_ops, s_ops);
        
    //     deallocate(X,n); deallocate(Y,n);
    //     deallocate(Z1,n); deallocate(Z2,n);
    // }
    // deallocate(A,4); deallocate(B,4);
    // deallocate(C1,4); deallocate(C2,4);
    
    return 0;
}