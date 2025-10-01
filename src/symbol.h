#ifndef SYMBOL_H
#define SYMBOL_H

/* -----------------------------------Constants------------------------------------------------------------------ */
#define MAX_SYMBOL_LENGTH 31

/* -----------------------------------Enumerations & Structures------------------------------------------------------------------ */
/* symbol location types */
typedef enum {
    NORMAL,
    EXTERNAL,
    ENTRY
} LocationMode;

/* symbol information types */
typedef enum {
    CODE,
    DATA
} InfoType;

/* adresses for external symbol showes */
typedef struct ExAdress {
    int ic;
    struct ExAdress *next; 
} ExAdress;

/* structure for symbols */
typedef struct Symbol {
    char name[MAX_SYMBOL_LENGTH];
    int address;
    InfoType infoType;  /* 1-data type, 0-code type */
    LocationMode locationMode;
    ExAdress *Exadresses;
    struct Symbol *next;
} Symbol;

/* -----------------------------------Function declarations--------------------------------------------------------- */
Symbol* addSymbol(Symbol **head, const char *name, int address, InfoType info_type, LocationMode location_Mode);
Symbol* findSymbol(Symbol *head, const char *name);
void printSymbolTable(Symbol *head);
void freeSymbolTable(Symbol *head);
void addExAddress(Symbol *symbol, int ic);
void freeExAdresses(Symbol *symbol);
int isValidSymbolName(Symbol *head, const char *name);
void updateSymbolAddresses(Symbol *head, int offset);

#endif

