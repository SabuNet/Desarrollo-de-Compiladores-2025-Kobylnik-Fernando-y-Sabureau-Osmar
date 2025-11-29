/* A Bison parser, made by GNU Bison 3.7.1.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2020 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "3.7.1"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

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

#line 267 "parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif


/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 308,                 /* "invalid token"  */
    BEGIN = 260,                   /* BEGIN  */
    END = 261,                     /* END  */
    IF = 262,                      /* IF  */
    FOR = 263,                     /* FOR  */
    INT = 264,                     /* INT  */
    PRINT = 265,                   /* PRINT  */
    FUNC = 266,                    /* FUNC  */
    ID = 270,                      /* ID  */
    CTEINT = 271,                  /* CTEINT  */
    PAA = 280,                     /* PAA  */
    PAC = 281,                     /* PAC  */
    LLA = 282,                     /* LLA  */
    LLC = 283,                     /* LLC  */
    COM = 286,                     /* COM  */
    PYC = 287,                     /* PYC  */
    ADI = 290,                     /* ADI  */
    RES = 291,                     /* RES  */
    DIV = 292,                     /* DIV  */
    MUL = 293,                     /* MUL  */
    ASIG = 294,                    /* ASIG  */
    MAS1 = 295,                    /* MAS1  */
    MEN1 = 296,                    /* MEN1  */
    IGU = 300,                     /* IGU  */
    MA = 301,                      /* MA  */
    MAIGU = 302,                   /* MAIGU  */
    ME = 303,                      /* ME  */
    MEIGU = 304,                   /* MEIGU  */
    DIS = 305,                     /* DIS  */
    AND = 306,                     /* AND  */
    OR = 307                       /* OR  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 198 "parser.y"

    int intval;
    char *id;
    char* op;
    char* str_val;

#line 353 "parser.tab.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;

int yyparse (void);


/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_BEGIN = 3,                      /* BEGIN  */
  YYSYMBOL_END = 4,                        /* END  */
  YYSYMBOL_IF = 5,                         /* IF  */
  YYSYMBOL_FOR = 6,                        /* FOR  */
  YYSYMBOL_INT = 7,                        /* INT  */
  YYSYMBOL_PRINT = 8,                      /* PRINT  */
  YYSYMBOL_FUNC = 9,                       /* FUNC  */
  YYSYMBOL_ID = 10,                        /* ID  */
  YYSYMBOL_CTEINT = 11,                    /* CTEINT  */
  YYSYMBOL_PAA = 12,                       /* PAA  */
  YYSYMBOL_PAC = 13,                       /* PAC  */
  YYSYMBOL_LLA = 14,                       /* LLA  */
  YYSYMBOL_LLC = 15,                       /* LLC  */
  YYSYMBOL_COM = 16,                       /* COM  */
  YYSYMBOL_PYC = 17,                       /* PYC  */
  YYSYMBOL_ADI = 18,                       /* ADI  */
  YYSYMBOL_RES = 19,                       /* RES  */
  YYSYMBOL_DIV = 20,                       /* DIV  */
  YYSYMBOL_MUL = 21,                       /* MUL  */
  YYSYMBOL_ASIG = 22,                      /* ASIG  */
  YYSYMBOL_MAS1 = 23,                      /* MAS1  */
  YYSYMBOL_MEN1 = 24,                      /* MEN1  */
  YYSYMBOL_IGU = 25,                       /* IGU  */
  YYSYMBOL_MA = 26,                        /* MA  */
  YYSYMBOL_MAIGU = 27,                     /* MAIGU  */
  YYSYMBOL_ME = 28,                        /* ME  */
  YYSYMBOL_MEIGU = 29,                     /* MEIGU  */
  YYSYMBOL_DIS = 30,                       /* DIS  */
  YYSYMBOL_AND = 31,                       /* AND  */
  YYSYMBOL_OR = 32,                        /* OR  */
  YYSYMBOL_YYACCEPT = 33,                  /* $accept  */
  YYSYMBOL_programa = 34,                  /* programa  */
  YYSYMBOL_35_1 = 35,                      /* $@1  */
  YYSYMBOL_sentencias = 36,                /* sentencias  */
  YYSYMBOL_sentencia = 37,                 /* sentencia  */
  YYSYMBOL_bloque_control = 38,            /* bloque_control  */
  YYSYMBOL_39_2 = 39,                      /* $@2  */
  YYSYMBOL_40_3 = 40,                      /* $@3  */
  YYSYMBOL_41_4 = 41,                      /* $@4  */
  YYSYMBOL_42_5 = 42,                      /* $@5  */
  YYSYMBOL_bloque_general = 43,            /* bloque_general  */
  YYSYMBOL_contenido_bloque = 44,          /* contenido_bloque  */
  YYSYMBOL_lista_de_sentencias_simple = 45, /* lista_de_sentencias_simple  */
  YYSYMBOL_sentencia_simple = 46,          /* sentencia_simple  */
  YYSYMBOL_incremento = 47,                /* incremento  */
  YYSYMBOL_declaraciones = 48,             /* declaraciones  */
  YYSYMBOL_declaracion = 49,               /* declaracion  */
  YYSYMBOL_asignacion = 50,                /* asignacion  */
  YYSYMBOL_condicion = 51,                 /* condicion  */
  YYSYMBOL_comparador = 52,                /* comparador  */
  YYSYMBOL_expresion = 53,                 /* expresion  */
  YYSYMBOL_termino = 54,                   /* termino  */
  YYSYMBOL_factor = 55                     /* factor  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(E) ((void) (E))
#else
# define YYUSE(E) /* empty */
#endif

