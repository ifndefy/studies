/*
Prompt:
Write a program that fills an array
Set 1: Elements 0-9 should hold the same respective value as the index
Set 2: Elements 10-19 should hold a value with increments of 10 starting at 100
Set 3: Elements 20-25 should hold 4, 8, 15, 16, 23, and 42 respectively
Set 4: Elements 26-39 should hold the first 14 values of a Collatz sequence starting with 7


Note: This is the same as the warm-up in 3.0, I just switched it to a pointer to the array
*/

#include <stdio.h>
#include <stdlib.h>

#define SIZE 40

int collatzSequence(float *arr, int input, int count) {
    count++;
    if (count >= 40) {
        return -1;
    }
    if (input == 1) {
        arr[count] = input;
        return input;
    }
    if (input > 0 && input % 2 == 0) {
        arr[count] = input;
        return collatzSequence(arr, input / 2, count);
    }
    else if (input > 0 && input % 2 != 0) {
        arr[count] = input;
        return collatzSequence(arr, input * 3 + 1, count);
    }
    else {
        printf("Invalid value entered: %d", input);
        return -1;
    }
}

int main() {
    float *arr = malloc((SIZE) * sizeof(int));

    // Set 1
    for(int i = 0; i < 10; i++) {
        arr[i] = i;
    }

    // Set 2
    for(int i = 10; i < 20; i++) {
        arr[i] = 10 * i;
    }

    // Set 3 has no pattern
    arr[20] = 4;
    arr[21] = 8;
    arr[22] = 15;
    arr[23] = 16;
    arr[24] = 23;
    arr[25] = 42;

    // Set 4
    collatzSequence(arr, 7, 25);
    for(int i = 0; i < SIZE; i++) {
        printf("arr[%d]: %.3f\n", i, arr[i]);
    }

    free(arr);
    return 0;
}