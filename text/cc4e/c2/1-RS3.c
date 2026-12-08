#include <stdio.h>

int main() {
    printf("Enter name\n");
    char name[50];
    scanf("%s", name);
    printf("Hello %s\n", name);

    return 0;
}