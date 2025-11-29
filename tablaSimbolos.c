#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "tablaSimbolos.h" // 👈 importante, incluye las definiciones

// --- Variables globales definidas una sola vez ---
SymbolTable table;
bool tablaInicializada = false;

// --- Funciones ---
void initSymbolTable(SymbolTable *table, int initialCapacity)
{
    table->symbols = malloc(sizeof(Symbol) * initialCapacity);
    table->size = 0;
    table->capacity = initialCapacity;
}

void addSymbol(SymbolTable *table, const char *id, int scope)
{
    if (table->size == table->capacity)
    {
        table->capacity *= 2;
        table->symbols = realloc(table->symbols, sizeof(Symbol) * table->capacity);
    }
    strcpy(table->symbols[table->size].id, id);
    table->symbols[table->size].scope = scope;
    table->symbols[table->size].value = 0;
    snprintf(table->symbols[table->size].asmName, sizeof(table->symbols[table->size].asmName), "%s_%d", id, scope);
    table->size++;
}

void printSymbolTable(const SymbolTable *table)
{
    printf("\n--- TABLA DE SIMBOLOS ---\n");
    for (int i = 0; i < table->size; i++)
    {
        printf("ID: %-10s | SCOPE: %d | VALUE: %d | ASM NAME: %s\n",
            
               table->symbols[i].id,
               table->symbols[i].scope,
               table->symbols[i].value,
               table->symbols[i].asmName);
    }
}

Symbol *getSymbol(SymbolTable *table, const char *id)
{
    for (int i = 0; i < table->size; i++)
    {
        if (strcmp(table->symbols[i].id, id) == 0)
        {
            return &table->symbols[i];
        }
    }
    return NULL;
}

// Busca símbolo según el scope actual: devuelve la entrada con mayor scope <= currentScope
Symbol *getSymbolScoped(SymbolTable *table, const char *id, int currentScope)
{
    Symbol *best = NULL;
    for (int i = 0; i < table->size; i++)
    {
        if (strcmp(table->symbols[i].id, id) == 0)
        {
            if (table->symbols[i].scope <= currentScope)
            {
                if (best == NULL || table->symbols[i].scope > best->scope)
                    best = &table->symbols[i];
            }
        }
    }
    return best;
}

void setSymbolValue(SymbolTable *table, const char *id, int value)
{
    Symbol *sym = getSymbol(table, id);
    if (sym == NULL)
    {
        printf("Error: variable '%s' no declarada.\n", id);
        return;
    }
    sym->value = value;
}

int getSymbolValue(SymbolTable *table, const char *id)
{
    Symbol *sym = getSymbol(table, id);
    if (sym == NULL)
    {
        printf("Error: variable '%s' no declarada.\n", id);
        return 0;
    }
    return sym->value;
}

void setSymbolValueFromString(SymbolTable *table, const char *id, const char *valueStr)
{
    int value = atoi(valueStr);
    setSymbolValue(table, id, value);
}
