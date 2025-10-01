#include "assembler.h"
#include "symbol.h"
#include "macro.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    Symbol *symbolTable = NULL;
    FILE *sourceFile;
    char inputFilename[MAXLINE], outputFilename[MAXLINE+5];
    int fileIndex;
    MacroNode *macro_list = NULL;

    if (argc < 2)
    {
        printf("Please enter at least one source file!\n");
        return 1;
    }

    for (fileIndex = 1; fileIndex < argc; fileIndex++)
    {
        symbolTable = NULL;
        macro_list = NULL;
	IC = 0, DC = 0, eror = 0;

        strncpy(inputFilename, argv[fileIndex], MAXLINE);
        inputFilename[MAXLINE-1] = '\0'; 

        /* Step 1: Expand macros */
        sprintf(outputFilename, "%s.mcr", inputFilename);
        preProcessFile(inputFilename, outputFilename, &macro_list);

        /* Step 2: Open the expanded file for the assembler */
        sourceFile = fopen(outputFilename, "r");
        if (!sourceFile)
        {
            printf("Error: Cannot open expanded file: '%s'\n", outputFilename);
            freeMacro(macro_list);
            continue;
        }
        outputFilename[0] = '\0';

        /* Step 3: First pass */
        firstPass(sourceFile, &symbolTable);
        updateSymbolAddresses(symbolTable, IC + 100);

        /* Step 4: Second pass */
        secondPass(sourceFile, &symbolTable);

        /* Step 5: Generate output files if no errors occurred */
        if (!eror)
        {
            sprintf(outputFilename, "%s.ob", inputFilename);
            createObjectFile(outputFilename);

            sprintf(outputFilename, "%s.ent", inputFilename);
            createEntryFile(symbolTable, outputFilename);

            sprintf(outputFilename, "%s.ext", inputFilename);
            createExternFile(symbolTable, outputFilename);
	    printf("Assembly completed for %s. Output files generated.\n", inputFilename);
        }
	else
	     printf("Assembly completed for %s. Output files NOT generated.\n", inputFilename);

        fclose(sourceFile);
        freeSymbolTable(symbolTable);
        freeMacro(macro_list);

    }

    return 0;
}

