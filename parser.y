%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "tablaSimbolos.h"

/* ------------------ DECLARACIONES ------------------ */
int yylex(void);
void yyerror(const char *s);
extern FILE *yyin;

// Incluir la definicion de SymbolTable

// Declarar funciones de tablaSimbolos.c
extern void setSymbolValue(SymbolTable *table, const char *id, int value);
extern int getSymbolValue(SymbolTable *table, const char *id);
extern Symbol* getSymbol(SymbolTable *table, const char *id);
extern int alcanceActual;
extern SymbolTable table;
extern bool tablaInicializada;

void yyerror(const char *s) {
    fprintf(stderr, "Error sintactico: %s\n", s);
}

#define MAX_POLACA 1000
#define MAX_SALTOS 100

char *polaca[MAX_POLACA];
int polaca_index = 0;
int pilaSaltosVacia();
char ultimoComparador[4];

int pila_saltos[MAX_SALTOS];
int tope_pila_saltos = -1;
const char* saltoDirecto(const char* comp);

void agregarPolaca(const char *token) {
    if (polaca_index < MAX_POLACA)
        polaca[polaca_index++] = strdup(token);
}

// Resolver identificador según alcance y agregar su nombre ASM (o el id si no existe)
void agregarPolacaID(const char *id) {
    if (!tablaInicializada) {
        initSymbolTable(&table, 50);
        tablaInicializada = true;
    }
    Symbol *s = getSymbolScoped(&table, id, alcanceActual);
    if (s != NULL) {
        agregarPolaca(s->asmName);
    } else {
        agregarPolaca(id);
    }
}

int pilaSaltosVacia() {
    return (tope_pila_saltos < 0);
}

void imprimirPolaca() {
    printf("ENTRAMOS A LA FUNCION imprimirPolaca\n");
    for (int i = 0; i < polaca_index; i++)
        printf("%2d: %s\n", i, polaca[i]);
    printf("\n");
}

void pushSalto(int index) {
    pila_saltos[++tope_pila_saltos] = index;
}

int popSalto() {
    return pila_saltos[tope_pila_saltos--];
}

const char* saltoInverso(const char* comp) {
    if (strcmp(comp, ">") == 0) return "JLE";
    if (strcmp(comp, "<") == 0) return "JGE";
    if (strcmp(comp, ">=") == 0) return "JL";
    if (strcmp(comp, "<=") == 0) return "JG";
    if (strcmp(comp, "==") == 0) return "JNE";
    if (strcmp(comp, "!=") == 0) return "JE";
    return "JMP"; // fallback
}

const char* saltoDirecto(const char* comp) {
    if (strcmp(comp, ">") == 0) return "JG";   // Jump if greater
    if (strcmp(comp, ">=") == 0) return "JGE";
    if (strcmp(comp, "<") == 0) return "JL";
    if (strcmp(comp, "<=") == 0) return "JLE";
    if (strcmp(comp, "==") == 0) return "JE";
    if (strcmp(comp, "!=") == 0) return "JNE";
    return "JMP"; // por seguridad
}

/* NUEVOO */
/* pilas separadas para falsos y verdaderos */
int pila_false[MAX_SALTOS];
int tope_pila_false = -1;

int pila_true[MAX_SALTOS];
int tope_pila_true = -1;

/* push / pop false */
void pushFalse(int idx) {
    pila_false[++tope_pila_false] = idx;
}
int popFalse() {
    if (tope_pila_false < 0) return -1;
    return pila_false[tope_pila_false--];
}
int emptyFalse() { return tope_pila_false < 0; }

/* push / pop true */
void pushTrue(int idx) {
    pila_true[++tope_pila_true] = idx;
}
int popTrue() {
    if (tope_pila_true < 0) return -1;
    return pila_true[tope_pila_true--];
}
int emptyTrue() { return tope_pila_true < 0; }
int inicioIf = -1;

/* FOR */
typedef struct {
    int inicioCondicion;     /* índice donde empieza la condicion (label) */
    int saltoCondicion;      /* índice del placeholder JGE a parchear */
    /* buffer dinamico para tokens del incremento */
    char **incrTokens;
    int incrCount;
    int incrCapacity;
} ForControl;

ForControl pilaFor[MAX_SALTOS];
int tope_pila_for = -1;

void initForControl(ForControl *f) {
    f->inicioCondicion = -1;
    f->saltoCondicion = -1;
    f->incrTokens = NULL;
    f->incrCount = 0;
    f->incrCapacity = 0;
}

