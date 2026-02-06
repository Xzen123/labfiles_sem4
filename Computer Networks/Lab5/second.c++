#include <stdio.h>
#include <string.h>
int main()
{char data[100];
    printf("Enter the data: ");
    scanf("%s", data);
    printf("Data after bit stuffing: ");
    printf("DLE STX ");
    for (int i = 0; i < strlen(data); i++)
    {if (data[i] == 'D')
        {if (data[i + 1] == 'L' && data[i + 2] == 'E')
            {printf("DLE DLE ");
                i += 2;}
            else{printf("%c", data[i]);}}
        else{printf("%c", data[i]);}}
    printf(" DLE ETX\n");
    return 0;
}