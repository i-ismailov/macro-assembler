#include "common.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

char* skipWhitespace(char* str);
void printBinary(unsigned int num);

/* Skiping spaces and tabs from the beginning and from the end */
char* skipWhitespace(char* str)
{
    char *end;
    while (isspace((unsigned char)*str))
        str++;

    if (!*str)
        return str;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end))
        end--;

    *(end + 1) = '\0';
    return str;
}

/* Print a 15 digit binary representation of a number */
void printBinary(unsigned int num)
{
    int i;
    for (i = 14; i >= 0; i--)
        printf("%d", (num >> i) & 1);

    printf("\n");
}