#if defined __GNUC__ && ! defined __ICC && 407 <= __GNUC__ * 100 + __GNUC_MINOR__
/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                            \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  5
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   113

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  33
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  23
/* YYNRULES -- Number of rules.  */
#define YYNRULES  53
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  100

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   308


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     2,     2,
       3,     4,     5,     6,     7,     8,     9,     2,     2,     2,
      10,    11,     2,     2,     2,     2,     2,     2,     2,     2,
      12,    13,    14,    15,     2,     2,    16,    17,     2,     2,
      18,    19,    20,    21,    22,    23,    24,     2,     2,     2,
      25,    26,    27,    28,    29,    30,    31,    32,     2
};

#if YYDEBUG
  /* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   258,   258,   258,   266,   276,   277,   281,   282,   291,
     290,   322,   330,   340,   321,   372,   373,   377,   378,   379,
     389,   390,   398,   399,   400,   404,   405,   406,   414,   442,
     443,   447,   451,   452,   453,   461,   483,   496,   508,   534,
     535,   536,   537,   538,   539,   548,   549,   550,   554,   555,
     556,   560,   561,   565
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "BEGIN", "END", "IF",
  "FOR", "INT", "PRINT", "FUNC", "ID", "CTEINT", "PAA", "PAC", "LLA",
  "LLC", "COM", "PYC", "ADI", "RES", "DIV", "MUL", "ASIG", "MAS1", "MEN1",
  "IGU", "MA", "MAIGU", "ME", "MEIGU", "DIS", "AND", "OR", "$accept",
  "programa", "$@1", "sentencias", "sentencia", "bloque_control", "$@2",
  "$@3", "$@4", "$@5", "bloque_general", "contenido_bloque",
  "lista_de_sentencias_simple", "sentencia_simple", "incremento",
  "declaraciones", "declaracion", "asignacion", "condicion", "comparador",
  "expresion", "termino", "factor", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#ifdef YYPRINT
/* YYTOKNUM[NUM] -- (External) token number corresponding to the
   (internal) symbol number NUM (which must be that of a token).  */
static const yytype_int16 yytoknum[] =
{
       0,   256,   308,   260,   261,   262,   263,   264,   265,   266,
     270,   271,   280,   281,   282,   283,   286,   287,   290,   291,
     292,   293,   294,   295,   296,   300,   301,   302,   303,   304,
     305,   306,   307
};
#endif

