/*
Prompt:
Write a program that prompts for user input on a full dollar amount.
The input must be a positive value
Based on the provided input, a minimum number of bills is outputed.
*/

#include <stdio.h>

int main() {
    printf("Enter a dollar value to get minimum change for: ");
    int input;
    scanf("%d", &input);

    int minNumBills, hundreds, fifties, twenties, tens, fives, ones;
    while(input > 0) {
        if(input / 100 != 0) {
            hundreds = input / 100;
            minNumBills += hundreds;
            printf("Hundreds: %d\n", hundreds);
            input = input % 100;
        }
        else if(input / 50 != 0) {
            fifties = input / 50;
            minNumBills += fifties;
            printf("Fifties: %d\n", fifties);
            input = input % 50;
        }
        else if(input / 20 != 0) {
            twenties = input / 20;
            minNumBills += twenties;
            printf("Twenties: %d\n", twenties);
            input = input % 20;
        }
        else if(input / 10 != 0) {
            tens = input / 10;
            minNumBills += tens;
            printf("Tens: %d\n", tens);
            input = input % 10;
        }
        else if(input / 5 != 0) {
            fives = input / 5;
            minNumBills += fives;
            printf("Fives: %d\n", fives);
            input = input % 5;
        }
        else {
            ones = input;
            minNumBills += ones;
            printf("Ones: %d\n", ones);
            input = 0;
            break;
        }
    }
    printf("The minimum number of bills is %d\n", minNumBills);

    return 0;
}