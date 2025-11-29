#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "asm.h"
#include "tablaSimbolos.h"
#include "polaca.h"
#include <ctype.h>

int *esEtiqueta = NULL; /* se inicializa en generarCodigo */

// --------------------------------------
// Encabezado base PE + secciones
// --------------------------------------
void generarEncabezado(FILE *asmFile)
{
    fprintf(asmFile,
            "format PE console\n"
            "include 'C:\\fasm\\INCLUDE\\WIN32A.INC'\n"
            "entry start\n\n");
}

/* helpers (ponerlos arriba de generarCodigo) */
static int is_number_token(const char *s)
{
    if (!s || !s[0])
        return 0;
    if (s[0] == '-' && isdigit((unsigned char)s[1]))
        return 1;
    return isdigit((unsigned char)s[0]);
}

static const char *operand_name(char **temps, int idx)
{
    if (temps[idx])
        return temps[idx];
    /* Si es un literal numérico, devolver tal cual. Si es una variable,
       buscar en la tabla de símbolos y devolver su nombre mangleado (asmName).
       Esto evita generar referencias a 'i' cuando la declaración es 'i_0'. */
    const char *tok = polaca[idx]; /* polaca es tu arreglo global */
    if (!tok)
        return tok;
    if (is_number_token(tok))
        return tok;
    /* buscar símbolo en la tabla global 'table' (declarada en tablaSimbolos.c) */
    Symbol *sym = getSymbol(&table, tok);
    if (sym && sym->asmName[0] != '\0')
        return sym->asmName;

    /* Si no lo encontró directamente, buscar por id exacto o por asmName que tenga el id como prefijo (id_scope)
       Esto cubre casos donde 'polaca' contiene 'i' pero la tabla solo tiene 'i_0' como asmName, o cuando el
       token contiene el asmName ya (entonces getSymbol no lo encuentra porque busca por id).
    */
    for (int s = 0; s < table.size; s++)
    {
        if (strcmp(table.symbols[s].id, tok) == 0 && table.symbols[s].asmName[0] != '\0')
        {
            return table.symbols[s].asmName;
        }
        /* si el asmName comienza con "tok_" lo consideramos un match */
        size_t toklen = strlen(tok);
        if (strlen(table.symbols[s].asmName) > toklen + 1 &&
            strncmp(table.symbols[s].asmName, tok, toklen) == 0 && table.symbols[s].asmName[toklen] == '_')
        {
            return table.symbols[s].asmName;
        }
        /* si polaca ya trae el asmName, devolverlo tal cual */
        if (strcmp(table.symbols[s].asmName, tok) == 0)
            return table.symbols[s].asmName;
    }

    /* fallback: devolver el token original */
    return tok;
}

// --------------------------------------
// Declaraciones de variables (Symbol Table)
// --------------------------------------
void generarDeclaraciones(FILE *asmFile, SymbolTable *tabla)
{ // Agregar filtro de scope =0.
    fprintf(asmFile, "section '.data' data readable writeable\n");
    // Emitir cada nombre ASM una sola vez (globals y locals mangleados).
    for (int i = 0; i < tabla->size; i++)
    {
        int already = 0;
        for (int j = 0; j < i; j++)
        {
            if (strcmp(tabla->symbols[j].asmName, tabla->symbols[i].asmName) == 0)
            {
                already = 1;
                break;
            }
        }
        if (!already)
        {
            fprintf(asmFile, " %s dd %d\n", tabla->symbols[i].asmName, tabla->symbols[i].value);
        }
    }
    fprintf(asmFile, " formatoEntero db '%%d', 10, 0\n\n"); /* temporales para resultados intermedios */

    /* Un único temporal en memoria */
    fprintf(asmFile, " __tmp dd 0\n\n");
}