#define YYPACT_NINF (-57)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

  /* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
     STATE-NUM.  */
static const yytype_int8 yypact[] =
{
      11,    12,    20,   -57,    19,   -57,    49,    55,    29,    -8,
     -57,    65,    73,    76,    79,   -11,   -57,    18,    86,    55,
     -57,   -57,    74,    75,    61,    17,   -57,    18,    83,    19,
      18,    84,    63,    85,   -57,   -57,    37,   -57,   -57,   -57,
     -57,   -57,    18,    18,    18,    18,    30,   -57,   -57,   -10,
       6,    29,    78,    81,    39,    87,   -57,    17,    17,   -57,
     -57,   -57,    18,    18,   -57,   -57,   -57,   -57,   -57,   -57,
      18,   -57,   -57,    82,    88,    89,   -57,    70,    30,    18,
     -57,   -57,    32,   -57,   -13,   -57,    91,   -57,    60,    60,
     -57,   -57,   -57,   -57,    92,    90,    94,   -57,    89,   -57
};

  /* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
     Performed when YYTABLE does not specify something else to do.  Zero
     means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     2,     0,     4,     0,     1,    34,     0,    31,     0,
      33,     0,     0,     0,     0,    52,    53,     0,     0,     6,
       7,     8,     0,     0,     0,    47,    50,     0,     0,    30,
       0,     0,     0,     0,    28,    52,     0,     3,     5,    27,
      26,    25,     0,     0,     0,     0,    35,    32,    29,     0,
       0,     0,     0,     0,     0,     0,    51,    45,    46,    49,
      48,     9,     0,     0,    39,    41,    42,    43,    44,    40,
       0,    11,    23,     0,     0,     0,    37,    38,    36,     0,
      24,    22,     0,    10,     0,    16,     0,    19,    21,    18,
      12,    15,    20,    17,     0,     0,     0,    13,     0,    14
};

  /* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -57,   -57,   -57,    77,   -57,   -57,   -57,   -57,   -57,   -57,
      10,   -57,    -7,    -2,    15,   -28,   -57,    -4,   -56,   -57,
     -17,    41,    42
};

  /* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
      -1,     2,     4,    18,    19,    20,    75,    79,    94,    98,
      83,    86,    87,    88,    22,     7,     9,    23,    49,    70,
      24,    25,    26
};

  /* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
     positive, shift that token.  If negative, reduce the rule whose
     number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      36,    48,    10,    61,    90,    21,    76,    77,    28,    29,
      46,    27,    34,    50,     1,    54,     3,    21,    62,    63,
       5,    62,    63,    84,    42,    43,     6,    52,    35,    16,
      17,    64,    65,    66,    67,    68,    69,    44,    45,     6,
      13,    14,    15,    16,    17,    50,    50,    85,    42,    43,
      56,    27,    73,    78,    89,    42,    43,    42,    43,     8,
      11,    12,    50,    13,    14,    15,    16,    17,    13,    14,
      15,    16,    17,    35,    16,    17,    53,    30,    41,    42,
      43,    92,    93,    57,    58,    31,    59,    60,    32,    33,
      37,    39,    40,    47,    51,    71,    38,    55,    72,    80,
      74,    62,    95,    82,     0,    81,    91,    97,    99,    96,
       0,     0,     0,    34
};

static const yytype_int8 yycheck[] =
{
      17,    29,     6,    13,    17,     7,    62,    63,    16,    17,
      27,    22,    23,    30,     3,    32,     4,    19,    31,    32,
       0,    31,    32,    79,    18,    19,     7,    31,    10,    11,
      12,    25,    26,    27,    28,    29,    30,    20,    21,     7,
       8,     9,    10,    11,    12,    62,    63,    15,    18,    19,
      13,    22,    13,    70,    82,    18,    19,    18,    19,    10,
       5,     6,    79,     8,     9,    10,    11,    12,     8,     9,
      10,    11,    12,    10,    11,    12,    13,    12,    17,    18,
      19,    88,    89,    42,    43,    12,    44,    45,    12,    10,
       4,    17,    17,    10,    10,    17,    19,    12,    17,    17,
      13,    31,    10,    14,    -1,    17,    15,    13,    98,    94,
      -1,    -1,    -1,    23
};

  /* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
     symbol of state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,    34,     4,    35,     0,     7,    48,    10,    49,
      50,     5,     6,     8,     9,    10,    11,    12,    36,    37,
      38,    46,    47,    50,    53,    54,    55,    22,    16,    17,
      12,    12,    12,    10,    23,    10,    53,     4,    36,    17,
      17,    17,    18,    19,    20,    21,    53,    10,    48,    51,
      53,    10,    50,    13,    53,    12,    13,    54,    54,    55,
      55,    13,    31,    32,    25,    26,    27,    28,    29,    30,
      52,    17,    17,    13,    13,    39,    51,    51,    53,    40,
      17,    17,    14,    43,    51,    15,    44,    45,    46,    48,
      17,    15,    45,    45,    41,    10,    47,    13,    42,    43
};

  /* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_int8 yyr1[] =
{
       0,    33,    35,    34,    34,    36,    36,    37,    37,    39,
      38,    40,    41,    42,    38,    43,    43,    44,    44,    44,
      45,    45,    46,    46,    46,    46,    46,    46,    47,    48,
      48,    49,    49,    49,    49,    50,    51,    51,    51,    52,
      52,    52,    52,    52,    52,    53,    53,    53,    54,    54,
      54,    55,    55,    55
};

  /* YYR2[YYN] -- Number of symbols on the right hand side of rule YYN.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     5,     2,     2,     1,     1,     1,     0,
       6,     0,     0,     0,    12,     3,     2,     2,     1,     1,
       2,     1,     5,     4,     5,     2,     2,     2,     2,     4,
       3,     1,     3,     1,     0,     3,     3,     3,     3,     1,
       1,     1,     1,     1,     1,     3,     3,     1,     3,     3,
       1,     3,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)

/* This macro is provided for backward compatibility. */
# ifndef YY_LOCATION_PRINT
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YYUSE (yyoutput);
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yykind < YYNTOKENS)
    YYPRINT (yyo, yytoknum[yykind], *yyvaluep);
