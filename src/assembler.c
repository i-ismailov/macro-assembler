#include "assembler.h"
#include "common.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* -----------------------------------Global variables------------------------------------------------------------------ */
/* Operation code table */
Opcode opcodeTable[MAX_OPCODES] = {
   {"mov", 0, 2, {1, 1, 1, 1}, {0, 1, 1, 1}},
    {"cmp", 1, 2, {1, 1, 1, 1}, {1, 1, 1, 1}},
    {"add", 2, 2, {1, 1, 1, 1}, {0, 1, 1, 1}},
    {"sub", 3, 2, {1, 1, 1, 1}, {0, 1, 1, 1}},
    {"lea", 4, 2, {0, 1, 0, 0}, {0, 1, 1, 1}},
    {"clr", 5, 1, {0, 0, 0, 0}, {0, 1, 1, 1}},
    {"not", 6, 1, {0, 0, 0, 0}, {0, 1, 1, 1}},
    {"inc", 7, 1, {0, 0, 0, 0}, {0, 1, 1, 1}},
    {"dec", 8, 1, {0, 0, 0, 0}, {0, 1, 1, 1}},
    {"jmp", 9, 1, {0, 0, 0, 0}, {0, 1, 1, 0}},
    {"bne", 10, 1, {0, 0, 0, 0}, {0, 1, 1, 0}},
    {"red", 11, 1, {0, 0, 0, 0}, {0, 1, 1, 1}},
    {"prn", 12, 1, {0, 0, 0, 0}, {1, 1, 1, 1}},
    {"jsr", 13, 1, {0, 0, 0, 0}, {0, 1, 1, 0}},
    {"rts", 14, 0, {0, 0, 0, 0}, {0, 0, 0, 0}},
    {"stop", 15, 0, {0, 0, 0, 0}, {0, 0, 0, 0}}
};
unsigned int instructionArray[MAX_MEMORY_SIZE], dataArray[MAX_MEMORY_SIZE];
int IC = 0, DC = 0, eror = 0;

/* -----------------------------------Data and Instraction Arrys------------------------------------------------------------------ */
/* Instraction adding to instaction arry */
void addInstruction(unsigned int instruction)
{
    if (IC >= MAX_MEMORY_SIZE)
    {
        printf("Error: Instruction memory overflow\n");
        eror++;
        return;
    }
    instructionArray[IC++] = instruction;
}

/* Data adding to data arry */
void addData(unsigned int data)
{
    if (DC >= MAX_MEMORY_SIZE)
    {
        printf("Error: Data memory overflow\n");
        eror++;
        return;
    }
    dataArray[DC++] = data;
}

/* --------------------------------Managing opcodes and addressing methods---------------------------------------------------------- */
/* Opcode finding by name */
Opcode getOpcode(const char* name)
{
    int i;
    Opcode empty = {"", -1, -1, {0, 0, 0, 0}, {0, 0, 0, 0}};;
    for (i = 0; i < MAX_OPCODES; i++)
    {
        if (!strcmp(opcodeTable[i].name, name))
            return opcodeTable[i];
    }
    return empty;
}

/* Returning operand mode */
OperandMode getMode(char *operand)
{
    if (operand[0] == '#')
        return IMMEDIATE;
    
    else if (operand[0] == '*' && operand[1] == 'r' && isdigit(operand[2]) && operand[3] == '\0')
        return REGISTER_INDIRECT;
    
    else if (operand[0] == 'r' && isdigit(operand[1]) && operand[2] == '\0')
        return REGISTER_DIRECT;

    else
        return DIRECT;
}

/* Calculating instraction number of words */
int calculateL(char *operand1, char *operand2)
{
    int reg=0, L = 1;
    if (operand1)
    {
        int mode1 = getMode(operand1);
        if (mode1 == REGISTER_DIRECT || mode1 == REGISTER_INDIRECT)
            reg++;
        L++;
    }
    if (operand2)
    {
        int mode2 = getMode(operand2);
        if (mode2 == REGISTER_DIRECT || mode2 == REGISTER_INDIRECT)
            reg++;
        L++;
    }
    if (reg == 2)
        L--;

    return L;
}

