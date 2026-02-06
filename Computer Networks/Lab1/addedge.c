#include<stdio.h>
int  matrix[10][10]={0};
int main(){
    void printmatrix(int matrix[10][10]);
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            printf("%d  ",matrix[i][j]);
        }
        printf("\n");
    }   

    int addedge(int matrix[10][10],char source,char dest){
            int row=source-'A';
            int col=dest-'A';
            matrix[row][col]=1;
        

        };
        addedge(matrix,'A','J');
        addedge(matrix,'B','J');
        addedge(matrix,'J','I');
        addedge(matrix,'J','D');
        addedge(matrix,'J','F');
        addedge(matrix,'D','C');  
        printmatirx(matrix);
        return 0;

    }


