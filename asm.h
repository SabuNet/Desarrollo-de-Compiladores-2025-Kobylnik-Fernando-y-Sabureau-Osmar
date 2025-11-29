#ifndef ASM_H
#define ASM_H

#include <stdio.h>
#include "tablaSimbolos.h"
#include "polaca.h"

void generarAssembler(const char *nombreArchivo, SymbolTable *tabla);
void generarEncabezado(FILE *asmFile);
void generarDeclaraciones(FILE *asmFile, SymbolTable *tabla);
void generarCodigo(FILE *asmFile);
void generarImportaciones(FILE *asmFile);
void compilarConFASM(const char *nombreASM, const char *nombreEXE);

#endif