/* Chek if the operands mode is valid to the opcode */
int isValidOperandMode(Opcode opcode, char *operand1, char *operand2)
{
    if (operand1 && !opcode.validSourceModes[getMode(operand1)])
    {
        printf("Error: Invalid source addressing mode for opcode '%s'\n", opcode.name);
        eror++;
        return 0;
    }

    if (operand2 && !opcode.validTargetModes[getMode(operand2)])
    {
        printf("Error: Invalid destination addressing mode for opcode '%s'\n", opcode.name);
        eror++;
        return 0;
    }
    return 1;
}

/* -------------------------------Bulding binary words------------------------------------------------------- */
/* Building the opcode binary word */
void opcodeWordBuild(char *opcode, char *operand1, char *operand2)
{
    unsigned int word = 0, A=4;
    int mode1, mode2, opcodeBinary = getOpcode(opcode).binary;

    if (opcodeBinary == -1)
    {
        printf("Error: Opcode not found.\n");
        eror++;
        return;
    }

    word |= opcodeBinary << 11;

    
    if (operand1)
    {
        mode1 = getMode(operand1);
        word |= (1 << (7 + mode1));
    }

    if (operand2)
    {
        mode2 = getMode(operand2);
        word |= (1 << (3 + mode2));
    }

    word |= A;
    addInstruction(word);
}

/* Bulding binary words for the operands */
void operandsWordBuild(Symbol *head, char *operand1, char *operand2, int operands_number)
{
    unsigned int word1=0, word2=0, A=4, R=2, E=1;
    int mode1=-1, mode2=-1;
    char *token;
    Symbol *currentSymbol;

    if (operands_number == 2)
    {
        if (operand1)
        {
            mode1 = getMode(operand1);
            switch(mode1) 
            {
                case IMMEDIATE:
                    token = strtok(operand1, "#");/* "#" only? */
                    word1=(atoi(token)) << 3;
                    word1|= A;
                    break;

                case DIRECT:
                    if ((currentSymbol = findSymbol(head, operand1)))
                    {
                        if (currentSymbol->locationMode == EXTERNAL)
                            word1 = E;

                        else
                        {
                            word1= currentSymbol->address;
                            word1|= R;
                        }
                    }
                    else
                        word1 = '?';
                    break;

                case REGISTER_INDIRECT:
                    word1= (operand1[2] - '0') << 6;
                    word1|= A;
                    break;

                case REGISTER_DIRECT:
                    word1= (operand1[1] - '0') << 6;
                    word1|= A;
                    break;

                default:
                    printf("Error: Unknown source operand mode\n");
                    eror++;
                    return;
            }
        }
        else
        {
            printf("Error: Source operand not found.\n");
            eror++;
            return;
        }
    }

    if (operands_number > 0)
    {
        if (operand2)
        {
            mode2 = getMode(operand2);
            switch(mode2) 
            {
                case IMMEDIATE:
                    token = strtok(operand2, "#");
                    word2=(atoi(token)) << 3;
                    word2|= A;
                    break;

                case DIRECT:
                    if ((currentSymbol = findSymbol(head, operand2)))
                    {
                        if (currentSymbol->locationMode == EXTERNAL)
                            word2 = E;

                        else
                        {
                            word2= currentSymbol->address;
                            word2|= R;
                        }
                    }
                    else
                        word2 = '?';
                    break;

                case REGISTER_INDIRECT:
                    word2= (operand2[2] - '0') << 3;
                    word2|= A;
                    break;

                case REGISTER_DIRECT:
                    word2= (operand2[1] - '0') << 3;
                    word2|= A;
                    break;

                default:
                    printf("Error: Unknown target operand mode\n");
                    eror++;
                    return;
            }
        }
        else
        {
            printf("Error: Target operand not found.\n");
            eror++;
            return;
        }
    }
    else
        return;

    if((mode1 == REGISTER_INDIRECT || mode1 == REGISTER_DIRECT) && (mode2 == REGISTER_INDIRECT || mode2 == REGISTER_DIRECT))
    {
        word1 |= word2;
        addInstruction(word1);
        return; 
    }

    if (mode1 >=0)
        addInstruction(word1);
    
    if (mode2 >=0)
        addInstruction(word2);
}

