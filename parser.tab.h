/* A Bison parser, made by GNU Bison 3.7.1.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_TAB_H_INCLUDED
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
#line 180 "parser.y"

    int intval;
    char *id;
    char* op;
    char* str_val;

#line 103 "parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;

int yyparse (void);

#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
