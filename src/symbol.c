#include "symbol.h"
#include "assembler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* -----------------------------------Symbol Table Management Functions------------------------------------------------------------------ */
/* Add a symbol to the symbol table */
Symbol* addSymbol(Symbol **head, const char *name, int address, InfoType info_type, LocationMode location_Mode)
{
    Symbol *temp;
    Symbol *newSymbol = (Symbol *)malloc(sizeof(Symbol));
    if (!newSymbol)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    strncpy(newSymbol->name, name, sizeof(newSymbol->name) - 1);
    newSymbol->address = address;
    newSymbol->locationMode = location_Mode;
    newSymbol->infoType = info_type;
    newSymbol->Exadresses = NULL;
    newSymbol->next = NULL;

    if (!*head)
        *head = newSymbol;
    else
    {
        temp = *head;
        while (temp->next)
            temp = temp->next;
        temp->next = newSymbol;
    }
    return newSymbol;
}

/* Find symbol by name and returns if exists */
Symbol* findSymbol(Symbol *head, const char *name) 
{
    Symbol *current = head;
    if (name)
    {
        while (current)
        {
            if (!strcmp(current->name, name)) 
                return current;

            current = current->next;  
        }
    }
    return NULL;  
}

/* Free the symbol table */
void freeSymbolTable(Symbol *head)
{
    Symbol *temp;
    freeExAdresses(head);

    while (head)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

/* Add external address to symbol */
void addExAddress(Symbol *symbol, int ic)
{
    ExAdress *newAddress = (ExAdress *)malloc(sizeof(ExAdress));
    if (!newAddress)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    newAddress->ic = ic;
    newAddress->next = NULL;

    if (!symbol->Exadresses)
        symbol->Exadresses = newAddress;
    else
    {
        ExAdress *current = symbol->Exadresses;
        while (current->next)
            current = current->next;
        current->next = newAddress;
    }
}

/* Free external addresses */
void freeExAdresses(Symbol *symbol)
{
    ExAdress *current = symbol->Exadresses;
    while (current)
    {
        ExAdress *temp = current;
        current = current->next;
        free(temp);
    }
    symbol->Exadresses = NULL;
}

/* Check if symbol name is valid */
int isValidSymbolName(Symbol *head, const char *name)
{
    int i;
    if (findSymbol(head, name)) 
    {
        printf("Error: Symbol name '%s' is already defined.\n", name);
        eror++;
        return 0;
    }

    if (isdigit(name[0])) 
    {
        printf("Error: Symbol name '%s' cannot start with a number.\n", name);
        eror++;
        return 0;
    }
    
    if (!isalpha(name[0])) 
    {
        printf("Error: Symbol name '%s' most start with a letter.\n", name);
        eror++;
        return 0;
    }

    for (i = 0; i < MAX_OPCODES; i++) 
    {
        if (!strcmp(name, opcodeTable[i].name)) 
        {
            printf("Error: Symbol name '%s' is a reserved word.\n", name);
            eror++;
            return 0;
        }
    }
    return 1;
}

/* Update symbol addresses with an offset */
void updateSymbolAddresses(Symbol *head, int offset)
{
    Symbol *current = head;
    while (current)
    {
        if (current->infoType == 1)
            current->address += offset;

        current = current->next;
    }
}
