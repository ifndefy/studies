#include <stdio.h>

int main() {
    char line[256];
    char opcode;
    float value;
    float display = 0.0;

    while(fgets(line, 256, stdin) != NULL) {
        sscanf(line, "%c %f", &opcode, &value);
        switch(opcode) {
            case '=':
                display = value;
                break;
            case '+':
                display += value;
                break;
            case '/':
                display /= value;
                break;
            case '*':
                display *= value;
                break;
            case '-':
                display -= value;
                break;
            case 'S':
                break;
        }

        printf("Display: %.2f\n", display);
    }

    return 0;
}