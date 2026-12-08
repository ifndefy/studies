#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int min = 0;
    int max = 0;
    char *line = malloc(100 * sizeof(char));
    while (gets(line) != NULL) {        
        if (strstr(line, "done")) {
            break;
        }
        int ival;
        ival = atoi(line);
        if (max == 0 || ival > max) {
            max = ival;
        }
        if (min == 0 || ival < min) {
            min = ival;
        }
    }
    printf("Maximum %d\n", max);
    printf("Minimum %d\n", min);
    return 0;
}