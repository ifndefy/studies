#include <stdio.h>

int main() {
    printf("0   32.0\n");
    int cel;
    for(cel = 20; cel <= 100; cel = cel + 20) {
        printf("%4d %6.1f\n", cel, ((9.0/5.0)*cel)+32.0);
    }

    return 0;
}