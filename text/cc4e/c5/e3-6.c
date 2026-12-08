#include <stdio.h>
#include <string.h>

int main() {
    char line[1000];
    char keep[1000];

    while (gets(line) != NULL) {
        if (strstr(keep, line) != NULL) {
            continue;
        }
        strcpy(keep, line);
        printf("%s\n", keep);
    }

    return 0;
}