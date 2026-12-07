/*
Purpose:
    Calculate the shipping fees based on the items that go into one of two compartments

    Take a user input as a char array with a limit of 100
    Each input is a container
    Each half of the container is a compartment
    first half = compartment1, etc
    The heavier half is the full charge of the container
    User input of a dot (.) will end the program
    The total shipping fee will be displayed at the end
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STR_MAX 100

char *getContainer() {
    char *buf = malloc(STR_MAX * sizeof(char));
    printf("Enter a container: ");
    fgets(buf, STR_MAX, stdin);
    return buf;
}

void splitContainer(char *container, char **comp1, char **comp2) {
    int length = strlen(container);
    int halfLength = length / 2;

    *comp1 = malloc((halfLength + 1) * sizeof(char));
    strncpy(*comp1, container, halfLength);
    (*comp1)[halfLength] = '\0';

    *comp2 = malloc((length - halfLength + 1) * sizeof(char));
    strcpy(*comp2, container + halfLength);
}

char *trimContainer(char *arr) {
    arr[strcspn(arr, "\n")] = '\0';
    char *newArr = malloc((strlen(arr) + 1) * sizeof(char));
    if (newArr == NULL) {
        return NULL;
    }
    strcpy(newArr, arr);
    return newArr;
}

float getIndividualWeight(char c) {
    if (c >= 'a' && c <= 'z') {
        return (c - 'a' + 1) / 10.0f;
    }
    if (c >= 'A' && c <= 'Z') {
        return (c - 'A' + 27) / 10.0f;
    }
    return 0;
}

float getContainerWeight(char *c) {
    int i = 0;
    float total = 0;
    while(c[i] != '\0') {
        total += getIndividualWeight(c[i]);
        i++;
    }
    return total;
}

void calculateFee(char *comp1, char *comp2) {
    float weight_compartment1 = getContainerWeight(comp1);
    float weight_compartment2 = getContainerWeight(comp2);
    printf("Compartment1: %s\n", comp1);
    printf("Compartment1 Weight: %.2f\n", weight_compartment1);
    printf("Compartment2: %s\n", comp2);
    printf("Compartment2 Weight: %.2f\n", weight_compartment2);
    printf("---\n");
    float chargeWeight = 0;
    if (weight_compartment1 > weight_compartment2) {
        printf("You will be charged for compartment1\n");
        chargeWeight = weight_compartment1;
    }
    else {
        printf("You will be charged for compartment2\n");
        chargeWeight = weight_compartment2;
    }
    
    float fee = 2.75 * chargeWeight;
    printf("You owe: %.2f\n", fee);
}

int main() {
    printf("Shipping Calculator\n---\n");
    char* init_input = getContainer();
    char* shippingContainer = trimContainer(init_input);
    free(init_input);

    char *compartment1, *compartment2;
    splitContainer(shippingContainer, &compartment1, &compartment2);
 
    float weight_shippingContainer = getContainerWeight(shippingContainer);

    printf("Container: %s\n", shippingContainer);
    printf("Container Weight: %.2f\n", weight_shippingContainer);
    free(shippingContainer);
    calculateFee(compartment1, compartment2);
    free(compartment1);
    free(compartment2);
    return 0;
}