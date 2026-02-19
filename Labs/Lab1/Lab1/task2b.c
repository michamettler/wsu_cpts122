/*
Author: MM
    Descrption: blabla
*/

#include <stdio.h>

int getStringLength(const char* myString) {
    int cntr = 0;
    while (myString[cntr] != '\0') {
        cntr++;
    }

    return cntr;
}

void reverse(char* left, char* right) {
    if (left != right) {
        char copy = *left;

        *left = *right;
        *right = copy;

        reverse(left + 1, right - 1);
    }
}

void initialize(char* s) {
    reverse(s, s + getStringLength(s) - 1);
}

int main(int argc, char* argv[])
{
    char word[] = "Hello";
    initialize(word);

    printf("%s", word);
}

