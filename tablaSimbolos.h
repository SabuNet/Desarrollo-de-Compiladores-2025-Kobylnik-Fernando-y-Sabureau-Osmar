#ifndef TABLA_SIMBOLOS_H
#define TABLA_SIMBOLOS_H

#include <stdbool.h>

// --- Estructuras ---
typedef struct {
    char id[1000];
    int value;
    int scope;
    char asmName[1000];
} Symbol;

typedef struct {
    Symbol *symbols;
    int size;
    int capacity;
} SymbolTable;

// --- Variables globales declaradas (no definidas) ---
extern SymbolTable table;
extern bool tablaInicializada;

// --- Funciones ---
void initSymbolTable(SymbolTable *table, int initialCapacity);
void addSymbol(SymbolTable *table, const char *id, int scope);
void printSymbolTable(const SymbolTable *table);
Symbol* getSymbol(SymbolTable *table, const char *id);
// Busca el símbolo con el id más cercano al scope actual (max scope <= currentScope)
Symbol* getSymbolScoped(SymbolTable *table, const char *id, int currentScope);
void setSymbolValue(SymbolTable *table, const char *id, int value);
int getSymbolValue(SymbolTable *table, const char *id);
void setSymbolValueFromString(SymbolTable *table, const char *id, const char *valueStr);

#endif
