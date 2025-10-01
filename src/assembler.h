#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include "symbol.h"
#include <stdio.h>

/* -----------------------------------Constants------------------------------------------------------------------ */
#define MAX_MEMORY_SIZE 1024
#define MAX_OPCODES 16
#define MAX_OPCODE_LENGTH 5
#define MAX_OPERANDS 2

/* -----------------------------------Structures------------------------------------------------------------------ */
/* structure for operation code (Opcode) */
typedef struct {
    char name[MAX_OPCODE_LENGTH];
    int binary;
    int operands;
    int validSourceModes[4];
    int validTargetModes[4];
} Opcode;

/* types of operands modes */
typedef enum {
    IMMEDIATE,
    DIRECT,
    REGISTER_INDIRECT,
    REGISTER_DIRECT
} OperandMode;

/* -----------------------------------Global variables------------------------------------------------------------------ */
extern Opcode opcodeTable[MAX_OPCODES];
extern unsigned int instructionArray[MAX_MEMORY_SIZE];
extern unsigned int dataArray[MAX_MEMORY_SIZE];
extern int IC;   /* Instruction Counter */
extern int DC;   /* Data Counter */
extern int eror; /* Error Counter */

/* ------------------------------------Function declarations--------------------------------------------------------- */
/* Assembler passes */
void firstPass(FILE *sourceFile, Symbol **symbolTable);
void secondPass(FILE *sourceFile, Symbol **symbolTable);

void createEntryFile(Symbol *symbolTable, const char *filename);
void createExternFile(Symbol *symbolTable, const char *filename);
void createObjectFile(const char *filename);

/* Data and Instraction Arrys */
void addInstruction(unsigned int instruction);
void addData(unsigned int data);

/* Managing opcodes and addressing methods */
Opcode getOpcode(const char* name);
OperandMode getMode(char *operand);
int calculateL(char *operand1, char *operand2);
int isValidOperandMode(Opcode opcode, char *operand1, char *operand2);

void opcodeWordBuild(char *opcode, char *operand1, char *operand2);
void operandsWordBuild(Symbol *head, char *operand1, char *operand2, int operands_number);
void symbolWordBuild(Symbol *head, char *operand1, char *operand2);

#endif

