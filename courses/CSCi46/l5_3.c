/*
Purpose:
Prompt users for input for prices of three items.
Then displays the input prices from lowest to highest
*/

#include <stdio.h>
#include <stdlib.h>

void sortedFloat(float *arr) {
    int size = sizeof(arr) / sizeof(float);
    for(int i = 0; i < size; i++) {
        for(int j = 0; j < size; j++) {
            if (arr[i] < arr[j]) {
                float tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
            }
        }
    }
}

void displayArr(float *arr, int size) {
    for(int i = 0; i < size; i++) {
        printf("%.3f\n", arr[i]);
    }
}

int main() {
    printf("Enter 3 sets of prices for any items\n---\n");
    float *arr = malloc(3 * sizeof(float));
    for(int i = 1; i <= 3; i++) {
        printf("Enter a price for item number %d: ", i);
        scanf("%f", &arr[i-1]);
    }
    sortedFloat(arr);
    displayArr(arr, 3);
    free(arr);
    return 0;
}