/* Building the Symbol binary word if exist */
void symbolWordBuild(Symbol *head, char *operand1, char *operand2)
{
    unsigned int word1=0, word2=0, R=2, E=1;
    int mode1=-1, mode2=-1;
    Symbol *currentSymbol = NULL;
  
    if (((operand1 && (mode1 = getMode(operand1)) == DIRECT))  ||  ((operand2 && ((mode2 = getMode(operand2)) == DIRECT))))
    {
        IC++;
        if (operand1)
        {
            if((currentSymbol = findSymbol(head, operand1))) 
            {
                if (currentSymbol->locationMode == EXTERNAL)
                {
                    word1 = E;
                    addExAddress(currentSymbol, IC);
                }
                else
                {
                    word1 = (currentSymbol->address) << 3;
                    word1 |= R;
                }
                instructionArray[IC++] = word1;
            }
            else
                IC++;
        }
        if (operand2)
        {
            if ((currentSymbol = findSymbol(head, operand2)))
            {
                if (currentSymbol->locationMode == EXTERNAL)
                {
                    word2 = E;
                    addExAddress(currentSymbol, IC);
                }
                else
                {
                    word2 = (currentSymbol->address) << 3;
                    word2 |= R;
                }
                instructionArray[IC++] = word2;
            }
            else
                IC++;
        }
    }
    else
        IC += calculateL(operand1, operand2);
}
 
/* ------------------------------------Output files creation--------------------------------------------------------- */
/* Create entry file */
void createEntryFile(Symbol *symbolTable, const char *filename)
{
    Symbol *current = symbolTable;
    FILE *file;
    int entryCount = 0;

    while (current)
    {
        if (current->locationMode == ENTRY)
            entryCount++;
        
        current = current->next;
    }

    if (!entryCount)
        return;
    

    file = fopen(filename, "w");
    if (!file)
    {
        printf("Error: Creating entries file\n");
        return;
    }

    current = symbolTable;

    while (current)
    {
        if (current->locationMode == ENTRY) 
            fprintf(file, "%s %d\n", current->name, current->address);
        
        current = current->next;
    }

    fclose(file);
}

/* Create external file */
void createExternFile(Symbol *symbolTable, const char *filename)
{
    Symbol *current = symbolTable;
    ExAdress *addr;
    FILE *file;
    int externCount = 0;

    while (current)
    {
        if (current->locationMode == EXTERNAL)
            externCount++;
        
        current = current->next;
    }

    if (!externCount)
        return;
    
    file = fopen(filename, "w");
    if (!file)
    {
        printf("Error: Creating externals file\n");
        return;
    }

    current = symbolTable;
    while (current)
    {
        if (current->locationMode == EXTERNAL)
        {
            addr = current->Exadresses;
            while (addr)
            {
                fprintf(file, "%s %04d\n", current->name, addr->ic + 100);
                addr = addr->next;
            }
        }
        current = current->next;
    }


    fclose(file);
}

/* Create object file */
void createObjectFile(const char *filename)
{
    int i;
    FILE *file = fopen(filename, "w");

    if (!file)
    {
        printf("Error: Creating object file\n");
        return;
    }

    fprintf(file, "   %d %d\n", IC, DC); 

    for (i = 0; i < IC; i++)
        fprintf(file, "%04d %05o \n", i+100, instructionArray[i] & 0x7FFF);
    
    for (i = 0; i < DC; i++)
        fprintf(file, "%04d %05o \n", IC+i+100, dataArray[i] & 0x7FFF);

    fclose(file);
}