void pushFor(int inicioCond, int saltoCond) {
    if (tope_pila_for + 1 < MAX_SALTOS) {
        tope_pila_for++;
        initForControl(&pilaFor[tope_pila_for]);
        pilaFor[tope_pila_for].inicioCondicion = inicioCond;
        pilaFor[tope_pila_for].saltoCondicion = saltoCond;
    }
}

ForControl popFor() {
    if (tope_pila_for >= 0) {
        return pilaFor[tope_pila_for--];
    } else {
        ForControl empty;
        initForControl(&empty);
        return empty;
    }
}

void for_append_incr_token(ForControl *f, const char *tok) {
    if (f->incrCount + 1 > f->incrCapacity) {
        int newcap = (f->incrCapacity == 0) ? 8 : f->incrCapacity * 2;
        f->incrTokens = realloc(f->incrTokens, newcap * sizeof(char*));
        f->incrCapacity = newcap;
    }
    f->incrTokens[f->incrCount++] = strdup(tok);
}

/* emitir los tokens de incremento almacenados en el for */
void for_emit_incr_tokens(ForControl *f) {
    for (int i = 0; i < f->incrCount; ++i) {
        const char *tok = f->incrTokens[i];
        /* Si el token es un identificador conocido, usar agregarPolacaID
           para insertar el asmName (ej: convertir 'i' en 'i_0').
           En caso contrario, insertar el token tal cual (constantes/operadores). */
        if (tok && isalpha((unsigned char)tok[0])) {
            agregarPolacaID(tok);
        } else {
            agregarPolaca(tok);
        }
        free(f->incrTokens[i]);
    }
    free(f->incrTokens);
    f->incrTokens = NULL;
    f->incrCount = 0;
    f->incrCapacity = 0;
}
int inicioCondicionFor = -1;
%}

/* ------------------ TIPOS SEMANTICOS ------------------ */
%union {
    int intval;
    char *id;
    char* op;
    char* str_val;
}

/* ------------------ TOKENS ------------------ */
%token BEGIN 260
%token END 261
%token IF 262
%token FOR 263
%token INT 264
%token PRINT 265
%token FUNC 266
%token <id> ID 270
%token <intval> CTEINT 271
%token PAA 280
%token PAC 281
%token LLA 282
%token LLC 283
%token COM 286
%token PYC 287
%token ADI 290
%token RES 291
%token DIV 292
%token MUL 293
%token ASIG 294
%token MAS1 295
%token MEN1 296   /*Sacar*/
%token <op> IGU 300
%token <op> MA 301
%token <op> MAIGU 302
%token <op> ME 303
%token <op> MEIGU 304
%token <op> DIS 305
%token AND 306
%token OR 307

%type <id> expresion termino factor
%type  <op> comparador
%type <str_val> incremento

/* ------------------ PRECEDENCIAS ------------------ */
%left OR
%left AND
%left DIS
%nonassoc IGU MA MAIGU ME MEIGU
%left ADI RES
%left MUL DIV

/* ------------------ TIPOS NO TERMINALES ------------------ */

%%

/* ---------------------------------------------------------- */
/*  CABEZA                                                    */
/* ---------------------------------------------------------- */ 

programa:
      BEGIN {
            if (!tablaInicializada) {
                initSymbolTable(&table, 50);
                tablaInicializada = true;
            }
        } declaraciones sentencias END
        { printf("Programa valido.\n");
            imprimirPolaca(); }
        | BEGIN END
    ;

/* ---------------------------------------------------------- */
/*  SENTENCIAS                                                */
/* ---------------------------------------------------------- */

/* Lista de sentencias o declaraciones principales del programa */

sentencias:
      sentencia sentencias
    | sentencia 
    ;

sentencia:
      bloque_control  /* IF y FOR no anidados entre sí */
    | sentencia_simple
    ;

/* ---------------------------------------------------------- */
/*  BLOQUE IF / FOR                                           */
/* ---------------------------------------------------------- */

