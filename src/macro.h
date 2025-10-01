#ifndef MACRO_H
#define MACRO_H

#include <stdio.h>

/* -----------------------------------Structures------------------------------------------------------------------ */
/* Macro char list structure */
typedef struct CharNode {
    char data;
    struct CharNode *next;
} CharNode;

/* Macro name structure associated to macro char list  */
typedef struct MacroNode {
    char *macroName;
    CharNode *charList;
    struct MacroNode *next;
} MacroNode;

/* -----------------------------------Global variables------------------------------------------------------------------ */
extern const char *reservedWords[];
extern int numReservedWords;

/* ------------------------------------Function declarations--------------------------------------------------------- */
/* Macro handling functions */
CharNode* createCharNode(char data);
void addToCharList(CharNode **head, char data);
MacroNode* createMacroNode();
MacroNode* addMacro(MacroNode **head);
void addToContent(MacroNode *macro, char data);
int readMacro(MacroNode* macro, char* buffer);
MacroNode* newMacro(MacroNode** macro_list, MacroNode** currentMacro, int* macro_reading);
MacroNode* findMacro(MacroNode *head, const char *name);
void freeMacro(MacroNode* head);

/* Preprocessing functions */
void processLine(char *line, FILE *outputFile, MacroNode **macro_list, int *macro_reading, MacroNode **currentMacro);
void preProcessFile(const char* inputFilename, const char* outputFilename, MacroNode** macro_list);

#endif

