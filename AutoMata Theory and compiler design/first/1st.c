#include <stdio.h>

int main() {
    FILE *fptr;
    char ch;
    int char_count = 0;
    int lines = 0;
    int words = 0;
    fptr = fopen("input.txt", "r");

    if (fptr == NULL) {
        printf("input.txt file failed to open.\n");
        return 1;
    } 
    while ((ch = fgetc(fptr)) != EOF) {
        
        char_count++;
        if (ch == '\n') {
            lines++;
        }
        if (ch == ' ' || ch == '\n') {
            words++;
        }
    }
    if (char_count > 0) {
        words++; 
        lines++; 
    }
    fclose(fptr);
    printf("Total Char %d\n", char_count);
    printf("Total Lines:%d\n", lines);
    printf("Total Words:%d\n", words);
    return 0;
}