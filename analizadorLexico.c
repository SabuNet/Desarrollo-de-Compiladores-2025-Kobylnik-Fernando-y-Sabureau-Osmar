#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "parser.tab.h" /* para los #define de los tokens */
#include "tablaSimbolos.h"

FILE *yyin; /* Bison lo usa como entrada */
// definimos maximos
#define MAX_STACK_SIZE 50
#define MAX_VECTOR_SIZE 32

// --- Variables para comunicación Léxico-Parser ---
int valor_numerico_temporal = 0;
char identificador_temporal[1000] = "";
extern YYSTYPE yylval; // Para comunicación con Bison

// acceso a funciones para probar
bool fArchivo = false;   // Funciona Correctamente
bool fEstado = false;    // Funciona Correctamente
bool fyylex = true;      // Funciona Correctamente.
bool fimprimirC = false; // Funciona Correctamente

char caracter;
char reversedVector[MAX_STACK_SIZE];
const char *INPUT_PATH = "archivos_correctos\\ejemplo1.txt";

int alcanceInicial = 0;
int alcanceActual = 0;
int alcanceContador = 1;
bool declaracion;

int matrizEstados[30][20] = {
    {1, 2, 3, 5, 6, 7, 10, 12, 14, 16, 18, 20, 22, 24, 25, 26, 27, 28, 29, 0},
    {1, 1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, 2, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, 8, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {8, 8, 8, 8, 9, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    {8, 8, 8, 8, 9, 0, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8},
    {30, 30, 30, 30, 30, 30, 30, 11, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {30, 30, 30, 30, 30, 30, 30, 13, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, 15, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, 17, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {30, 30, 30, 30, 30, 30, 30, 19, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 21, 30, 30, 30, 30, 30, 30, 30, 30},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 23, 30, 30, 30, 30, 30, 30, 30},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}};
// Falta entender esta matriz que por el momento no se utiliza.
char matrizTokens[30][20][10] = {
    {"E1", "E2", "E3", "E5", "E7", "E8", "E11", "E13", "E15", "E17", "E19", "E21", "E23", "E24", "E25", "E26", "E27", "E28", "E0"},
    {"E1", "E1", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>", "<ID>"},
    {"<CTEINT>", "E2", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>", "<CTEINT>"},
    {"<ADI>", "<ADI>", "E4", "<ADI>", "<ADI>", "<ADI>", "<ADI>", "<ADI>", "<ADI>", "<ADI>", "<ADI>", "<ADI>", "<ADI>", "<ADI>", "<ADI>", "<ADI>", "<ADI>", "<ADI>", "<ADI>"},
    {"<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>", "<MAS1>"},
    {"<RES>", "<RES>", "<RES>", "E6", "<RES>", "<RES>", "<RES>", "<RES>", "<RES>", "<RES>", "<RES>", "<RES>", "<RES>", "<RES>", "<RES>", "<RES>", "<RES>", "<RES>", "<RES>"},
    {"<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>", "<MEN1>"},
    {"<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>", "<MUL>"},
    {"<DIV>", "<DIV>", "<DIV>", "<DIV>", "E9", "<DIV>", "<DIV>", "<DIV>", "<DIV>", "<DIV>", "<DIV>", "<DIV>", "<DIV>", "<DIV>", "<DIV>", "<DIV>", "<DIV>", "<DIV>", "<DIV>"},
    {"<COMA>", "<COMA>", "<COMA>", "<COMA>", "E10", "<COMA>", "<COMA>", "<COMA>", "<COMA>", "<COMA>", "<COMA>", "<COMA>", "<COMA>", "<COMA>", "<COMA>", "<COMA>", "<COMA>", "<COMA>", "<COMA>"},
    {"E9", "E9", "E9", "E9", "E10", "E0", "E9", "E9", "E9", "E9", "E9", "E9", "E9", "E9", "E9", "E9", "E9", "E9", "E9"},
    {"ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "E12", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR"},
    {"<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>", "<ASIG>"},
    {"ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "E14", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR"},
    {"<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>", "<IGU>"},
    {"<MA>", "<MA>", "<MA>", "<MA>", "<MA>", "<MA>", "<MA>", "E16", "<MA>", "<MA>", "<MA>", "<MA>", "<MA>", "<MA>", "<MA>", "<MA>", "<MA>", "<MA>", "<MA>"},
    {"<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>", "<MAIGU>"},
    {"<ME>", "<ME>", "<ME>", "<ME>", "<ME>", "<ME>", "<ME>", "E18", "<ME>", "<ME>", "<ME>", "<ME>", "<ME>", "<ME>", "<ME>", "<ME>", "<ME>", "<ME>", "<ME>"},
    {"<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>", "<MEIGU>"},
    {"ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "E20", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR"},
    {"<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>", "<DIS>"},
    {"ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "E22", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR", "ERROR"},
    {"<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>", "<AND>"},
    {"<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>", "<PAA>"},
    {"<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>", "<PAC>"},
    {"<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>", "<LLA>"},
    {"<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>", "<LLC>"},
    {"<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>", "<COM>"},
    {"<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>", "<PYC>"}};

int matrizNTokens[30][20] = {
    {405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405},
    {405, 405, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270, 270},
    {271, 405, 271, 271, 271, 271, 271, 271, 271, 271, 271, 271, 271, 271, 271, 271, 271, 271, 271, 271},
    {290, 290, 405, 290, 290, 290, 290, 290, 290, 290, 290, 290, 290, 290, 290, 290, 290, 290, 290, 290},
    {295, 295, 295, 295, 295, 295, 295, 295, 295, 295, 295, 295, 295, 295, 295, 295, 295, 295, 295, 295},
    {291, 291, 291, 291, 291, 291, 291, 291, 291, 291, 291, 291, 291, 291, 291, 291, 291, 291, 291, 291},
    {293, 293, 293, 293, 293, 293, 293, 293, 293, 293, 293, 293, 293, 293, 293, 293, 293, 293, 293, 293},
    {292, 292, 292, 292, 405, 292, 292, 292, 292, 292, 292, 292, 292, 292, 292, 292, 292, 292, 292, 292},
    {405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405},
    {405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405, 405},
    {404, 404, 404, 404, 404, 404, 404, 405, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404},
    {294, 294, 294, 294, 294, 294, 294, 294, 294, 294, 294, 294, 294, 294, 294, 294, 294, 294, 294, 294},
    {404, 404, 404, 404, 404, 404, 404, 405, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404},
    {300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300},
    {301, 301, 301, 301, 301, 301, 301, 405, 301, 301, 301, 301, 301, 301, 301, 301, 301, 301, 301, 301},
    {302, 302, 302, 302, 302, 302, 302, 302, 302, 302, 302, 302, 302, 302, 302, 302, 302, 302, 302, 302},
    {303, 303, 303, 303, 303, 303, 303, 405, 303, 303, 303, 303, 303, 303, 303, 303, 303, 303, 303, 303},
    {304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304, 304},
    {404, 404, 404, 404, 404, 404, 404, 405, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404},
    {305, 305, 305, 305, 305, 305, 305, 305, 305, 305, 305, 305, 305, 305, 305, 305, 305, 305, 305, 305},
    {404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 405, 404, 404, 404, 404, 404, 404, 404, 404},
    {306, 306, 306, 306, 306, 306, 306, 306, 306, 306, 306, 306, 306, 306, 306, 306, 306, 306, 306, 306},
    {404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 404, 405, 404, 404, 404, 404, 404, 404, 404},
    {307, 307, 307, 307, 307, 307, 307, 307, 307, 307, 307, 307, 307, 307, 307, 307, 307, 307, 307, 307},
    {280, 280, 280, 280, 280, 280, 280, 280, 280, 280, 280, 280, 280, 280, 280, 280, 280, 280, 280, 280},
    {281, 281, 281, 281, 281, 281, 281, 281, 281, 281, 281, 281, 281, 281, 281, 281, 281, 281, 281, 281},
    {282, 282, 282, 282, 282, 282, 282, 282, 282, 282, 282, 282, 282, 282, 282, 282, 282, 282, 282, 282},
    {283, 283, 283, 283, 283, 283, 283, 283, 283, 283, 283, 283, 283, 283, 283, 283, 283, 283, 283, 283},
    {286, 286, 286, 286, 286, 286, 286, 286, 286, 286, 286, 286, 286, 286, 286, 286, 286, 286, 286, 286},
    {287, 287, 287, 287, 287, 287, 287, 287, 287, 287, 287, 287, 287, 287, 287, 287, 287, 287, 287, 287}};

// Estructura para un nodo de la pila
typedef struct NodeChar
{
    char data;
    struct NodeChar *next;
} NodeChar;

// Puntero global a la parte superior de la pila
NodeChar *top = NULL;

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

void imprimirCaracter()
{
    NodeChar *current = top;
    printf("Contenido de la pila: ");
    while (current != NULL)
    {
        printf("%c ", current->data);
        current = current->next;
    }
    printf("\n");
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

void add_string()
{
    // printf("Entramos add_string\n");
    if (top == NULL)
    {
        top = (NodeChar *)malloc(sizeof(NodeChar));
        if (top == NULL)
        {
            printf("Error: No se pudo asignar memoria.\n");
            exit(1);
        }
        top->data = caracter;
        top->next = NULL;
    }
    else
    {
        NodeChar *newNode = (NodeChar *)malloc(sizeof(NodeChar));
        if (newNode == NULL)
        {
            printf("Error: No se pudo asignar memoria.\n");
            exit(1);
        }
        newNode->data = caracter;
        newNode->next = top;
        top = newNode;
    }
    if (fimprimirC)
    {
        imprimirCaracter();
    }
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

void start_string()
{
    // printf("Entramos start_string\n");
    top = NULL;
    add_string();
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

void save_string()
{
    // printf("Entramos save_string\n");
    char vector[MAX_VECTOR_SIZE];
    int j = 0;
    NodeChar *current = top;

    // Llena el vector en orden inverso
    while (current != NULL && j < MAX_STACK_SIZE)
    {
        vector[j] = current->data;
        current = current->next;
        j++;
    }

    memset(reversedVector, '\0', sizeof(vector));
    for (int i = 0; i < j; i++)
    {
        reversedVector[i] = vector[j - i - 1];
    }

    // Verifica si el número de caracteres excede el tamaño máximo permitido (10)
    if (j > 10)
    {
        printf("Error: El identificador contiene mas de 10 caracteres.\n");
        printf("ID: ");
        for (int i = 0; i < MAX_STACK_SIZE; i++)
        {
            printf("%c", i < j ? reversedVector[i] : ' '); // Muestra ' ' para posiciones no válidas
        }
        printf("\n"); // Salto de linea luego de mostrar el id
        exit(1);      // Salida con código de error 1
    }
    strcpy(identificador_temporal, reversedVector);
    return;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

typedef struct NodeEnt
{
    char data;
    struct NodeEnt *next;
} NodeEnt;

// Puntero global a la parte superior de la pila
NodeEnt *topEnt = NULL;

void add_ent()
{
    // printf("Entramos add_ent\n");
    if (topEnt == NULL)
    {
        topEnt = (NodeEnt *)malloc(sizeof(NodeEnt));
        if (topEnt == NULL)
        {
            printf("Error: No se pudo asignar memoria.\n");
            exit(1);
        }
        topEnt->data = caracter;
        // printf("Guardando caracter: '%c' (%d)\n", caracter, caracter);
        topEnt->next = NULL;
    }
    else
    {
        NodeEnt *newNode = (NodeEnt *)malloc(sizeof(NodeEnt));
        if (newNode == NULL)
        {
            printf("Error: No se pudo asignar memoria.\n");
            exit(1);
        }
        newNode->data = caracter;
        newNode->next = topEnt;
        topEnt = newNode;
    }
    if (fimprimirC)
    {
        imprimirCaracter();
    }
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

void start_ent()
{
    // printf("Entramos start_ent\n");
    topEnt = NULL;
    add_ent();
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

void save_ent()
{
    // printf("Entramos save_ent\n");
    // char currentId[1000];
    char vector[MAX_VECTOR_SIZE];
    int j = 0;
    NodeEnt *current = topEnt;
    // Llena el vector en orden inverso
    while (current != NULL && j < MAX_VECTOR_SIZE)
    {
        vector[j] = current->data;
        current = current->next;
        j++;
    }
    memset(reversedVector, '\0', sizeof(vector));
    for (int i = 0; i < j; i++)
    {
        reversedVector[i] = vector[j - i - 1];
    }
    // Convertir reversedVector a un valor numérico
    // printf("Vector invertido: %s\n", reversedVector);
    unsigned long value = strtoul(reversedVector, NULL, 10);
    // actualizar el valor en la tabla de símbolos
    // strcpy(currentId, id_detectado);
    // setSymbolValue(&table, currentId, (int)value);  // <-- acá el id de la variable
    // table.symbols[table.size - 1].value = (int)value;
    // Verificar si el valor es mayor que 65,535
    valor_numerico_temporal = (int)value;
    if (value > 65535)
    {
        printf("Error: El valor %lu es mayor que el maximo permitido: 65535.\n", value);
        exit(1);
    }
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

void do_nothing()
{
    //	printf("Entramos do_nothing\n");
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

void ERROR()
{
    printf("Entramos ERROR\n");
    exit(1);
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

// Declaración de un tipo de dato para mapear nombres de funciones a punteros a funciones
typedef void (*FuncionPtr)();

FuncionPtr matrizFunciones[30][20] = {
    {start_string, start_ent, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {add_string, add_string, save_string, save_string, save_string, save_string, save_string, save_string, save_string, save_string, save_string, save_string, save_string, save_string, save_string, save_string, save_string, save_string, save_string, save_string},
    {save_ent, add_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent, save_ent},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, do_nothing, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, do_nothing, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, do_nothing, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, do_nothing, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, do_nothing, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR, ERROR},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing},
    {do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing, do_nothing}};

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

int getFuncion(int estado, int columna)
{
    matrizFunciones[estado][columna]();
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

char tomarCaracter(FILE *archivo)
{
    char caracter;
    if (fscanf(archivo, "%c", &caracter) == 1)
    {
        //		printf("%c\n", caracter);
        return caracter;
    }
    else
    {
        return EOF;
    }
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

int getEvent(char caracter)
{ // DEVUELVEN EL NUMERO DE COLUMNA, NO FILA
    if ((caracter == '\n') || (caracter == '\t') || (caracter == ' ') || (caracter == EOF))
    {
        return 19;
    }
    if ((caracter >= 'a' && caracter <= 'z') || (caracter >= 'A' && caracter <= 'Z'))
    {
        return 0;
    }
    if (caracter >= '0' && caracter <= '9')
    {
        return 1;
    }
    if (caracter == '+')
    {
        return 2;
    }
    if (caracter == '-')
    {
        return 3;
    }
    if (caracter == '*')
    {
        return 4;
    }
    if (caracter == '/')
    {
        return 5;
    }
    if (caracter == ':')
    {
        return 6;
    }
    if (caracter == '=')
    {
        return 7;
    }
    if (caracter == '>')
    {
        return 8;
    }
    if (caracter == '<')
    {
        return 9;
    }
    if (caracter == '!')
    {
        return 10;
    }
    if (caracter == '&')
    {
        return 11;
    }
    if (caracter == '|')
    {
        return 12;
    }
    if (caracter == '(')
    {
        return 13;
    }
    if (caracter == ')')
    {
        return 14;
    }
    if (caracter == '{')
    {
        return 15;
    }
    if (caracter == '}')
    {
        alcanceActual = alcanceInicial;
        return 16;
    }
    if (caracter == ',')
    {
        return 17;
    }
    if (caracter == ';')
    {
        return 18;
    }
    printf("Caracter no reconocido: %c\n", caracter);
    exit(1);
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

int buscarNumReservada()
{
    if (tablaInicializada == false)
    { // Inicializar la tabla de símbolos
        initSymbolTable(&table, 2);
        tablaInicializada = true;
    }
    if (strcmp(reversedVector, "begin") == 0)
    {
        return 260;
    }
    if (strcmp(reversedVector, "end") == 0)
    {
        return 261;
    }
    if (strcmp(reversedVector, "if") == 0)
    {
        alcanceActual = alcanceContador++; // Aumenta el alcance
        return 262;
    }
    if (strcmp(reversedVector, "for") == 0)
    {
        alcanceActual = alcanceContador++; // Aumenta el alcance
        return 263;
    }
    if (strcmp(reversedVector, "int") == 0)
    {
        declaracion = true;
        return 264;
    }
    if (strcmp(reversedVector, "print") == 0)
    {
        return 265;
    }
    if (strcmp(reversedVector, "func") == 0)
    {
        return 266;
    }
    /*if (declaracion == true ){
        addSymbol(&table, reversedVector, alcanceActual);//guardar en tabla de simbolos
        declaracion = false;
    }*/
    return 270;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

char *buscarLabReservada()
{
    if (tablaInicializada == false)
    { // Inicializar la tabla de símbolos
        initSymbolTable(&table, 2);
        tablaInicializada = true;
    }
    //	printf("%s",reversedVector);
    if (strcmp(reversedVector, "begin") == 0)
    {
        return "<BEGIN>";
    }
    if (strcmp(reversedVector, "end") == 0)
    {
        return "<END>";
    }
    if (strcmp(reversedVector, "if") == 0)
    {
        alcanceActual = alcanceContador++; // Aumenta el alcance
        return "<IF>";
    }
    if (strcmp(reversedVector, "for") == 0)
    {
        alcanceActual = alcanceContador++; // Aumenta el alcance
        return "<FOR>";
    }
    if (strcmp(reversedVector, "int") == 0)
    {
        declaracion = true;
        return "<INT>";
    }
    if (strcmp(reversedVector, "print") == 0)
    {
        return "<PRINT>";
    }
    if (strcmp(reversedVector, "func") == 0)
    {
        return "<FUNC>";
    }
    if (declaracion == true)
    {
        addSymbol(&table, reversedVector, alcanceActual); // guardar en tabla de simbolos
        declaracion = false;
    }
    return "<ID>";
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

int yylex_manual(FILE *archivo)
{
    fflush(stdout);
    char token[MAX_VECTOR_SIZE];
    char *ptoken;
    int nToken;
    int columna;
    int estadoActual = 0;
    int estadoFinal = -1;
    // printf("[LEXER] Iniciando lectura...\n");
    while (estadoActual != estadoFinal)
    {
        caracter = tomarCaracter(archivo);               // Lee y toma un caracter del archivo
        columna = getEvent(caracter);                    // Posiciona la columna segun el caracter
        getFuncion(estadoActual, columna);               // obtiene funcion de matriz
        nToken = (matrizNTokens[estadoActual][columna]); // obtiene token de la matriz con los codigos
        // strcpy(token, matrizTokens[estadoActual][columna]);	 //obtiene token de la matriz con los labels
        estadoActual = matrizEstados[estadoActual][columna]; // Cambia el estado actual
        // printf("Caracter: %c\n",caracter);				     //Muestra el Caracter tomado
        // printf("Estado Actual: %d\n",estadoActual);		     //Muestra el estadoActual
        // getchar();											 //Presionar un caracter para continuar
        // printf("[DEBUG] caracter leido: '%c' (ASCII %d)\n", caracter, caracter);
        // printf("Estado actual: %d\n", estadoActual);
        if (caracter == EOF)
        {
            estadoActual = estadoFinal; // Si es el fin del archivo salir
        }
        // Si el autómata llegó al estado final por leer un carácter de más
        if (estadoActual == estadoFinal && caracter != EOF)
        {
            // printf("[DEBUG] Llego a estado final, retrocediendo 1...\n");
            fseek(archivo, -1, SEEK_CUR); // retroceder para no perder el siguiente token
            break;
        }
    }

    if (nToken == 270)
    {
        int tokenPalabra = buscarNumReservada();
        if (tokenPalabra == 270)
        {
            yylval.id = strdup(identificador_temporal);
        }
        // printf("Estoy en el IF de nToken 270\n");
        // printf("[LEXER_IF270] nToken final antes de return: %d\n", tokenPalabra);
        return tokenPalabra;
    }
    else if (nToken == 271)
    { // CTEINT
        // ASIGNAR VALOR NUMÉRICO A yylval
        yylval.intval = valor_numerico_temporal;
        // printf("[LEXER] CTEINT: %d\n", valor_numerico_temporal);
    }
    /*
    if(0 == strcmp(token, "<ID>")){
        return buscarLabReservada();
    }*/
    // return strdup(token);
    if (feof(archivo))
    {
        // printf("[LEXER] EOF alcanzado (feof=%d)\n", feof(archivo));
        // fflush(stdout);
        return 0;
    }
    // printf("[LEXER] nToken final antes de return: %d\n", nToken);
    fflush(stdout);
    return nToken;
}
int yylex_manual(FILE *archivo); /* prototipo */

/* --- funcion que Bison espera */
int yylex(void)
{
    // printf("[LEXER] Wrapper yylex() llamado.\n");
    return yylex_manual(yyin);
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

char leerEstado()
{
    FILE *archivo;
    archivo = fopen(INPUT_PATH, "r");
    if (archivo == NULL)
    {
        printf("No se pudo abrir el archivo.\n");
        exit(1);
    }
    char caracter;
    while ((caracter = fgetc(archivo)) != EOF)
    {
        printf("%d\n", getEvent(caracter));
    }
    fclose(archivo);
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

int lecturaArchivo()
{
    // Abrir el archivo "lectura" para lectura
    FILE *archivo;
    archivo = fopen(INPUT_PATH, "r");
    // Verificar si el archivo se abrió correctamente
    if (archivo == NULL)
    {
        printf("No se pudo abrir el archivo.\n");
        return 1; // Salir con un código de error
    }
    // Leer y mostrar cada caracter uno debajo del otro
    char caracter;
    while ((caracter = fgetc(archivo)) != EOF)
    {
        switch (caracter)
        {
        case '\n':
            printf("NTR\n");
            break;
        case ' ':
            printf("SPC\n");
            break;
        case '\t':
            printf("TAB\n");
            break;
        default:
            printf("%c\n", caracter);
        }
    }
    if (fgetc(archivo) == EOF)
    {
        printf("EOF\n");
    }
    // Cerrar el archivo
    fclose(archivo);
    return 0; // Salir sin errores
}