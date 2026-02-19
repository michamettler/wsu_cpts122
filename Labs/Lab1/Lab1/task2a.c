/*
#include <stdio.h>
#include <stdlib.h>

int getStringLength(const char* s) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

int main(void) {
    char src[] = "World";
    char dest[] = "Hello";

    int lenSrc = getStringLength(src);
    int lenDest = getStringLength(dest);

    int lenTotal = lenSrc + lenDest;

    char* result = malloc(lenTotal + 1);
    if (!result) return 1;

    int i = 0;
    for (; i < lenDest; i++) {
        result[i] = dest[i];
    }

    for (int j = 0; j < lenSrc; j++) {
        result[i++] = src[j];
    }

    result[i] = '\0';

    printf("%s\n", result);

    free(result);
    return 0;
}

*/