bloque_control:
    IF PAA condicion PAC
        {
            /* Guardamos el inicio del cuerpo del IF */
            inicioIf = polaca_index;
        }
      bloque_general
      {
        /* parcheamos todos los saltos TRUE al inicio del IF */
        while (!emptyTrue()) {
            int pos = popTrue();
            if (pos >= 0) {
                char buf[16];
                sprintf(buf, "%d", inicioIf);
                free(polaca[pos]);
                polaca[pos] = strdup(buf);
            }
        }

        /* parcheamos todos los saltos FALSE al final del IF */
        while (!emptyFalse()) {
            int pos = popFalse();
            if (pos >= 0) {
                char buf[16];
                sprintf(buf, "%d", polaca_index);
                free(polaca[pos]);
                polaca[pos] = strdup(buf);
            }
        }

        inicioIf = -1;
      }
  | FOR PAA asignacion PYC
    {
        /* asignacion ya generó la inicialización en polaca */
        /* Guardamos inicioCondicion como la posición actual (donde debe evaluarse) */
        int inicioCond = polaca_index;
        /* No conocemos todavía saltoCond (se crea en condicion), lo ponemos -1 temporal */
        pushFor(inicioCond, -1);
    }
    condicion PYC
    {
        /* La acción en condicion debe haber generado:
           ... comparador ... JGE 0  y ademas haber hecho pushFalse(polaca_index - 1)
           Recuperamos ese placeholder (posición del JGE) y lo guardamos en la pila For */
        int posFalse = popFalse(); /* obtiene el index del placeholder -> polaca_index - 1 de la condicion */
        if (posFalse < 0) posFalse = -1;
        /* guardamos posFalse como saltoCondicion en el for-top */
        if (tope_pila_for >= 0) pilaFor[tope_pila_for].saltoCondicion = posFalse;
    }
    incremento PAC
    {
        /* incremento ya fue *bufferizado* por la regla incremento si estabamos en un for */
        /* nada que hacer: los tokens estan en pilaFor[tope_pila_for].incrTokens */
    }
    bloque_general
    {
        /* Al finalizar el cuerpo: */
        ForControl f = popFor();

        /* 1) Emitir tokens del incremento (guardados) */
        for_emit_incr_tokens(&f);

        /* 2) Saltar de vuelta a la condición */
        agregarPolaca("JMP");
        char buf[16];
        sprintf(buf, "%d", f.inicioCondicion);
        agregarPolaca(buf);

        /* 3) Parchear el JGE (salto si condición falsa) para que apunte al final del for */
        if (f.saltoCondicion >= 0) {
            sprintf(buf, "%d", polaca_index);
            free(polaca[f.saltoCondicion]);
            polaca[f.saltoCondicion] = strdup(buf);
        }
    }
  ;

/* ---------------------------------------------------------- */
/*  BLOQUE GENERAL                                            */
/* ---------------------------------------------------------- */

bloque_general:
      LLA contenido_bloque LLC
    | LLA LLC
    ;

contenido_bloque:
      declaraciones lista_de_sentencias_simple
    | declaraciones
    | lista_de_sentencias_simple
    ;



/* ---------------------------------------------------------- */
/*  LISTA DE SENTENCIAS SIMPLES                               */
/* ---------------------------------------------------------- */

lista_de_sentencias_simple:
      sentencia_simple lista_de_sentencias_simple 
    | sentencia_simple
    ;  

/* ---------------------------------------------------------- */
/*  SENTENCIAS SIMPLES                                        */
/* ---------------------------------------------------------- */

sentencia_simple:
      FUNC ID PAA PAC PYC
    | PRINT PAA PAC PYC {printf("Print simple\n");}
    | PRINT PAA expresion PAC PYC {
          printf("PRINT encontrado - argumento: %s\n", $3);
          agregarPolaca("print");
      }
    | expresion PYC
    | asignacion PYC
    | incremento PYC
    ;

/* ---------------------------------------------------------- */
/*  INCREMENTO                                                */
/* ---------------------------------------------------------- */ 

incremento:
      ID MAS1
      {
          if (tope_pila_for >= 0) {
              /* estamos dentro de un for: bufferizamos el incremento */
              ForControl *f = &pilaFor[tope_pila_for];
              /* Queremos el mismo código que generarías si lo emitirías:
                 ID 1 + ID =   (por ejemplo para a++)
                 Guardamos cada token en el buffer del for. */
              for_append_incr_token(f, $1);        /* ID */
              for_append_incr_token(f, "1");
              for_append_incr_token(f, "+");
              for_append_incr_token(f, $1);
              for_append_incr_token(f, "=");
          } else {
              /* fuera de for: emitir inmediatamente (comportamiento actual) */
              agregarPolacaID($1);
              agregarPolaca("1");
              agregarPolaca("+");
              agregarPolacaID($1);
              agregarPolaca("=");
          }
      }
    ;