/* ------------------------------------Assembler passes--------------------------------------------------------- */
/* First pass on the source file */
void firstPass(FILE *sourceFile, Symbol **symbolTable)
{
    char line[MAXLINE], *cleanLine, *token, symbolName[MAX_SYMBOL_LENGTH], *operand1, *operand2;
    int symbol_flag, i;
    Opcode opcode;

    while (fgets(line, sizeof(line), sourceFile))
    {
        operand1 = NULL, operand2 = NULL;
        symbol_flag = 0;
        cleanLine = skipWhitespace(line);

        if (cleanLine[0] == '\0' || cleanLine[0] == ';')
            continue;

        token = strtok(cleanLine, " \t");

        if (strchr(token, ':'))
        {
            strcpy(symbolName, token);
            *strchr(symbolName, ':') = '\0';
            token = strtok(NULL, " \t");

            if (!isValidSymbolName(*symbolTable, symbolName) && !strcmp(token ,".entry"))
                continue;
            else
                symbol_flag=1;
        }

        if (!token || !strcmp(token, ".entry"))
            continue;

        if (!strcmp(token, ".data") || !strcmp(token, ".string"))
        {
            if (symbol_flag)
                addSymbol(symbolTable, symbolName, DC, DATA, NORMAL);

            while (token)
            {
                if (!strcmp(token, ".data"))
                { 
                    while ((token = strtok(NULL, " ,\t")))
                        addData(atoi(token));
                }
                else if (!strcmp(token, ".string"))
                {
                    token = strtok(NULL, " \t\"");
                    for (i = 0; i <= (int)strlen(token); i++)
                        addData(token[i]);
                }

                if ((token = strtok(NULL, " \t")))
                {
                    printf("Error: Unexpected text '%s' after data line \n", token);
                    eror++;
                    return;
                }
            }
            continue;
        }

        if (!strcmp(token, ".extern"))
        {
            while ((token = strtok(NULL, " ,\t")))
            {
                if (!findSymbol(*symbolTable, token))
                    addSymbol(symbolTable, token, 0, CODE, EXTERNAL);
                else
                {
                    printf("Error: External symbol '%s' already exists \n", token);
                    eror++;
                    continue;
                }
            }
            continue;
        }
        
        if (symbol_flag)
            addSymbol(symbolTable, symbolName, IC+100, CODE, NORMAL);

        opcode = getOpcode(token);

        if (opcode.binary == -1)
        {
            printf("Eror: Unknown opcode: %s\n", token);
            eror++;
            return;
        }

        switch(opcode.operands)
        {
            case 0:
                if ((token = strtok(NULL, " \t")))
                {
                    printf("Eror: In line %d: too many operands\n ", IC);
                    eror++;
                    return;
                }
                break;

            case 1:
                if (!(operand2 = strtok(NULL, " \t")))
                {
                    printf("Error: In line %d: missing operand\n ", IC);
                    eror++;
                    return;
                }
                if ((operand1 = strtok(NULL, " ,\t")))
                {
                    printf("Error: In line %d: too many operands\n ", IC);
                    eror++;
                    return;
                }
                break;

            case 2:
                if (!(operand1 = strtok(NULL, " ,\t")))
                {
                    printf("Error: In line %d: missing first operand\n ", IC);
                    eror++;
                    return;
                }
                if (!(operand2 = strtok(NULL, " ,\t")))
                {
                    printf("Error: In line %d: missing second operand\n ", IC);
                    eror++;
                    return;
                }
                if ((token = strtok(NULL, " \t")))
                {
                    printf("Error: In line %d: too many operands\n ", IC);
                    eror++;
                    return;
                }
                break;

            default:
                printf("Error: Unknown opcode\n");
                eror++;
        }
        if (!isValidOperandMode(opcode, operand1, operand2))
        {
            eror++;
            continue;
        }
        opcodeWordBuild(opcode.name, operand1, operand2);
        operandsWordBuild(*symbolTable, operand1, operand2, opcode.operands);
    }    
}

/* Second pass on the source file */
void secondPass(FILE *sourceFile, Symbol **symbolTable)
{
    char line[MAXLINE], *token, *cleanLine, *operand1, *operand2;
    Symbol *currentSymbol;
    Opcode opcode;
    IC = 0;

    rewind(sourceFile);

    while (fgets(line, sizeof(line), sourceFile))
    {
        operand1 = NULL, operand2 = NULL;

        cleanLine = skipWhitespace(line);

        if (cleanLine[0] == '\0' || cleanLine[0] == ';')
            continue;

        token = strtok(cleanLine, " \t");

        if (strchr(token, ':'))
            token = strtok(NULL, " \t");

        if (!strcmp(token, ".data") || !strcmp(token, ".string") || !strcmp(token, ".extern"))
            continue;

        if (!strcmp(token, ".entry"))
        {
            token = strtok(NULL, " \t");

            if ((currentSymbol = findSymbol(*symbolTable, token)))
                currentSymbol->locationMode = ENTRY;
            else
            {
                printf("Error: Undefined symbol '%s' in .entry directive\n", token);
                eror++;
            }
            continue;
        }

        opcode = getOpcode(token);
        if (opcode.binary == -1)
        {
            printf("Error: Unknown opcode: %s\n", token);
            eror++;
            continue;
        }

        switch (opcode.operands)
        {
            case 2:
                operand1 = strtok(NULL, " ,\t");
                operand2 = strtok(NULL, " ,\t");
                break;

            case 1:
                operand2 = strtok(NULL, " \t");
                break;
        }
        symbolWordBuild(*symbolTable, operand1, operand2);
    }
}

