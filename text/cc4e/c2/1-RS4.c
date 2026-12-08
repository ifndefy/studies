#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("Enter line\n");
    char line[100];
    scanf("%99[^\n]", line);
    printf("Line: %s\n", line);

    return 0;
}