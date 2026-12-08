#include <stdio.h>
#include <stdlib.h>

int main() {
    char line[256];
    char memory[256];
    char opcode;
    int count;
    int address;
    int value;

    while(fgets(line, 256, stdin) != NULL) {
        printf("\nLine: %s\n", line);
        if (line[0] == '*') {
            printf("%s\n", line);
            continue;
        }
        switch(line[1]) {
            case '=':
                memory[line[0]] = atoc(line[2]);
                break;
            case '+':
                memory[line[0]] += line[2];
                break;
            case '-':
                memory[line[0]] -= line[2];
                break;
            case 'X':
                break;
        }
        count = sscanf(line, "%d %c %d", &address, &opcode, &value);
        if (count != 3) {
            continue;
        }

        printf("Memory:\n%s\n", memory);
    }
    printf("Memory:\n%s\n", memory);
}