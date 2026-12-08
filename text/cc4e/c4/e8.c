#include <stdio.h>

int main() {
    float total = 0;
    float avg = 0;
    int i = 0;
    for(i = 0; i < 5; i++) {
        float f;
        scanf("%f", &f);
        total += f;
    }
    avg = total / 5.0;
    printf("The total is: %.1f\n", total);
    printf("The average is: %.1f\n", avg);
    return 0;
}