#include "macro.h"
#include "common.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <ctype.h>

/* -----------------------------------Global variables------------------------------------------------------------------ */
/* Reserved words */
const char *reservedWords[] = {
    "mov", "cmp", "add", "sub", "lea", "clr", "not", "inc", "dec",
    "jmp", "bne", "red", "prn", "jsr", "rts", "stop", "macr", "endmacr"
};
int numReservedWords = (int)sizeof(reservedWords) / sizeof(reservedWords[0]);


/* -----------------------------------CharNode and MacroNode Management Functions------------------------------------------------------------------ */
/* Create a new CharNode */
CharNode* createCharNode(char data) 
{
    CharNode *newNode = (CharNode*)malloc(sizeof(CharNode));

    if (!newNode) 
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

/* Free macro memory */
void freeMacro(MacroNode* head) 
{
    MacroNode *temp;
    CharNode *content, *tempChar;

    while (head) 
    {
        temp = head;
        content = head->charList;

        while (content) 
        {
            tempChar = content;
            content = content->next;
            free(tempChar);
        }
        free(head->macroName);
        head = head->next;
        free(temp);
    }
}

/* Add a character to the macro list */
void addToCharList(CharNode **head, char data) 
{
    CharNode *newNode = createCharNode(data), *temp;

    if (!*head) 
        *head = newNode;

    else 
    {
        temp = *head;
        while (temp->next) 
            temp = temp->next;
        temp->next = newNode;
    }
}

/* Create a new MacroNode */
MacroNode* createMacroNode() 
{
    MacroNode *newNode = (MacroNode*)malloc(sizeof(MacroNode));

    if (!newNode) 
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    newNode->macroName = NULL;
    newNode->charList = NULL;
    newNode->next = NULL;
    return newNode;
}

/* Add a macro to the list */
MacroNode* addMacro(MacroNode **head)
{
    MacroNode *temp = *head, *newNode = createMacroNode();;

    if (!*head)
        *head = newNode;
    else
    {
        while (temp->next)
            temp = temp->next;
        temp->next = newNode;
    }
    return newNode;
}

/* Add a character to the macro content */
void addToContent(MacroNode *macro, char data)
{
    if (macro)
        addToCharList(&(macro->charList), data);
}

/* Read the macro content */
int readMacro(MacroNode* macro, char* buffer)
{
    char *word;
    int i;

    if (strstr(buffer, "endmacr"))
    {
        word = strtok(buffer, " \t");
        if (strcmp(word, "endmacr"))
            printf("Error: Unexpected %s after macro ends!\n", word);
        return 0; 
    }

    for (i = 0; i < (int)strlen(buffer); i++)
        addToContent(macro, buffer[i]);
    addToContent(macro, '\n');
    return 1;
}

/* Check if macro name is valid */
int isValidMacroName(MacroNode *head, const char *name)
{
    int i;
    if (findMacro(head, name))
    {
        printf("Error: Macro name '%s' is already defined.\n", name);
        return 0;
    }

    if (isdigit(name[0]))
    {
        printf("Error: Macro name '%s' cannot start with a number.\n", name);
        return 0;
    }

    for (i = 0; i < numReservedWords; i++)
    {
        if (!strcmp(name, reservedWords[i]))
        {
            printf("Error: Macro name '%s' is a reserved word.\n", name);
            return 0;
        }
    }
    return 1;
}

/* Define a new macro */
MacroNode* newMacro(MacroNode** macro_list, MacroNode** currentMacro, int* macro_reading)
{
    char *token = strtok(NULL, " \n\t");

    if (!token || !isValidMacroName(*macro_list, token)) 
        exit(1);

    *currentMacro = addMacro(macro_list);

    (*currentMacro)->macroName = (char*)malloc(strlen(token) + 1);
    if (!((*currentMacro)->macroName))
    {
        printf("Memory allocation failed\n");
        *currentMacro = NULL;
        exit(1);
    }
    strcpy((*currentMacro)->macroName, token);

    if ((token = strtok(NULL, " \n\t")))
    {
        printf("Error: Unexpected text '%s' after macro name \n", token);
        free((*currentMacro)->macroName);
        *currentMacro = NULL;
        exit(1);
    }

    *macro_reading = 1;
    return *currentMacro;
}

/* Find a macro by name */
MacroNode* findMacro(MacroNode *head, const char *name)
{
    MacroNode *current = head;
    while (current && name)
    {
        if (!strcmp(current->macroName, name))
            return current;
        current = current->next;
    }
    return NULL;
}

/* ------------------------------------Preprocessing Functions--------------------------------------------------------- */
/* Process a line of input */
void processLine(char *line, FILE *outputFile, MacroNode** macro_list, int *macro_reading, MacroNode **currentMacro)
{
    char *token, temp[MAXLINE] = {0}, *left;
    MacroNode *foundMacro = NULL;
    CharNode *content;

    if (*macro_reading)
    {
        *macro_reading = readMacro(*currentMacro, line);
        return;
    }

    strcpy(temp, line);
    token = strtok(temp, " \n\t");

    if (!token || token[0] == ';')
    {
        if (!token)
            fprintf(outputFile, "%s", line);
        else
            fprintf(outputFile, "%s\n", line);
        return;
    }

    if (!*macro_reading && token && !strcmp(token, "macr"))
    {
        *currentMacro = newMacro(macro_list, currentMacro, macro_reading);
        return;
    }

    /* Macro expansion */
    foundMacro = findMacro(*macro_list, token);
    if (foundMacro)
    {
        left = strstr(line, token) + strlen(token);
        content = foundMacro->charList;
        while (content)
        {
            fputc(content->data, outputFile);
            content = content->next;
        }
        fprintf(outputFile, "%s", left);
    }
    else 
        fprintf(outputFile, "%s\n", line);
}

/* Process a file for macro expansion */
void preProcessFile(const char* inputFilename, const char* outputFilename, MacroNode** macro_list)
{
    FILE *inputFile = fopen(inputFilename, "r");
    FILE *outputFile = fopen(outputFilename, "w");
    char line[MAXLINE];
    int macro_reading = 0;
    MacroNode *currentMacro = NULL;

    if (!inputFile || !outputFile)
    {
        printf("Error: Could not open file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile))
    {
        skipWhitespace(line);
        processLine(line, outputFile, macro_list, &macro_reading, &currentMacro);
    }

    fclose(inputFile);
    fclose(outputFile);
}