/* ---------------------------------------------------------- */
/*  DECLARACION                                               */
/* ---------------------------------------------------------- */   
	
declaraciones:
      INT declaracion PYC declaraciones
	| INT declaracion PYC
    ;
	
declaracion: 
	 ID { if (!tablaInicializada) {
                initSymbolTable(&table, 50);
                tablaInicializada = true;
            }addSymbol(&table, $1, alcanceActual);}
    | declaracion COM ID {addSymbol(&table, $3, alcanceActual);}
    | asignacion
    | /*vacio */
    ;

/* ---------------------------------------------------------- */
/*  ASIGNACION                                                */
/* ---------------------------------------------------------- */   
	
asignacion:
      ID ASIG expresion
      {if (!tablaInicializada) {
              initSymbolTable(&table, 50);
              tablaInicializada = true;
          }
           /* Se comenta ya que no debe actualizar valores dinamicos.   Sino pisa el valor.
              if (isdigit($3[0]) || (($3[0] == '-' || $3[0] == '+') && isdigit($3[1]))) {
              setSymbolValueFromString(&table, $1, $3);  // función nueva
          }*/

        printf("ASIGNACION:  %s =\n",  $1);
        agregarPolacaID($1);
        agregarPolaca("=");
        }
    ;

/* ---------------------------------------------------------- */
/*  CONDICIONES                                               */
/* ---------------------------------------------------------- */

condicion:
    /* comparación simple */
    expresion comparador expresion
    {
        strcpy(ultimoComparador, $2);
        agregarPolaca($2);
        /* salto si FALSO */
        const char *sal = saltoInverso($2);
        agregarPolaca(sal);
        char buf[16];
        sprintf(buf, "0");  /* placeholder */
        agregarPolaca(buf);
        pushFalse(polaca_index - 1); /* pendiente de parcheo */
    }
  /* A AND B */
  | condicion AND condicion
    {
        int posB = popFalse(); /* Falso de B */
        int posA = popFalse(); /* Falso de A */

        /* Si A es falsa, salta al final del IF (no evalúa B) */
        if (posA >= 0) pushFalse(posA);

        /* Si B es falsa, tambien salta al final del IF */
        if (posB >= 0) pushFalse(posB);
    }
  /* A OR B */
  | condicion OR condicion
    {
        int posB = popFalse(); /* falso de B */
        int posA = popFalse(); /* falso de A */

        /* Si A es verdadera, salta directo al cuerpo del IF */
        if (posA >= 0) {
            const char* sal = saltoDirecto(ultimoComparador);
            free(polaca[posA - 1]);
            polaca[posA - 1] = strdup(sal);

            /* Placeholder numerico que se parcheara al inicio del IF */
            char buf[16];
            sprintf(buf, "0");
            free(polaca[posA]);
            polaca[posA] = strdup(buf);

            pushTrue(posA);
        }

        /* Si B es falsa, se parchea al final del IF */
        if (posB >= 0) pushFalse(posB);
    }
;

comparador:
      IGU    { $$ = "=="; }
    | DIS    { $$ = "!=";}
    | MA     { $$ = ">"; }
    | MAIGU  { $$ = ">=";}
    | ME     { $$ = "<"; }
    | MEIGU  { $$ = "<=";}
    ;


/* ---------------------------------------------------------- */
/*  GRAMATICA DE EXPRESIONES ARITMETICAS                      */
/* ---------------------------------------------------------- */

expresion:
      expresion ADI termino { printf("EXP + \n"); agregarPolaca("+"); }
    | expresion RES termino { printf("EXP - \n"); agregarPolaca("-");}
    | termino
    ;

termino:
      termino MUL factor  {printf("TER *\n"); agregarPolaca("*");}
    | termino DIV factor { printf("TER /\n"); agregarPolaca("/");}
    | factor
    ;

factor:
    PAA expresion PAC { $$ = $2; }
    | ID { 
        printf("FACTOR %s \n", $1); 
        agregarPolacaID($1);
        }
    | CTEINT { 
        printf("CONSTANTE %d\n", $1);
        char buf[32];
        sprintf(buf, "%d", $1);
        agregarPolaca(buf); 
        
         char buffer[32];
          sprintf(buffer, "%d", $1);
          $$ = strdup(buffer);

        }
    ; 
%%