// --------------------------------------
// Codigo traducido desde la polaca
// --------------------------------------
void generarCodigo(FILE *asmFile)
{
    /* asegurar esEtiqueta del tamaño correcto (polaca_index+1) */
    if (esEtiqueta)
        free(esEtiqueta);
    esEtiqueta = calloc(polaca_index + 1 + 1, sizeof(int)); /* +1 por etiqueta final */
    if (!esEtiqueta)
    {
        perror("calloc esEtiqueta");
        return;
    }

    /* -------------------------------------------------------
       1. Primera pasada: marcar destinos de saltos
       ------------------------------------------------------- */
    for (int i = 0; i < polaca_index; i++)
    {
        const char *token = polaca[i];

        if (strcmp(polaca[i], "JGE") == 0 ||
            strcmp(polaca[i], "JMP") == 0 ||
            strcmp(polaca[i], "JLE") == 0 ||
            strcmp(polaca[i], "JNE") == 0 ||
            strcmp(polaca[i], "JE") == 0 ||
            strcmp(polaca[i], "JG") == 0 ||
            strcmp(polaca[i], "JL") == 0)
        {
            int destino = atoi(polaca[i + 1]);

            if (destino >= polaca_index)
                destino = polaca_index;

            if (destino >= 0 && destino <= polaca_index)
                esEtiqueta[destino] = 1;
            else
                fprintf(stderr, "WARN: destino invalido %d en polaca[%d]\n", destino, i + 1);
        }
    }

    /* -------------------------------------------------------
       2. Crear etiqueta final SIEMPRE
       ------------------------------------------------------- */
    esEtiqueta[polaca_index] = 1;

    /* DEBUG opcional */
    fprintf(stderr, "Etiquetas marcadas:");
    for (int i = 0; i <= polaca_index; ++i)
        if (esEtiqueta[i])
            fprintf(stderr, " %d", i);
    fprintf(stderr, "\n");

    /* -------------------------------------------------------
       3. Encabezado ASM
       ------------------------------------------------------- */
    fprintf(asmFile, "section '.code' code readable executable\n");
    fprintf(asmFile, "start:\n");

    /* -------------------------------------------------------
       Preparación de pila virtual
       ------------------------------------------------------- */
    int vlen = polaca_index + 8;
    int *stack = malloc(sizeof(int) * vlen);
    if (!stack)
    {
        perror("malloc stack");
        return;
    }
    int sp = 0;

    char **temps = malloc(sizeof(char *) * vlen);
    if (!temps)
    {
        free(stack);
        perror("malloc temps");
        return;
    }
    for (int t = 0; t < vlen; t++)
        temps[t] = NULL;

    const char *singleTmpName = "__tmp";

    /* -------------------------------------------------------
       4. Recorrer polaca
       ------------------------------------------------------- */
    for (int i = 0; i < polaca_index; i++)
    {
        if (esEtiqueta[i])
            fprintf(asmFile, "L%d:\n", i);

        const char *token = polaca[i];

        /* ---------- Operadores aritméticos ---------- */
        if (strcmp(token, "+") == 0 ||
            strcmp(token, "-") == 0 ||
            strcmp(token, "*") == 0 ||
            strcmp(token, "/") == 0)
        {
            if (sp < 2)
            {
                fprintf(stderr, "Error: pila insuficiente para operador %s en i=%d\n", token, i);
                continue;
            }
            int idx_op2 = stack[--sp];
            int idx_op1 = stack[--sp];

            const char *op1name = operand_name(temps, idx_op1);
            const char *op2name = operand_name(temps, idx_op2);

            int op1_num = is_number_token(op1name);
            int op2_num = is_number_token(op2name);

            fprintf(asmFile, "    ; %s %s %s\n", op1name, token, op2name);

            if (op1_num)
                fprintf(asmFile, "    mov eax, %s\n", op1name);
            else
                fprintf(asmFile, "    mov eax, [%s]\n", op1name);

            if (strcmp(token, "+") == 0)
            {
                if (op2_num)
                    fprintf(asmFile, "    add eax, %s\n", op2name);
                else
                    fprintf(asmFile, "    add eax, [%s]\n", op2name);
            }
            else if (strcmp(token, "-") == 0)
            {
                if (op2_num)
                    fprintf(asmFile, "    sub eax, %s\n", op2name);
                else
                    fprintf(asmFile, "    sub eax, [%s]\n", op2name);
            }
            else if (strcmp(token, "*") == 0)
            {
                if (op2_num)
                    fprintf(asmFile, "    imul eax, %s\n", op2name);
                else
                {
                    fprintf(asmFile, "    mov ebx, [%s]\n", op2name);
                    fprintf(asmFile, "    imul eax, ebx\n");
                }
            }
            else if (strcmp(token, "/") == 0)
            {
                if (op2_num)
                    fprintf(asmFile, "    mov ebx, %s\n", op2name);
                else
                    fprintf(asmFile, "    mov ebx, [%s]\n", op2name);

                fprintf(asmFile, "    cdq\n");
                fprintf(asmFile, "    idiv ebx\n");
            }

            /* Guardar en temporal */
            fprintf(asmFile, "    ; resultado temporal -> %s\n", singleTmpName);
            fprintf(asmFile, "    mov dword [%s], eax\n", singleTmpName);

            temps[i] = (char *)singleTmpName;
            stack[sp++] = i;

            /* ---------- FIX: asignación inmediata ---------- */
            if (i + 2 < polaca_index && strcmp(polaca[i + 2], "=") == 0)
            {
                const char *destVar = operand_name(temps, i + 1);
                fprintf(asmFile, "    ; resultado -> %s (asignacion inmediata)\n", destVar);
                fprintf(asmFile, "    mov dword [%s], eax\n", destVar);
            }
            continue;
        }

        /* ---------- ASIGNACIÓN ---------- */
        if (strcmp(token, "=") == 0)
        {
            if (sp < 2)
            {
                fprintf(stderr, "Error: pila insuficiente para asignacion '=' en i=%d\n", i);
                continue;
            }
            int idx_var = stack[--sp];
            int idx_val = stack[--sp];

            const char *varname = operand_name(temps, idx_var);
            const char *valname = operand_name(temps, idx_val);

            if (is_number_token(valname))
                fprintf(asmFile, "    mov eax, %s\n", valname);
            else
                fprintf(asmFile, "    mov eax, [%s]\n", valname);

            fprintf(asmFile, "    ; %s = %s\n", varname, valname);
            fprintf(asmFile, "    mov dword [%s], eax\n", varname);

            stack[sp++] = idx_var;
            continue;
        }

        /* ---------- Comparaciones ---------- */
        if (strcmp(token, "<") == 0 || strcmp(token, ">") == 0 ||
            strcmp(token, "<=") == 0 || strcmp(token, ">=") == 0 ||
            strcmp(token, "==") == 0 || strcmp(token, "!=") == 0)
        {
            if (sp < 2)
            {
                fprintf(stderr, "Error: pila insuficiente para comparacion %s en i=%d\n", token, i);
                continue;
            }
            int idx_op2 = stack[--sp];
            int idx_op1 = stack[--sp];

            const char *op1name = operand_name(temps, idx_op1);
            const char *op2name = operand_name(temps, idx_op2);

            int op1_num = is_number_token(op1name);
            int op2_num = is_number_token(op2name);

            fprintf(asmFile, "    ; %s %s %s\n", op1name, token, op2name);

            if (op1_num)
                fprintf(asmFile, "    mov eax, %s\n", op1name);
            else
                fprintf(asmFile, "    mov eax, [%s]\n", op1name);

            if (op2_num)
                fprintf(asmFile, "    cmp eax, %s\n", op2name);
            else
                fprintf(asmFile, "    cmp eax, [%s]\n", op2name);

            continue;
        }

        /* ---------- PRINT ---------- */
        if (strcmp(token, "print") == 0)
        {
            if (sp < 1)
            {
                fprintf(stderr, "Error: pila vacia para print en i=%d\n", i);
                continue;
            }
            int idx_val = stack[--sp];
            const char *valname = operand_name(temps, idx_val);
            int val_num = is_number_token(valname);

            fprintf(asmFile, "    ; print(%s)\n", valname);
            if (val_num)
                fprintf(asmFile, "    mov eax, %s\n    push eax\n", valname);
            else
                fprintf(asmFile, "    push dword [%s]\n", valname);

            fprintf(asmFile, "    push formatoEntero\n    call [printf]\n    add esp, 8\n");
            continue;
        }

        /* ---------- SALTOS ---------- */
        if (strcmp(token, "JGE") == 0 || strcmp(token, "JLE") == 0 ||
            strcmp(token, "JMP") == 0 || strcmp(token, "JNE") == 0 ||
            strcmp(token, "JE") == 0 || strcmp(token, "JG") == 0 ||
            strcmp(token, "JL") == 0)
        {
            int destino = atoi(polaca[i + 1]);
            if (destino >= polaca_index)
                destino = polaca_index;

            fprintf(asmFile, "    %s L%d\n", token, destino);
            i++;
            continue;
        }

        /* ---------- Operando ---------- */
        if (token && token[0] != '\0')
            stack[sp++] = i;
    }
    /* -------------------------------------------------------
   4.5 Imprimir etiqueta final si corresponde
   ------------------------------------------------------- */
    if (esEtiqueta[polaca_index])
    {
        fprintf(asmFile, "L%d:\n", polaca_index);
    }
    /* -------------------------------------------------------
       5. Final del programa
       ------------------------------------------------------- */
    fprintf(asmFile, "    call [getchar]\n");
    fprintf(asmFile, "    invoke ExitProcess, 0\n\n");

    free(temps);
    free(stack);
}

