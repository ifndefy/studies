#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void e1_hello_world() {
    printf("Exercise 1: Print Hello World\n");
    printf("\tHello World\n");
}

float calc_f_to_c(float f) {
    return 5 * (f-32) / 9;
}

void e2_f_to_c() {
    printf("Exercise 2: Convert F to C\n");
    srand(time(NULL));
    float f = rand() % 100;
    float c = calc_f_to_c(f);
    printf("\tF: %.2f -- C: %.2f\n", f, c);

    for(float i = 0; i < 300; i+=20) {
        float show = calc_f_to_c(i);
        printf("\tF: %.2f -- C: %.2f\n", i, show);
    }
}

void e3_getchar() {
    printf("Exercise 3: getChar()\n");
    ungetc('x', stdin);
    char c = getchar();
    putchar(c);
    printf("\n");
}

void e6_getchar_EOF() {
    printf("Exercise 6: proof\n");
    ungetc('x', stdin);
    if ((getchar() != EOF) == 1) {
        printf("1\n");
    }
    else {
        printf("0\n");
    }
}

void e7_print_EOF() {
    printf("Exercise 7: Print EOF\n");
    ungetc('x', stdin);
    printf("%d\n", EOF);
}

int main() {
    e1_hello_world();
    e2_f_to_c();
    e3_getchar();
    e6_getchar_EOF();
    e7_print_EOF();
    return 0;
}