# endif
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YYUSE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YYUSE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YYUSE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    goto yyexhaustedlab;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          goto yyexhaustedlab;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */

  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* $@1: %empty  */
#line 258 "parser.y"
            {
            if (!tablaInicializada) {
                initSymbolTable(&table, 50);
                tablaInicializada = true;
            }
        }
#line 1454 "parser.tab.c"
    break;

  case 3: /* programa: BEGIN $@1 declaraciones sentencias END  */
#line 264 "parser.y"
        { printf("Programa valido.\n");
            imprimirPolaca(); }
#line 1461 "parser.tab.c"
    break;

  case 9: /* $@2: %empty  */
#line 291 "parser.y"
        {
            /* Guardamos el inicio del cuerpo del IF */
            inicioIf = polaca_index;
        }
#line 1470 "parser.tab.c"
    break;

  case 10: /* bloque_control: IF PAA condicion PAC $@2 bloque_general  */
#line 296 "parser.y"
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
#line 1500 "parser.tab.c"
    break;

  case 11: /* $@3: %empty  */
#line 322 "parser.y"
    {
        /* asignacion ya generó la inicialización en polaca */
        /* Guardamos inicioCondicion como la posición actual (donde debe evaluarse) */
        int inicioCond = polaca_index;
        /* No conocemos todavía saltoCond (se crea en condicion), lo ponemos -1 temporal */
        pushFor(inicioCond, -1);
    }
#line 1512 "parser.tab.c"
    break;

  case 12: /* $@4: %empty  */
