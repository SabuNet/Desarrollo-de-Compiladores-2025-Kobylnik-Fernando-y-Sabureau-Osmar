#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "asm.h"
#include "tablaSimbolos.h"

int yyparse(void);
extern FILE *yyin;

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        fprintf(stderr, "Uso: %s <archivo_entrada>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin)
    {
        perror("Error al abrir el archivo");
        return 1;
    }

    // Obtener el nombre base del archivo de entrada
    char base[256];
    const char *input = argv[1];
    const char *slash = strrchr(input, '\\');
    const char *filename = slash ? slash + 1 : input; // elimina ruta
    strcpy(base, filename);
    char *dot = strrchr(base, '.');
    if (dot)
        *dot = '\0'; // elimina extension

    // Construir las rutas de salida
    char asmSalida[300], exeSalida[300];
    sprintf(asmSalida, "asm\\%s.asm", base);
    sprintf(exeSalida, "ejecutable\\%s.exe", base);

    int resultado_parseo = yyparse();

    if (resultado_parseo == 0)
    {
        printf("Parseo completado sin errores.\n");
        generarAssembler(asmSalida, &table);
        compilarConFASM(asmSalida, exeSalida);
    }
    else
    {
        printf("Error: yyparse() retorno %d.\n", resultado_parseo);
        printf("Parseo con errores.\n");
    }
    fclose(yyin);
    printSymbolTable(&table);

    return 0;
}