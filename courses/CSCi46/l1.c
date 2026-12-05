/*
Joe Lee
CSCI46-Brown
Assignment-Warm-Up 1.0: Area
08/23/2024

Prompt1:
Write a simple C program that prompts for user input for 2 integer values that will be stored as height and width, in that order.
Find the area of the rectangle and return the output.

Prompt2:
Design a program that takes user input for the width and height of a grill, in that order
The width must be at least 2 and no more than 30
The height must be at least 2 and no more than 12
If given invalid values, then notify the user and exit
Else, print out a grill with the width and height given

Prompt3:
Prompts a user for input that will be used for the height of a sign
Only accept whole integer values between 3 and 12, inclusive.
Draws the sign attached to a pole that uses the input value as it's height
The sign will display a name inputted by the user.
The sign will always be 3 rows in height
The width of the sign should cover the length of the full name
If the user enters a value outside the valid range, the program should simply display an appropriate error message and exit.

Prompt4:
Write a program that prompts a user for 2 fractions in the form of n/d where n is the numerator and d is the denominator separated by a forward slash (/)
If the numerator is larger than the denominator, then also displays the mixed number.
The program does not have to reduce the fraction.

Put each prompt into its own function
*/

#include <stdio.h>
#include <stdlib.h>

int prompt1_area() {
    printf("Enter a height for a rectangle: ");
    int height = 0;
    scanf("%d", &height);
    printf("Enter a width for a rectangle: ");
    int width = 0;
    scanf("%d", &width);
    return height * width;
}

void prompt2_grill_area() {
    printf("Enter the width of a grill between 2 and 30 exclusively: ");
    int width = 0;
    scanf("%d", &width);
    if (width < 2 || width > 30) {
        printf("You have entered an invalid value for the width.");
        return;
    }

    printf("Enter the height of a grill between 2 and 30 exclusively: ");
    int height = 0;
    scanf("%d", &height);
    if (height < 2 || height > 30) {
        printf("You have entered an invalid value for the height.");
        return;
    }

    int area = width * height;
    printf("The area of the grill you have entered is: %d\n", area);
}

void prompt3_sign() {
    printf("Enter a value for a sign height between the values of 3 and 12 inclusively: ");
    int height = 0;
    scanf("%d", &height);
    if (height < 3 || height > 12) {
        printf("You have entered an invalid value for the height.");
        return;
    }

    int min = 3;
    int display_height = height + min;
    if (height % 10 == height) {
        // pole will be centered
        printf("-----\n| %d |\n-----", height);
        for (int i = 0; i < display_height; i++) {
            printf("\n  |  ");
        }
    }
    else {
        // pole will favor left side
        printf("------\n- %d -\n------", height);
        for (int i = 0; i < display_height; i++) {
            printf("\n  |  ");
        }
    }
    printf("\n");
}

int main() {
    int result = prompt1_area(2, 7);
    printf("The area of the rectangle is: %d\n", result);
    prompt2_grill_area();
    prompt3_sign();
}
