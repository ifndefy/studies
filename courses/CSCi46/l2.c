/*
Prompt:
Prompts for user input for a positive integer which will be used as the first iteration of a Collatz sequence.
The Collatz sequence works as such: if the input value is positive and even, then it is divided by 2 or if the input value is positive and odd then it is multiplied by 3 and 1 is added to its value.
The sequence repeats until the initial value is reduced to 1.

Output and Display:
The collatz sequence and the number of iterations in the sequence
*/

#include <stdio.h>
#include <stdlib.h>

int calculate(int input, int *count) {
    (*count)++;
    printf("Step: %d -- Value: %d\n", *count, input);
    if (input == 1) {
        return input;
    }
    if (input > 0 && input % 2 == 0) {
        return calculate(input / 2, count);
    }
    else if (input > 0 && input % 2 != 0) {
        return calculate(input * 3 + 1, count);
    }
    else {
        printf("Invalid value entered: %d", input);
        return -1;
    }
}

int main() {
    printf("Collatz Sequence\n");
    printf("Enter a number to use as the initial value: ");
    int init;
    scanf("%d", &init);
    int count = 0;
    int final = calculate(init, &count);
    printf("Initial Value: %d\n", init);
    printf("Final Value: %d\n", final);
    printf("Number of calls: %d\n", count);
    return 0;
}