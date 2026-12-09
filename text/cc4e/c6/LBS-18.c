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
        if (line[0] == '*') {
            printf("%s", line);
            continue;
        }
        if (line[0] == 'X') {
            break;
        }
        count = sscanf(line, "%d %c %d", &address, &opcode, &value);
        if (count != 3) {
            continue;
        }
        switch(opcode) {
            case '=':
                memory[address] = value;
                break;
            case '+':
                memory[address] += value;
                break;
            case '-':
                memory[address] -= value;
                break;
            case 'X':
                break;
        }
    }
    printf("Memory:\n%s\n", memory);
}