// --------------------------------------
// Importaciones y formato printf
// --------------------------------------
void generarImportaciones(FILE *asmFile)
{
    fprintf(asmFile, "section '.idata' import data readable writeable\n");
    fprintf(asmFile, "    library kernel32,'kernel32.dll',\\\n");
    fprintf(asmFile, "            msvcrt,'msvcrt.dll'\n");
    fprintf(asmFile, "    import kernel32, ExitProcess,'ExitProcess'\n");
    fprintf(asmFile, "    import msvcrt, printf,'printf', getchar,'getchar'\n");
}

// --------------------------------------
// Compilar con FASM
// --------------------------------------
void compilarConFASM(const char *nombreASM, const char *nombreEXE)
{
    char comando[512];
    sprintf(comando, "fasm %s %s", nombreASM, nombreEXE);

    printf("Ejecutando: %s\n", comando);
    int result = system(comando);

    if (result == 0)
        printf("Compilacion exitosa. Ejecutable generado: %s\n", nombreEXE);
    else
        printf("Error al ejecutar FASM. Código: %d\n", result);
}

// --------------------------------------
// Funcion principal
// --------------------------------------
void generarAssembler(const char *nombreArchivo, SymbolTable *tabla)
{
    FILE *asmFile = fopen(nombreArchivo, "w");
    if (!asmFile)
    {
        perror("Error al crear el archivo ASM");
        return;
    }

    generarEncabezado(asmFile);
    generarDeclaraciones(asmFile, tabla);
    generarCodigo(asmFile);
    generarImportaciones(asmFile);

    fclose(asmFile);
    printf("Archivo ASM generado correctamente: %s\n", nombreArchivo);
}