#line 330 "parser.y"
    {
        /* La acción en condicion debe haber generado:
           ... comparador ... JGE 0  y ademas haber hecho pushFalse(polaca_index - 1)
           Recuperamos ese placeholder (posición del JGE) y lo guardamos en la pila For */
        int posFalse = popFalse(); /* obtiene el index del placeholder -> polaca_index - 1 de la condicion */
        if (posFalse < 0) posFalse = -1;
        /* guardamos posFalse como saltoCondicion en el for-top */
        if (tope_pila_for >= 0) pilaFor[tope_pila_for].saltoCondicion = posFalse;
    }
#line 1526 "parser.tab.c"
    break;

  case 13: /* $@5: %empty  */
#line 340 "parser.y"
    {
        /* incremento ya fue *bufferizado* por la regla incremento si estabamos en un for */
        /* nada que hacer: los tokens estan en pilaFor[tope_pila_for].incrTokens */
    }
#line 1535 "parser.tab.c"
    break;

  case 14: /* bloque_control: FOR PAA asignacion PYC $@3 condicion PYC $@4 incremento PAC $@5 bloque_general  */
#line 345 "parser.y"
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
#line 1560 "parser.tab.c"
    break;

  case 23: /* sentencia_simple: PRINT PAA PAC PYC  */
#line 399 "parser.y"
                        {printf("Print simple\n");}
#line 1566 "parser.tab.c"
    break;

  case 24: /* sentencia_simple: PRINT PAA expresion PAC PYC  */
#line 400 "parser.y"
                                  {
          printf("PRINT encontrado - argumento: %s\n", (yyvsp[-2].id));
          agregarPolaca("print");
      }
#line 1575 "parser.tab.c"
    break;

  case 28: /* incremento: ID MAS1  */
#line 415 "parser.y"
      {
          if (tope_pila_for >= 0) {
              /* estamos dentro de un for: bufferizamos el incremento */
              ForControl *f = &pilaFor[tope_pila_for];
              /* Queremos el mismo código que generarías si lo emitirías:
                 ID 1 + ID =   (por ejemplo para a++)
                 Guardamos cada token en el buffer del for. */
              for_append_incr_token(f, (yyvsp[-1].id));        /* ID */
              for_append_incr_token(f, "1");
              for_append_incr_token(f, "+");
              for_append_incr_token(f, (yyvsp[-1].id));
              for_append_incr_token(f, "=");
          } else {
              /* fuera de for: emitir inmediatamente (comportamiento actual) */
              agregarPolacaID((yyvsp[-1].id));
              agregarPolaca("1");
              agregarPolaca("+");
              agregarPolacaID((yyvsp[-1].id));
              agregarPolaca("=");
          }
      }
#line 1601 "parser.tab.c"
    break;

  case 31: /* declaracion: ID  */
#line 447 "parser.y"
            { if (!tablaInicializada) {
                initSymbolTable(&table, 50);
                tablaInicializada = true;
            }addSymbol(&table, (yyvsp[0].id), alcanceActual);}
#line 1610 "parser.tab.c"
    break;

  case 32: /* declaracion: declaracion COM ID  */
#line 451 "parser.y"
                         {addSymbol(&table, (yyvsp[0].id), alcanceActual);}
#line 1616 "parser.tab.c"
    break;

  case 35: /* asignacion: ID ASIG expresion  */
#line 462 "parser.y"
      {if (!tablaInicializada) {
              initSymbolTable(&table, 50);
              tablaInicializada = true;
          }
           /* Se comenta ya que no debe actualizar valores dinamicos.   Sino pisa el valor.
              if (isdigit($3[0]) || (($3[0] == '-' || $3[0] == '+') && isdigit($3[1]))) {
              setSymbolValueFromString(&table, $1, $3);  // función nueva
          }*/

        printf("ASIGNACION:  %s =\n",  (yyvsp[-2].id));
        agregarPolacaID((yyvsp[-2].id));
        agregarPolaca("=");
        }
#line 1634 "parser.tab.c"
    break;

  case 36: /* condicion: expresion comparador expresion  */
