/*
Purpose:
    Prompt a user for an input that will be saved as a string variable
    The program displays the string as it is entered and also in its reversed state
    The program only ends if the user inputs a dot (.) as the first character
    set a max size of 100
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STR_MAX 100

char *getInput() {
    char *buf = malloc((STR_MAX + 1) * sizeof(char));
    fgets(buf, STR_MAX, stdin);
    return buf;
}

char *trimString(char *arr) {
    arr[strcspn(arr, "\n")] = '\0';
    char *newArr = malloc((strlen(arr) + 1) * sizeof(char));
    strcpy(newArr, arr);
    return newArr;
}

void reverseString(char *arr) {
    int i = strlen(arr);
    while (i >= 0) {
        printf("%c", arr[i]);
        i--;
    }
    printf("\n");
}

int main() {
    printf("Strings\n---\n");
    char *buf = getInput();
    char *userInput = trimString(buf);
    free(buf);
    printf("%s\n", userInput);
    reverseString(userInput);
    free(userInput);
    return 0;
}