/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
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
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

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

#ifndef YY_YY_PARSER_TAB_HPP_INCLUDED
# define YY_YY_PARSER_TAB_HPP_INCLUDED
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
    YYUNDEF = 257,                 /* "invalid token"  */
    IDENTIFIER = 258,              /* IDENTIFIER  */
    STRING = 259,                  /* STRING  */
    COMMENT = 260,                 /* COMMENT  */
    BLOCK_COMMENT = 261,           /* BLOCK_COMMENT  */
    SINGLE_LINE_COMMENT = 262,     /* SINGLE_LINE_COMMENT  */
    KEYWORD = 263,                 /* KEYWORD  */
    OPERATOR = 264,                /* OPERATOR  */
    PUNCT_MARK = 265,              /* PUNCT_MARK  */
    NESTED_COMMENT = 266,          /* NESTED_COMMENT  */
    UNKNOWN = 267,                 /* UNKNOWN  */
    INTEGER = 268,                 /* INTEGER  */
    FLOAT = 269,                   /* FLOAT  */
    IF = 270,                      /* IF  */
    ELSE = 271,                    /* ELSE  */
    WHILE = 272,                   /* WHILE  */
    FOR = 273,                     /* FOR  */
    FUNCTION = 274,                /* FUNCTION  */
    RETURN = 275,                  /* RETURN  */
    BREAK = 276,                   /* BREAK  */
    CONTINUE = 277,                /* CONTINUE  */
    AND = 278,                     /* AND  */
    NOT = 279,                     /* NOT  */
    OR = 280,                      /* OR  */
    LOCAL = 281,                   /* LOCAL  */
    TRUE = 282,                    /* TRUE  */
    FALSE = 283,                   /* FALSE  */
    NIL = 284,                     /* NIL  */
    ASSIGN = 285,                  /* ASSIGN  */
    PLUS = 286,                    /* PLUS  */
    MINUS = 287,                   /* MINUS  */
    MULTI = 288,                   /* MULTI  */
    DIV = 289,                     /* DIV  */
    MOD = 290,                     /* MOD  */
    EQUAL = 291,                   /* EQUAL  */
    NEQUAL = 292,                  /* NEQUAL  */
    INC = 293,                     /* INC  */
    DEC = 294,                     /* DEC  */
    GT = 295,                      /* GT  */
    LT = 296,                      /* LT  */
    GTE = 297,                     /* GTE  */
    LTE = 298,                     /* LTE  */
    LAB = 299,                     /* LAB  */
    RAB = 300,                     /* RAB  */
    LB = 301,                      /* LB  */
    RB = 302,                      /* RB  */
    LP = 303,                      /* LP  */
    RP = 304,                      /* RP  */
    SEMI = 305,                    /* SEMI  */
    COMMA = 306,                   /* COMMA  */
    COLON = 307,                   /* COLON  */
    NS = 308,                      /* NS  */
    DOT = 309,                     /* DOT  */
    DD = 310,                      /* DD  */
    LOWER_THAN_ELSE = 311,         /* LOWER_THAN_ELSE  */
    UMINUS = 312                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 26 "parser.y"

    std::string* str;
    int intval;
    float floatval;
    struct Symbol* sym;
    struct expr* exprVal;

#line 129 "parser.tab.hpp"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_PARSER_TAB_HPP_INCLUDED  */