#line 484 "parser.y"
    {
        strcpy(ultimoComparador, (yyvsp[-1].op));
        agregarPolaca((yyvsp[-1].op));
        /* salto si FALSO */
        const char *sal = saltoInverso((yyvsp[-1].op));
        agregarPolaca(sal);
        char buf[16];
        sprintf(buf, "0");  /* placeholder */
        agregarPolaca(buf);
        pushFalse(polaca_index - 1); /* pendiente de parcheo */
    }
#line 1650 "parser.tab.c"
    break;

  case 37: /* condicion: condicion AND condicion  */
#line 497 "parser.y"
    {
        int posB = popFalse(); /* Falso de B */
        int posA = popFalse(); /* Falso de A */

        /* Si A es falsa, salta al final del IF (no evalúa B) */
        if (posA >= 0) pushFalse(posA);

        /* Si B es falsa, tambien salta al final del IF */
        if (posB >= 0) pushFalse(posB);
    }
#line 1665 "parser.tab.c"
    break;

  case 38: /* condicion: condicion OR condicion  */
#line 509 "parser.y"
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
#line 1692 "parser.tab.c"
    break;

  case 39: /* comparador: IGU  */
#line 534 "parser.y"
             { (yyval.op) = "=="; }
#line 1698 "parser.tab.c"
    break;

  case 40: /* comparador: DIS  */
#line 535 "parser.y"
             { (yyval.op) = "!=";}
#line 1704 "parser.tab.c"
    break;

  case 41: /* comparador: MA  */
#line 536 "parser.y"
             { (yyval.op) = ">"; }
#line 1710 "parser.tab.c"
    break;

  case 42: /* comparador: MAIGU  */
#line 537 "parser.y"
             { (yyval.op) = ">=";}
#line 1716 "parser.tab.c"
    break;

  case 43: /* comparador: ME  */
#line 538 "parser.y"
             { (yyval.op) = "<"; }
#line 1722 "parser.tab.c"
    break;

  case 44: /* comparador: MEIGU  */
#line 539 "parser.y"
             { (yyval.op) = "<=";}
#line 1728 "parser.tab.c"
    break;

  case 45: /* expresion: expresion ADI termino  */
#line 548 "parser.y"
                            { printf("EXP + \n"); agregarPolaca("+"); }
#line 1734 "parser.tab.c"
    break;

  case 46: /* expresion: expresion RES termino  */
#line 549 "parser.y"
                            { printf("EXP - \n"); agregarPolaca("-");}
#line 1740 "parser.tab.c"
    break;

  case 48: /* termino: termino MUL factor  */
#line 554 "parser.y"
                          {printf("TER *\n"); agregarPolaca("*");}
#line 1746 "parser.tab.c"
    break;

  case 49: /* termino: termino DIV factor  */
#line 555 "parser.y"
                         { printf("TER /\n"); agregarPolaca("/");}
#line 1752 "parser.tab.c"
    break;

  case 51: /* factor: PAA expresion PAC  */
#line 560 "parser.y"
                      { (yyval.id) = (yyvsp[-1].id); }
#line 1758 "parser.tab.c"
    break;

  case 52: /* factor: ID  */
#line 561 "parser.y"
         { 
        printf("FACTOR %s \n", (yyvsp[0].id)); 
        agregarPolacaID((yyvsp[0].id));
        }
#line 1767 "parser.tab.c"
    break;

  case 53: /* factor: CTEINT  */
#line 565 "parser.y"
             { 
        printf("CONSTANTE %d\n", (yyvsp[0].intval));
        char buf[32];
        sprintf(buf, "%d", (yyvsp[0].intval));
        agregarPolaca(buf); 
        
         char buffer[32];
          sprintf(buffer, "%d", (yyvsp[0].intval));
          (yyval.id) = strdup(buffer);

        }
#line 1783 "parser.tab.c"
    break;


#line 1787 "parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;


#if !defined yyoverflow
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturn;
#endif


/*-------------------------------------------------------.
| yyreturn -- parsing is finished, clean up and return.  |
`-------------------------------------------------------*/
yyreturn:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 577 "parser.y"
