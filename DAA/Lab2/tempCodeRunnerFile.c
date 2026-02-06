int sizes[] = {4, 8, 16, 32, 64};
    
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
    