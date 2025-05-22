
/* A Bison parser, made by GNU Bison 2.4.1.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C
   
      Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.
   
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

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.4.1"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Copy the first part of user declarations.  */

/* Line 189 of yacc.c  */
#line 1 "parser.y"

#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include "symTable.h"
#include "semantics.h"
#include "context_tracker.h"
#include "quads.h"

static std::vector<unsigned> offsetStack;
extern int yylineno;
extern char* yytext;
void yyerror(const char* msg);
extern int yylex(void);
extern int yyparse();
extern FILE* yyin;

// Global symbol table instance
ContextTracker contextTracker;
SymbolTable symbolTable(contextTracker);
struct expr *savedL;




/* Line 189 of yacc.c  */
#line 100 "parser.tab.cpp"

/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     IDENTIFIER = 258,
     STRING = 259,
     COMMENT = 260,
     BLOCK_COMMENT = 261,
     SINGLE_LINE_COMMENT = 262,
     KEYWORD = 263,
     OPERATOR = 264,
     PUNCT_MARK = 265,
     NESTED_COMMENT = 266,
     UNKNOWN = 267,
     INTEGER = 268,
     FLOAT = 269,
     IF = 270,
     ELSE = 271,
     WHILE = 272,
     FOR = 273,
     FUNCTION = 274,
     RETURN = 275,
     BREAK = 276,
     CONTINUE = 277,
     AND = 278,
     NOT = 279,
     OR = 280,
     LOCAL = 281,
     TRUE = 282,
     FALSE = 283,
     NIL = 284,
     ASSIGN = 285,
     PLUS = 286,
     MINUS = 287,
     MULTI = 288,
     DIV = 289,
     MOD = 290,
     EQUAL = 291,
     NEQUAL = 292,
     INC = 293,
     DEC = 294,
     GT = 295,
     LT = 296,
     GTE = 297,
     LTE = 298,
     LAB = 299,
     RAB = 300,
     LB = 301,
     RB = 302,
     LP = 303,
     RP = 304,
     SEMI = 305,
     COMMA = 306,
     COLON = 307,
     NS = 308,
     DOT = 309,
     DD = 310,
     LOWER_THAN_ELSE = 311,
     UMINUS = 312
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 214 of yacc.c  */
#line 27 "parser.y"

    std::string* str;
    int intval;
    float floatval;
    struct Symbol* sym;
    struct expr* exprVal;
    unsigned int quad;  
    struct ForPrefixInfo* forPrefixInfoVal;
    



/* Line 214 of yacc.c  */
#line 206 "parser.tab.cpp"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 218 "parser.tab.cpp"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int yyi)
#else
static int
YYID (yyi)
    int yyi;
#endif
{
  return yyi;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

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
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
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
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)				\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack_alloc, Stack, yysize);			\
	Stack = &yyptr->Stack_alloc;					\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  78
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   274

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  58
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  44
/* YYNRULES -- Number of rules.  */
#define YYNRULES  102
/* YYNRULES -- Number of states.  */
#define YYNSTATES  182

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   312

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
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
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     5,     9,    10,    13,    15,    17,    19,
      21,    24,    27,    29,    31,    33,    35,    37,    41,    43,
      47,    49,    53,    55,    59,    63,    65,    69,    73,    77,
      81,    83,    87,    91,    93,    97,   101,   105,   107,   110,
     113,   116,   119,   122,   125,   127,   129,   131,   133,   135,
     139,   143,   145,   147,   150,   153,   157,   162,   167,   171,
     176,   183,   184,   186,   188,   192,   195,   199,   203,   205,
     209,   211,   215,   221,   222,   227,   231,   235,   238,   240,
     244,   246,   248,   250,   252,   254,   256,   258,   259,   261,
     265,   270,   272,   275,   280,   282,   286,   290,   298,   306,
     310,   313,   314
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      59,     0,    -1,    60,    -1,    61,   100,    60,    -1,    -1,
      62,    50,    -1,    93,    -1,    96,    -1,    98,    -1,    99,
      -1,    21,    50,    -1,    22,    50,    -1,    82,    -1,    84,
      -1,    50,    -1,    63,    -1,    64,    -1,    73,    30,    62,
      -1,    65,    -1,    64,    25,    65,    -1,    66,    -1,    65,
      23,    66,    -1,    67,    -1,    66,    36,    67,    -1,    66,
      37,    67,    -1,    68,    -1,    67,    41,    68,    -1,    67,
      43,    68,    -1,    67,    40,    68,    -1,    67,    42,    68,
      -1,    69,    -1,    68,    31,    69,    -1,    68,    32,    69,
      -1,    71,    -1,    69,    33,    71,    -1,    69,    34,    71,
      -1,    69,    35,    71,    -1,    72,    -1,    70,    38,    -1,
      70,    39,    -1,    38,    70,    -1,    39,    70,    -1,    24,
      71,    -1,    32,    71,    -1,    70,    -1,    73,    -1,    74,
      -1,    75,    -1,    78,    -1,    48,    62,    49,    -1,    48,
      84,    49,    -1,    89,    -1,     3,    -1,    26,     3,    -1,
      53,     3,    -1,    73,    54,     3,    -1,    73,    46,    62,
      47,    -1,    72,    48,    76,    49,    -1,    74,    54,     3,
      -1,    74,    46,    62,    47,    -1,    72,    55,     3,    48,
      76,    49,    -1,    -1,    77,    -1,    62,    -1,    77,    51,
      62,    -1,    46,    47,    -1,    46,    79,    47,    -1,    46,
      80,    47,    -1,    62,    -1,    79,    51,    62,    -1,    81,
      -1,    80,    51,    81,    -1,    44,    62,    52,    62,    45,
      -1,    -1,    44,    83,    60,    45,    -1,    85,    87,    88,
      -1,    86,    87,    88,    -1,    19,     3,    -1,    19,    -1,
      48,    90,    49,    -1,    82,    -1,    13,    -1,    14,    -1,
       4,    -1,    29,    -1,    27,    -1,    28,    -1,    -1,     3,
      -1,     3,    51,    90,    -1,    15,    48,    62,    49,    -1,
      16,    -1,    91,    61,    -1,    91,    61,    92,    61,    -1,
      17,    -1,    48,    62,    49,    -1,    94,    95,    61,    -1,
      18,    48,    76,    50,   100,    62,    50,    -1,    97,   101,
      76,    49,   101,    61,   101,    -1,    20,    62,    50,    -1,
      20,    50,    -1,    -1,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,    97,    97,   104,   120,   128,   135,   141,   147,   153,
     158,   170,   182,   188,   194,   201,   202,   206,   265,   266,
     281,   282,   299,   300,   319,   339,   340,   353,   366,   379,
     395,   397,   411,   426,   428,   440,   452,   467,   471,   500,
     525,   553,   582,   599,   616,   621,   622,   623,   624,   625,
     626,   627,   633,   640,   647,   656,   665,   681,   705,   713,
     727,   764,   767,   771,   778,   795,   804,   821,   838,   842,
     856,   862,   875,   883,   882,   891,   928,   966,   998,  1023,
    1035,  1049,  1050,  1051,  1052,  1053,  1054,  1058,  1060,  1069,
    1083,  1096,  1105,  1119,  1142,  1148,  1155,  1174,  1193,  1239,
    1259,  1277,  1283
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "IDENTIFIER", "STRING", "COMMENT",
  "BLOCK_COMMENT", "SINGLE_LINE_COMMENT", "KEYWORD", "OPERATOR",
  "PUNCT_MARK", "NESTED_COMMENT", "UNKNOWN", "INTEGER", "FLOAT", "IF",
  "ELSE", "WHILE", "FOR", "FUNCTION", "RETURN", "BREAK", "CONTINUE", "AND",
  "NOT", "OR", "LOCAL", "TRUE", "FALSE", "NIL", "ASSIGN", "PLUS", "MINUS",
  "MULTI", "DIV", "MOD", "EQUAL", "NEQUAL", "INC", "DEC", "GT", "LT",
  "GTE", "LTE", "LAB", "RAB", "LB", "RB", "LP", "RP", "SEMI", "COMMA",
  "COLON", "NS", "DOT", "DD", "LOWER_THAN_ELSE", "UMINUS", "$accept",
  "program", "stmt_list", "stmt", "expr", "assign_expr_val",
  "logical_or_expr", "logical_and_expr", "equality_expr",
  "relational_expr", "additive_expr", "multiplicative_expr", "term",
  "unary_expr", "primary", "lvalue", "normal_call", "method_call", "elist",
  "expr_list", "objectdef", "table_initializers", "indexed_initializers",
  "single_indexed_init", "block", "$@1", "funcdef", "funcdef_head_named",
  "funcdef_head_anon", "funcargs", "funcbody", "const", "idlist",
  "ifprefix", "elseprefix", "ifstmt", "whilestart", "whilecond",
  "whilestmt", "forprefix", "forstmt", "returnstmt", "M", "N", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    58,    59,    60,    60,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    62,    62,    63,    64,    64,
      65,    65,    66,    66,    66,    67,    67,    67,    67,    67,
      68,    68,    68,    69,    69,    69,    69,    70,    70,    70,
      70,    70,    71,    71,    71,    72,    72,    72,    72,    72,
      72,    72,    73,    73,    73,    73,    73,    74,    74,    74,
      75,    76,    76,    77,    77,    78,    78,    78,    79,    79,
      80,    80,    81,    83,    82,    84,    84,    85,    86,    87,
      88,    89,    89,    89,    89,    89,    89,    90,    90,    90,
      91,    92,    93,    93,    94,    95,    96,    97,    98,    99,
      99,   100,   101
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     3,     0,     2,     1,     1,     1,     1,
       2,     2,     1,     1,     1,     1,     1,     3,     1,     3,
       1,     3,     1,     3,     3,     1,     3,     3,     3,     3,
       1,     3,     3,     1,     3,     3,     3,     1,     2,     2,
       2,     2,     2,     2,     1,     1,     1,     1,     1,     3,
       3,     1,     1,     2,     2,     3,     4,     4,     3,     4,
       6,     0,     1,     1,     3,     2,     3,     3,     1,     3,
       1,     3,     5,     0,     4,     3,     3,     2,     1,     3,
       1,     1,     1,     1,     1,     1,     1,     0,     1,     3,
       4,     1,     2,     4,     1,     3,     3,     7,     7,     3,
       2,     0,     0
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       4,    52,    83,    81,    82,     0,    94,     0,    78,     0,
       0,     0,     0,     0,    85,    86,    84,     0,     0,     0,
      73,     0,     0,    14,     0,     0,     2,   101,     0,    15,
      16,    18,    20,    22,    25,    30,    44,    33,    37,    45,
      46,    47,    48,    12,    13,     0,     0,    51,     0,     6,
       0,     7,   102,     8,     9,     0,    61,    77,   100,     0,
      10,    11,    42,    45,    53,    43,    40,    41,     4,     0,
      65,    68,     0,     0,    70,     0,     0,    54,     1,     4,
       5,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    38,    39,    61,     0,     0,     0,
       0,     0,     0,    87,     0,     0,    92,     0,     0,    61,
       0,    63,     0,    62,    99,     0,     0,    66,     0,    67,
       0,    49,    50,     3,    19,    21,    23,    24,    28,    26,
      29,    27,    31,    32,    34,    35,    36,     0,     0,    17,
       0,    55,     0,    58,    88,     0,    80,    75,    76,    91,
       0,     0,    96,     0,    90,   101,     0,    74,     0,    69,
      71,    57,    61,    56,    59,    87,    79,    93,    95,   102,
       0,    64,     0,     0,    89,     0,     0,    72,    60,   102,
      97,    98
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,   112,   113,
      42,    72,    73,    74,    43,    68,    44,    45,    46,   104,
     147,    47,   145,    48,   150,    49,    50,   108,    51,    52,
      53,    54,    79,   109
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -159
static const yytype_int16 yypact[] =
{
      93,  -159,  -159,  -159,  -159,   -17,  -159,   -14,    19,   131,
      -2,     6,   191,    67,  -159,  -159,  -159,   191,   221,   221,
    -159,    11,   161,  -159,    85,    91,  -159,  -159,    49,  -159,
     104,    95,     5,    25,    13,    60,    24,  -159,   -25,   -26,
     -28,  -159,  -159,  -159,  -159,    68,    68,  -159,    93,  -159,
      82,  -159,  -159,  -159,  -159,   191,   191,  -159,  -159,    83,
    -159,  -159,  -159,   -27,  -159,  -159,    24,    24,    93,   191,
    -159,  -159,   -18,   -15,  -159,    87,    89,  -159,  -159,    93,
    -159,   191,   191,   191,   191,   191,   191,   191,   191,   191,
     191,   191,   191,   191,  -159,  -159,   191,   137,   191,   191,
     139,   191,   145,   147,   107,   107,   136,   191,    93,   191,
     113,  -159,   106,   103,  -159,   121,   115,  -159,   191,  -159,
     124,  -159,  -159,  -159,    95,     5,    25,    25,    13,    13,
      13,    13,    60,    60,  -159,  -159,  -159,   122,   125,  -159,
     129,  -159,   135,  -159,   127,   123,  -159,  -159,  -159,  -159,
      93,   134,  -159,   142,  -159,  -159,   191,  -159,   191,  -159,
    -159,  -159,   191,  -159,  -159,   147,  -159,  -159,  -159,  -159,
     191,  -159,   141,   143,  -159,    93,   146,  -159,  -159,  -159,
    -159,  -159
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -159,  -159,   -62,   -47,    -9,  -159,  -159,   116,   119,    18,
     -34,    15,   105,    -7,  -159,   -10,  -159,  -159,   -93,  -159,
    -159,  -159,  -159,    78,    22,  -159,   180,  -159,  -159,   157,
     101,  -159,    43,  -159,  -159,  -159,  -159,  -159,  -159,  -159,
    -159,  -159,    55,  -158
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1
static const yytype_uint8 yytable[] =
{
      59,   106,    63,   137,    98,    62,   115,    63,    63,    63,
      65,   175,    71,    75,     1,     2,   153,   123,   101,    99,
      99,   181,    57,    96,     3,     4,   102,   100,   100,   117,
      97,    55,   119,   118,    56,    12,   120,    13,    14,    15,
      16,    83,    84,    17,    89,    90,   110,   111,    60,    18,
      19,   128,   129,   130,   131,    69,    61,    21,    70,    22,
     116,   152,    94,    95,    24,    85,    86,    87,    88,   173,
      64,    63,    63,    63,    63,    63,    63,    63,    63,    63,
      63,    63,    63,    63,   134,   135,   136,   111,    77,   139,
     140,    78,   142,    91,    92,    93,     1,     2,   151,    80,
     111,   126,   127,   167,   132,   133,     3,     4,     5,   159,
       6,     7,     8,     9,    10,    11,   103,    12,    82,    13,
      14,    15,    16,    66,    67,    17,   146,   146,   179,    81,
     107,    18,    19,   114,     1,     2,   121,    20,   122,    21,
     138,    22,   141,    23,     3,     4,    24,   171,   143,   172,
     144,    20,   149,   111,   156,    12,   155,    13,    14,    15,
      16,   176,   154,    17,     1,     2,   157,   158,    69,    18,
      19,   161,   166,   162,     3,     4,   163,    21,   165,    22,
       8,    58,   164,   168,    24,    12,   177,    13,    14,    15,
      16,   169,   178,    17,     1,     2,   180,   124,   160,    18,
      19,   125,    76,   105,     3,     4,   148,    21,   174,    22,
     170,     0,     0,     0,    24,    12,     0,    13,    14,    15,
      16,     0,     0,    17,     1,     2,     0,     0,     0,    18,
      19,     0,     0,     0,     3,     4,     0,    21,     0,    22,
       0,     0,     0,     0,    24,     0,     0,    13,    14,    15,
      16,     0,     0,     0,     0,     0,     0,     0,     0,    18,
      19,     0,     0,     0,     0,     0,     0,    21,     0,    22,
       0,     0,     0,     0,    24
};

static const yytype_int16 yycheck[] =
{
       9,    48,    12,    96,    30,    12,    68,    17,    18,    19,
      17,   169,    21,    22,     3,     4,   109,    79,    46,    46,
      46,   179,     3,    48,    13,    14,    54,    54,    54,    47,
      55,    48,    47,    51,    48,    24,    51,    26,    27,    28,
      29,    36,    37,    32,    31,    32,    55,    56,    50,    38,
      39,    85,    86,    87,    88,    44,    50,    46,    47,    48,
      69,   108,    38,    39,    53,    40,    41,    42,    43,   162,
       3,    81,    82,    83,    84,    85,    86,    87,    88,    89,
      90,    91,    92,    93,    91,    92,    93,    96,     3,    98,
      99,     0,   101,    33,    34,    35,     3,     4,   107,    50,
     109,    83,    84,   150,    89,    90,    13,    14,    15,   118,
      17,    18,    19,    20,    21,    22,    48,    24,    23,    26,
      27,    28,    29,    18,    19,    32,   104,   105,   175,    25,
      48,    38,    39,    50,     3,     4,    49,    44,    49,    46,
       3,    48,     3,    50,    13,    14,    53,   156,     3,   158,
       3,    44,    16,   162,    51,    24,    50,    26,    27,    28,
      29,   170,    49,    32,     3,     4,    45,    52,    44,    38,
      39,    49,    49,    48,    13,    14,    47,    46,    51,    48,
      19,    50,    47,    49,    53,    24,    45,    26,    27,    28,
      29,    49,    49,    32,     3,     4,    50,    81,   120,    38,
      39,    82,    22,    46,    13,    14,   105,    46,   165,    48,
     155,    -1,    -1,    -1,    53,    24,    -1,    26,    27,    28,
      29,    -1,    -1,    32,     3,     4,    -1,    -1,    -1,    38,
      39,    -1,    -1,    -1,    13,    14,    -1,    46,    -1,    48,
      -1,    -1,    -1,    -1,    53,    -1,    -1,    26,    27,    28,
      29,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    38,
      39,    -1,    -1,    -1,    -1,    -1,    -1,    46,    -1,    48,
      -1,    -1,    -1,    -1,    53
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     3,     4,    13,    14,    15,    17,    18,    19,    20,
      21,    22,    24,    26,    27,    28,    29,    32,    38,    39,
      44,    46,    48,    50,    53,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    71,    72,    73,
      74,    75,    78,    82,    84,    85,    86,    89,    91,    93,
      94,    96,    97,    98,    99,    48,    48,     3,    50,    62,
      50,    50,    71,    73,     3,    71,    70,    70,    83,    44,
      47,    62,    79,    80,    81,    62,    84,     3,     0,   100,
      50,    25,    23,    36,    37,    40,    41,    42,    43,    31,
      32,    33,    34,    35,    38,    39,    48,    55,    30,    46,
      54,    46,    54,    48,    87,    87,    61,    48,    95,   101,
      62,    62,    76,    77,    50,    60,    62,    47,    51,    47,
      51,    49,    49,    60,    65,    66,    67,    67,    68,    68,
      68,    68,    69,    69,    71,    71,    71,    76,     3,    62,
      62,     3,    62,     3,     3,    90,    82,    88,    88,    16,
      92,    62,    61,    76,    49,    50,    51,    45,    52,    62,
      81,    49,    48,    47,    47,    51,    49,    61,    49,    49,
     100,    62,    62,    76,    90,   101,    62,    45,    49,    61,
      50,   101
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *yybottom, yytype_int16 *yytop)
#else
static void
yy_stack_print (yybottom, yytop)
    yytype_int16 *yybottom;
    yytype_int16 *yytop;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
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



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}

/* Prevent warnings from -Wmissing-prototypes.  */
#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */


/* The lookahead symbol.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*-------------------------.
| yyparse or yypush_parse.  |
`-------------------------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{


    int yystate;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus;

    /* The stacks and their tools:
       `yyss': related to states.
       `yyvs': related to semantic values.

       Refer to the stacks thru separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* The state stack.  */
    yytype_int16 yyssa[YYINITDEPTH];
    yytype_int16 *yyss;
    yytype_int16 *yyssp;

    /* The semantic value stack.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs;
    YYSTYPE *yyvsp;

    YYSIZE_T yystacksize;

  int yyn;
  int yyresult;
  /* Lookahead token as an internal (translated) token number.  */
  int yytoken;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  yytoken = 0;
  yyss = yyssa;
  yyvs = yyvsa;
  yystacksize = YYINITDEPTH;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY; /* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */
  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;

	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),
		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss_alloc, yyss);
	YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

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
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid lookahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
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
      if (yyn == 0 || yyn == YYTABLE_NINF)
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

  /* Discard the shifted token.  */
  yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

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
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:

/* Line 1455 of yacc.c  */
#line 98 "parser.y"
    {
                 //symbolTable.print();
              ;}
    break;

  case 3:

/* Line 1455 of yacc.c  */
#line 105 "parser.y"
    {
                if ((yyvsp[(1) - (3)].exprVal)) backpatch((yyvsp[(1) - (3)].exprVal)->nextlist, (yyvsp[(2) - (3)].quad));
                (yyval.exprVal) = newexpr(nil_e);
                if ((yyvsp[(3) - (3)].exprVal)) {
                    (yyval.exprVal)->nextlist = (yyvsp[(3) - (3)].exprVal)->nextlist;
                    // Merge break/continue lists
                    (yyval.exprVal)->breaklist = merge((yyvsp[(1) - (3)].exprVal) ? (yyvsp[(1) - (3)].exprVal)->breaklist : nullptr, (yyvsp[(3) - (3)].exprVal)->breaklist);
                    (yyval.exprVal)->continuelist = merge((yyvsp[(1) - (3)].exprVal) ? (yyvsp[(1) - (3)].exprVal)->continuelist : nullptr, (yyvsp[(3) - (3)].exprVal)->continuelist);
                } else {
                    (yyval.exprVal)->nextlist = nullptr;
                    (yyval.exprVal)->breaklist = (yyvsp[(1) - (3)].exprVal) ? (yyvsp[(1) - (3)].exprVal)->breaklist : nullptr;
                    (yyval.exprVal)->continuelist = (yyvsp[(1) - (3)].exprVal) ? (yyvsp[(1) - (3)].exprVal)->continuelist : nullptr;
                }
              ;}
    break;

  case 4:

/* Line 1455 of yacc.c  */
#line 120 "parser.y"
    {
                 (yyval.exprVal) = newexpr(nil_e);
                 (yyval.exprVal)->nextlist = nullptr;
                 (yyval.exprVal)->breaklist = nullptr;
                 (yyval.exprVal)->continuelist = nullptr;
              ;}
    break;

  case 5:

/* Line 1455 of yacc.c  */
#line 128 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = newexpr(nil_e);
                  (yyval.exprVal)->breaklist = nullptr;
                  (yyval.exprVal)->continuelist = nullptr;
                  // No nextlist needs to be added here
                ;}
    break;

  case 6:

/* Line 1455 of yacc.c  */
#line 135 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from ifstmt
                  if (!(yyval.exprVal)->breaklist) (yyval.exprVal)->breaklist = nullptr;
                  if (!(yyval.exprVal)->continuelist) (yyval.exprVal)->continuelist = nullptr;
                ;}
    break;

  case 7:

/* Line 1455 of yacc.c  */
#line 141 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from whilestmt
                  if (!(yyval.exprVal)->breaklist) (yyval.exprVal)->breaklist = nullptr;
                  if (!(yyval.exprVal)->continuelist) (yyval.exprVal)->continuelist = nullptr;
                ;}
    break;

  case 8:

/* Line 1455 of yacc.c  */
#line 147 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from forstmt
                  if (!(yyval.exprVal)->breaklist) (yyval.exprVal)->breaklist = nullptr;
                  if (!(yyval.exprVal)->continuelist) (yyval.exprVal)->continuelist = nullptr;
                ;}
    break;

  case 9:

/* Line 1455 of yacc.c  */
#line 153 "parser.y"
    {
                  (yyval.exprVal) = newexpr(nil_e);  // No nextlist needed for return
                  if (!(yyval.exprVal)->breaklist) (yyval.exprVal)->breaklist = nullptr;
                  if (!(yyval.exprVal)->continuelist) (yyval.exprVal)->continuelist = nullptr;
                ;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 159 "parser.y"
    {
                resettemp();
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno << ": 'break' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
                   (yyval.exprVal) = newexpr(nil_e);
                  if (!(yyval.exprVal)->continuelist) (yyval.exprVal)->continuelist = nullptr;
                  (yyval.exprVal)->breaklist = newlist(nextquad());
                  emit_jump(jump, nullptr, nullptr, 0);
              ;}
    break;

  case 11:

/* Line 1455 of yacc.c  */
#line 171 "parser.y"
    {
                resettemp();
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno << ": 'continue' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
                  (yyval.exprVal) = newexpr(nil_e);
                  (yyval.exprVal)->continuelist = newlist(nextquad());
                  if (!(yyval.exprVal)->breaklist) (yyval.exprVal)->breaklist = nullptr;
                  emit_jump(jump, nullptr, nullptr, 0);
              ;}
    break;

  case 12:

/* Line 1455 of yacc.c  */
#line 182 "parser.y"
    {
                resettemp();
                (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from block
                if (!(yyval.exprVal)->breaklist) (yyval.exprVal)->breaklist = nullptr;
                  if (!(yyval.exprVal)->continuelist) (yyval.exprVal)->continuelist = nullptr;
              ;}
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 188 "parser.y"
    {
                resettemp();
                (yyval.exprVal) = newexpr(nil_e);  // Function definitions don't need a nextlist
                if (!(yyval.exprVal)->breaklist) (yyval.exprVal)->breaklist = nullptr;
                  if (!(yyval.exprVal)->continuelist) (yyval.exprVal)->continuelist = nullptr;
              ;}
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 194 "parser.y"
    {
                resettemp();
                (yyval.exprVal) = newexpr(nil_e);  // Empty statements don't need a nextlist
                if (!(yyval.exprVal)->breaklist) (yyval.exprVal)->breaklist = nullptr;
                  if (!(yyval.exprVal)->continuelist) (yyval.exprVal)->continuelist = nullptr;
              ;}
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 201 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 202 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 17:

/* Line 1455 of yacc.c  */
#line 207 "parser.y"
    {
      // 1. Ensure LHS is assignable
      if (!checkAssignable(symbolTable, (yyvsp[(1) - (3)].exprVal)->sym, yylineno)) {
        YYERROR;
      }
      

      // 2. Evaluate the RHS (and fold bools)
      expr* rhs_evaluated = (yyvsp[(3) - (3)].exprVal);
       if (rhs_evaluated && rhs_evaluated->type == tableitem_e) {
        rhs_evaluated = emit_iftableitem(rhs_evaluated); // <<< ADD THIS
      }else if (rhs_evaluated && rhs_evaluated->type == boolexpr_e) {
        rhs_evaluated = emit_bool(rhs_evaluated);
      }

      // 3. Null‐lhs check
      if (!(yyvsp[(1) - (3)].exprVal)) {
        yyerror("LHS of assignment is null");
        (yyval.exprVal) = nullptr;
      }
      // 4. TABLE‐ITEM assignment: a[b] = value
      else if ((yyvsp[(1) - (3)].exprVal)->type == tableitem_e) {
        // 4a) Write into the table slot:
        //     tablesetelem TABLEITEM INDEX VALUE
        emit(tablesetelem,
             (yyvsp[(1) - (3)].exprVal)->index,       // ARG1: the index
             rhs_evaluated,   // ARG2: the RHS value
             (yyvsp[(1) - (3)].exprVal));             // RESULT: the table‐item expression

        // 4b) Read back exactly once for chaining:
        expr* assign_expr = emit_iftableitem((yyvsp[(1) - (3)].exprVal));
        assign_expr->type = assignexpr_e;  // if you track that
        (yyval.exprVal) = assign_expr;
      }
      // 5. Simple variable assignment: x = value
      else {
        // 5a) Store value into the var
        emit(assign,
             rhs_evaluated,  // ARG1: the RHS
             nullptr,
             (yyvsp[(1) - (3)].exprVal));            // RESULT: the variable

        // 5b) Chain: copy the variable into a fresh temp
        expr* assign_expr = newexpr(assignexpr_e);
        expr* tmp         = newtemp();
        assign_expr->sym  = tmp->sym;
        emit(assign,
             (yyvsp[(1) - (3)].exprVal),             // ARG1: the variable
             nullptr,
             assign_expr);   // RESULT: the new temp
        (yyval.exprVal) = assign_expr;
      }
    ;}
    break;

  case 18:

/* Line 1455 of yacc.c  */
#line 265 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 19:

/* Line 1455 of yacc.c  */
#line 266 "parser.y"
    { // No M marker; $3 is logical_and_expr
                      // 1. Fully evaluate LHS ($1) to a boolean value in a temporary.
                      expr* lhs_bool_value = emit_bool((yyvsp[(1) - (3)].exprVal));

                      // 2. Fully evaluate RHS ($3) to a boolean value in a temporary.
                      expr* rhs_bool_value = emit_bool((yyvsp[(3) - (3)].exprVal));

                      // 3. Create a new temporary for the result of OR.
                      (yyval.exprVal) = newtemp(); // Result of the 'or_' operation.

                      // 4. Emit the 'or_' operation.
                      emit(or_, lhs_bool_value, rhs_bool_value, (yyval.exprVal));
                  ;}
    break;

  case 20:

/* Line 1455 of yacc.c  */
#line 281 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 21:

/* Line 1455 of yacc.c  */
#line 282 "parser.y"
    { // No M marker
                      // 1. Fully evaluate LHS ($1) to a boolean value in a temporary.
                      expr* lhs_bool_value = emit_bool((yyvsp[(1) - (3)].exprVal));

                      // 2. Fully evaluate RHS ($3) to a boolean value in a temporary.
                      expr* rhs_bool_value = emit_bool((yyvsp[(3) - (3)].exprVal));

                      // 3. Create a new temporary for the result of AND.
                      (yyval.exprVal) = newtemp(); // Result of the 'and_' operation.

                      // 4. Emit the 'and_' operation.
                      //    emit(opcode, result, arg1, arg2) - C style
                      //    Your emit: emit(opcode, arg1_for_quad, arg2_for_quad, result_for_quad)
                      emit(and_, lhs_bool_value, rhs_bool_value, (yyval.exprVal));
                  ;}
    break;

  case 22:

/* Line 1455 of yacc.c  */
#line 299 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 23:

/* Line 1455 of yacc.c  */
#line 300 "parser.y"
    { // $1 == $3
                    expr* temp_res = newtemp();
                    // If $1 == $3 is true, jump to L_true (3 quads ahead: assignF, jump, assignT)
                    emit_jump(if_eq, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), nextquad() + 3);

                    // If false (fall through): temp_res = false
                    emit(assign, nullptr, nullptr, temp_res);
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(false);

                    // Jump to L_end (2 quads ahead: assignT, L_end itself)
                    emit_jump(jump, nullptr, nullptr, nextquad() + 2);

                    // L_true: temp_res = true
                    emit(assign, nullptr, nullptr, temp_res);
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(true);

                    // L_end: (next instruction after the if-else-like structure)
                    (yyval.exprVal) = temp_res;
                ;}
    break;

  case 24:

/* Line 1455 of yacc.c  */
#line 319 "parser.y"
    {  
                    expr* temp_res = newtemp();
                    // If $1 != $3 is true, jump to L_true
                    emit_jump(if_noteq, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), nextquad() + 3);

                    // If false (fall through): temp_res = false
                    emit(assign, nullptr, nullptr, temp_res);
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(false);

                    // Jump to L_end
                    emit_jump(jump, nullptr, nullptr, nextquad() + 2);

                    // L_true: temp_res = true
                    emit(assign, nullptr, nullptr, temp_res);
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(true);

                    // L_end:
                    (yyval.exprVal) = temp_res; ;}
    break;

  case 25:

/* Line 1455 of yacc.c  */
#line 339 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 26:

/* Line 1455 of yacc.c  */
#line 340 "parser.y"
    { 
                    expr* temp_res = newtemp();
                    // If $1 < $3 is true, jump to L_true
                    emit_jump(if_less, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), nextquad() + 3);

                    emit(assign, nullptr, nullptr, temp_res); // temp_res = false
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(false);
                    emit_jump(jump, nullptr, nullptr, nextquad() + 2); // Jump to L_end

                    emit(assign, nullptr, nullptr, temp_res); // L_true: temp_res = true
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(true);
                    // L_end:
                    (yyval.exprVal) = temp_res; ;}
    break;

  case 27:

/* Line 1455 of yacc.c  */
#line 353 "parser.y"
    {  
                    expr* temp_res = newtemp();
                    // If $1 <= $3 is true, jump to L_true
                   emit_jump(if_lesseq, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), nextquad() + 3);

                    emit(assign, nullptr, nullptr, temp_res); // temp_res = false
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(false);
                    emit_jump(jump, nullptr, nullptr, nextquad() + 2); // Jump to L_end

                    emit(assign, nullptr, nullptr, temp_res); // L_true: temp_res = true
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(true);
                    // L_end:
                    (yyval.exprVal) = temp_res; ;}
    break;

  case 28:

/* Line 1455 of yacc.c  */
#line 366 "parser.y"
    { 
                    expr* temp_res = newtemp();
                    // If $1 > $3 is true, jump to L_true
                    emit_jump(if_greater, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), nextquad() + 3);

                    emit(assign, nullptr, nullptr, temp_res); // temp_res = false
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(false);
                    emit_jump(jump, nullptr, nullptr, nextquad() + 2); // Jump to L_end

                    emit(assign, nullptr, nullptr, temp_res); // L_true: temp_res = true
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(true);
                    // L_end:
                    (yyval.exprVal) = temp_res; ;}
    break;

  case 29:

/* Line 1455 of yacc.c  */
#line 379 "parser.y"
    {  
                    expr* temp_res = newtemp();
                    // If $1 >= $3 is true, jump to L_true
                    emit_jump(if_greatereq, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), nextquad() + 3);

                    emit(assign, nullptr, nullptr, temp_res); // temp_res = false
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(false);
                    emit_jump(jump, nullptr, nullptr, nextquad() + 2); // Jump to L_end

                    emit(assign, nullptr, nullptr, temp_res); // L_true: temp_res = true
                    getquad(currQuad - 1)->arg1 = newexpr_constbool(true);
                    // L_end:
                    (yyval.exprVal) = temp_res; ;}
    break;

  case 30:

/* Line 1455 of yacc.c  */
#line 396 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 31:

/* Line 1455 of yacc.c  */
#line 398 "parser.y"
    {
         
         
         expr* res;
        if      (isTemp((yyvsp[(1) - (3)].exprVal)))   res = (yyvsp[(1) - (3)].exprVal);
        else if (isTemp((yyvsp[(3) - (3)].exprVal)))   res = (yyvsp[(3) - (3)].exprVal);
        else                   res = newtemp();

        emit(add, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);

        (yyval.exprVal) = newexpr(arithexpr_e);
        (yyval.exprVal)->sym = res->sym;
      ;}
    break;

  case 32:

/* Line 1455 of yacc.c  */
#line 412 "parser.y"
    {
         expr* res;
        if      (isTemp((yyvsp[(1) - (3)].exprVal)))   res = (yyvsp[(1) - (3)].exprVal);
        else if (isTemp((yyvsp[(3) - (3)].exprVal)))   res = (yyvsp[(3) - (3)].exprVal);
        else                   res = newtemp();

        emit(sub, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);

        (yyval.exprVal) = newexpr(arithexpr_e);
        (yyval.exprVal)->sym = res->sym;
      ;}
    break;

  case 33:

/* Line 1455 of yacc.c  */
#line 427 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 34:

/* Line 1455 of yacc.c  */
#line 429 "parser.y"
    {
        expr* res;
        if      (isTemp((yyvsp[(1) - (3)].exprVal)))   res = (yyvsp[(1) - (3)].exprVal);
        else if (isTemp((yyvsp[(3) - (3)].exprVal)))   res = (yyvsp[(3) - (3)].exprVal);
        else                   res = newtemp();

        emit(mul, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);

        (yyval.exprVal) = newexpr(arithexpr_e);
        (yyval.exprVal)->sym = res->sym;
      ;}
    break;

  case 35:

/* Line 1455 of yacc.c  */
#line 441 "parser.y"
    {
        expr* res;
        if      (isTemp((yyvsp[(1) - (3)].exprVal)))   res = (yyvsp[(1) - (3)].exprVal);
        else if (isTemp((yyvsp[(3) - (3)].exprVal)))   res = (yyvsp[(3) - (3)].exprVal);
        else                   res = newtemp();

        emit(divi, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);

        (yyval.exprVal) = newexpr(arithexpr_e);
        (yyval.exprVal)->sym = res->sym;
      ;}
    break;

  case 36:

/* Line 1455 of yacc.c  */
#line 453 "parser.y"
    {
        expr* res;
        if      (isTemp((yyvsp[(1) - (3)].exprVal)))   res = (yyvsp[(1) - (3)].exprVal);
        else if (isTemp((yyvsp[(3) - (3)].exprVal)))   res = (yyvsp[(3) - (3)].exprVal);
        else                   res = newtemp();

        emit(mod, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);

        (yyval.exprVal) = newexpr(arithexpr_e);
        (yyval.exprVal)->sym = res->sym;
      ;}
    break;

  case 37:

/* Line 1455 of yacc.c  */
#line 468 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 38:

/* Line 1455 of yacc.c  */
#line 472 "parser.y"
    {
      if (!checkAssignable(symbolTable, (yyvsp[(1) - (2)].exprVal)->sym, yylineno)) YYERROR;

      // 1) capture the old value
      expr* old = newexpr(var_e);
      old->sym = newtemp()->sym;
      if ((yyvsp[(1) - (2)].exprVal)->type == tableitem_e) {
        expr* cur = emit_iftableitem((yyvsp[(1) - (2)].exprVal));
        emit(assign, cur, nullptr, old);

        // 2) in-place update
        expr* one = newexpr_constnum(1);
        emit(add, cur, one, cur);
        emit(tablesetelem, (yyvsp[(1) - (2)].exprVal)->index, cur, (yyvsp[(1) - (2)].exprVal));
      }
      else {
        emit(assign, (yyvsp[(1) - (2)].exprVal), nullptr, old);

        // 2) in-place update
        expr* one = newexpr_constnum(1);
        emit(add, (yyvsp[(1) - (2)].exprVal), one, (yyvsp[(1) - (2)].exprVal));
      }

      // 3) yield the old value
      (yyval.exprVal) = old;
    ;}
    break;

  case 39:

/* Line 1455 of yacc.c  */
#line 501 "parser.y"
    {
      if (!checkAssignable(symbolTable, (yyvsp[(1) - (2)].exprVal)->sym, yylineno)) YYERROR;

      expr* old = newexpr(var_e);
      old->sym = newtemp()->sym;
      if ((yyvsp[(1) - (2)].exprVal)->type == tableitem_e) {
        expr* cur = emit_iftableitem((yyvsp[(1) - (2)].exprVal));
        emit(assign, cur, nullptr, old);

        expr* one = newexpr_constnum(1);
        emit(sub, cur, one, cur);
        emit(tablesetelem, (yyvsp[(1) - (2)].exprVal)->index, cur, (yyvsp[(1) - (2)].exprVal));
      }
      else {
        emit(assign, (yyvsp[(1) - (2)].exprVal), nullptr, old);

        expr* one = newexpr_constnum(1);
        emit(sub, (yyvsp[(1) - (2)].exprVal), one, (yyvsp[(1) - (2)].exprVal));
      }

      (yyval.exprVal) = old;
    ;}
    break;

  case 40:

/* Line 1455 of yacc.c  */
#line 526 "parser.y"
    {
      if (!checkAssignable(symbolTable, (yyvsp[(2) - (2)].exprVal)->sym, yylineno)) YYERROR;

      if ((yyvsp[(2) - (2)].exprVal)->type == tableitem_e) {
        // 1) get & update in-place
        expr* cur = emit_iftableitem((yyvsp[(2) - (2)].exprVal));
        expr* one = newexpr_constnum(1);
        emit(add, cur, one, cur);
        emit(tablesetelem, (yyvsp[(2) - (2)].exprVal)->index, cur, (yyvsp[(2) - (2)].exprVal));

        // 2) return that same temp as the result
        (yyval.exprVal) = cur;
      }
      else {
        // 1) in-place update
        expr* one = newexpr_constnum(1);
        emit(add, (yyvsp[(2) - (2)].exprVal), one, (yyvsp[(2) - (2)].exprVal));

        // 2) capture the new value
        expr* tmp = newexpr(var_e);
        tmp->sym = newtemp()->sym;
        emit(assign, (yyvsp[(2) - (2)].exprVal), nullptr, tmp);
        (yyval.exprVal) = tmp;
      }
    ;}
    break;

  case 41:

/* Line 1455 of yacc.c  */
#line 554 "parser.y"
    {
      if (!checkAssignable(symbolTable, (yyvsp[(2) - (2)].exprVal)->sym, yylineno)) YYERROR;

      if ((yyvsp[(2) - (2)].exprVal)->type == tableitem_e) {
        // 1) get & update in-place
        expr* cur = emit_iftableitem((yyvsp[(2) - (2)].exprVal));
        expr* one = newexpr_constnum(1);
        emit(sub, cur, one, cur);
        emit(tablesetelem, (yyvsp[(2) - (2)].exprVal)->index, cur, (yyvsp[(2) - (2)].exprVal));

        // 2) return that same temp as the result
        (yyval.exprVal) = cur;
      }
      else {
        expr* one = newexpr_constnum(1);
        emit(sub, (yyvsp[(2) - (2)].exprVal), one, (yyvsp[(2) - (2)].exprVal));

        expr* tmp = newexpr(var_e);
        tmp->sym = newtemp()->sym;
        emit(assign, (yyvsp[(2) - (2)].exprVal), nullptr, tmp);
        (yyval.exprVal) = tmp;
      }
    ;}
    break;

  case 42:

/* Line 1455 of yacc.c  */
#line 583 "parser.y"
    {
      // 1. Fully evaluate the operand ($2) to a boolean value in a temporary.
      expr* operand_bool_value = emit_bool((yyvsp[(2) - (2)].exprVal));

      // 2. Create a new temporary for the result of NOT.
      (yyval.exprVal) = newtemp(); // This will be var_e, result of the 'not_' operation.
                      // Lectures sometimes show boolexpr_e even for full eval,
                      // but a simple var_e holding true/false is fine.

      // 3. Emit the 'not_' operation.
      //    emit(opcode, result, arg1, arg2)
      //    Your emit: emit(opcode, arg1_for_quad, arg2_for_quad, result_for_quad)
      emit(not_, operand_bool_value, nullptr, (yyval.exprVal));
    ;}
    break;

  case 43:

/* Line 1455 of yacc.c  */
#line 600 "parser.y"
    {
            expr* operand = (yyvsp[(2) - (2)].exprVal);
            if (operand && operand->type == tableitem_e) {
                operand = emit_iftableitem(operand);
            }

            // 2) now do the unary minus on that temp
            expr* res = isTemp(operand) ? operand : newtemp();
            emit(uminus, operand, nullptr, res);

            // 3) produce the arithmetic‐expr node
            (yyval.exprVal) = newexpr(arithexpr_e);
            (yyval.exprVal)->sym = res->sym;
    ;}
    break;

  case 44:

/* Line 1455 of yacc.c  */
#line 617 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 45:

/* Line 1455 of yacc.c  */
#line 621 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 46:

/* Line 1455 of yacc.c  */
#line 622 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 47:

/* Line 1455 of yacc.c  */
#line 623 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 48:

/* Line 1455 of yacc.c  */
#line 624 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 49:

/* Line 1455 of yacc.c  */
#line 625 "parser.y"
    { (yyval.exprVal) = (yyvsp[(2) - (3)].exprVal); ;}
    break;

  case 50:

/* Line 1455 of yacc.c  */
#line 626 "parser.y"
    { (yyval.exprVal) = (yyvsp[(2) - (3)].exprVal); ;}
    break;

  case 51:

/* Line 1455 of yacc.c  */
#line 627 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 52:

/* Line 1455 of yacc.c  */
#line 634 "parser.y"
    {
       Symbol* sym = handlePlainIdentifier(symbolTable, *(yyvsp[(1) - (1)].str), yylineno);
       if (!sym) YYERROR;
       (yyval.exprVal) = newexpr(var_e);
       (yyval.exprVal)->sym = sym;
     ;}
    break;

  case 53:

/* Line 1455 of yacc.c  */
#line 641 "parser.y"
    {
       Symbol* sym = handleLocalIdentifier(symbolTable, *(yyvsp[(2) - (2)].str), yylineno);
       if (!sym) YYERROR;
       (yyval.exprVal) = newexpr(var_e);
       (yyval.exprVal)->sym = sym;
     ;}
    break;

  case 54:

/* Line 1455 of yacc.c  */
#line 648 "parser.y"
    {
       Symbol* sym = handleGlobalIdentifier(symbolTable, *(yyvsp[(2) - (2)].str), yylineno);
       if (!sym) YYERROR;
       (yyval.exprVal) = newexpr(var_e);
       (yyval.exprVal)->sym = sym;
     ;}
    break;

  case 55:

/* Line 1455 of yacc.c  */
#line 657 "parser.y"
    {
       // flatten any prior table‐lookup
       expr* obj = flattenTableChain((yyvsp[(1) - (3)].exprVal));
       // now build the “.IDENTIFIER” lookup
       (yyval.exprVal) = newexpr(tableitem_e);
       (yyval.exprVal)->sym   = obj->sym;
       (yyval.exprVal)->index = newexpr_conststring(*(yyvsp[(3) - (3)].str));
     ;}
    break;

  case 56:

/* Line 1455 of yacc.c  */
#line 666 "parser.y"
    {
       // flatten the base
       expr* obj = flattenTableChain((yyvsp[(1) - (4)].exprVal));
       // build the “[expr]” lookup
       (yyval.exprVal) = newexpr(tableitem_e);
       (yyval.exprVal)->sym   = obj->sym;
       (yyval.exprVal)->index = (yyvsp[(3) - (4)].exprVal);
     ;}
    break;

  case 57:

/* Line 1455 of yacc.c  */
#line 682 "parser.y"
    {
      expr* funcAddr = flattenTableChain((yyvsp[(1) - (4)].exprVal));
      if (!funcAddr || !checkCallable(symbolTable, funcAddr->sym, yylineno)) YYERROR;

      std::vector<expr*> args_to_emit_in_reverse;
      expr* current_arg = (yyvsp[(3) - (4)].exprVal); // $3 is elist
      while(current_arg) {
         args_to_emit_in_reverse.push_back(current_arg);
         current_arg = (expr*)current_arg->nextlist;
      }
      for (auto it_arg = args_to_emit_in_reverse.rbegin(); it_arg != args_to_emit_in_reverse.rend(); ++it_arg) {
          // MODIFIED LINE:
          emit(param, *it_arg, nullptr, nullptr); // *it_arg (param value) now goes to quad.result
      }

      // emit(call, funcAddr, nullptr, nullptr); // OLD way for call
      emit(call, funcAddr, nullptr, nullptr);    // NEW way for call (funcAddr to quad.result)

      expr* result_temp = newtemp();
      // emit(getretval, nullptr, nullptr, result); // OLD: result (temp) to quad.result - This was already correct
      emit(getretval, nullptr, nullptr, result_temp); // result_temp (dest) still goes to quad.result
      (yyval.exprVal) = result_temp;
    ;}
    break;

  case 58:

/* Line 1455 of yacc.c  */
#line 706 "parser.y"
    {
          expr* obj = flattenTableChain((yyvsp[(1) - (3)].exprVal));
          (yyval.exprVal) = newexpr(tableitem_e);
          (yyval.exprVal)->sym   = obj->sym;
          (yyval.exprVal)->index = newexpr_conststring(*(yyvsp[(3) - (3)].str));
        ;}
    break;

  case 59:

/* Line 1455 of yacc.c  */
#line 714 "parser.y"
    {
          expr* obj = flattenTableChain((yyvsp[(1) - (4)].exprVal));
          (yyval.exprVal) = newexpr(tableitem_e);
          (yyval.exprVal)->sym   = obj->sym;
          (yyval.exprVal)->index = (yyvsp[(3) - (4)].exprVal);
        ;}
    break;

  case 60:

/* Line 1455 of yacc.c  */
#line 728 "parser.y"
    {
     expr* obj = flattenTableChain((yyvsp[(1) - (6)].exprVal));
     expr* meth = newexpr(tableitem_e);
     meth->sym   = obj ? obj->sym : nullptr;
     meth->index = newexpr_conststring(*(yyvsp[(3) - (6)].str));
     expr* funcAddr = emit_iftableitem(meth);

     if (!funcAddr || !checkCallable(symbolTable, funcAddr->sym, yylineno)) YYERROR;

     // Emit 'self' param first
     if(obj) emit(param, nullptr, nullptr, obj); // MODIFIED: 'self' param, obj now goes to quad.result

     std::vector<expr*> args_to_emit_in_reverse;
     expr* current_arg = (yyvsp[(5) - (6)].exprVal); // $5 is elist
     while(current_arg) {
         args_to_emit_in_reverse.push_back(current_arg);
         current_arg = (expr*)current_arg->nextlist;
     }
     for (auto it_arg = args_to_emit_in_reverse.rbegin(); it_arg != args_to_emit_in_reverse.rend(); ++it_arg) {
         // MODIFIED LINE:
         emit(param, nullptr, nullptr, *it_arg); // *it_arg (param value) now goes to quad.result
     }

     // emit(call, funcAddr, nullptr, nullptr); // OLD way for call
     emit(call, nullptr, nullptr, funcAddr);    // NEW way for call (funcAddr to quad.result)

     expr* result_temp = newtemp();
     // emit(getretval, nullptr, nullptr, result); // OLD: result (temp) to quad.result - This was already correct
     emit(getretval, nullptr, nullptr, result_temp); // result_temp (dest) still goes to quad.result
     (yyval.exprVal) = result_temp;
     ;}
    break;

  case 61:

/* Line 1455 of yacc.c  */
#line 764 "parser.y"
    {
      (yyval.exprVal) = nullptr;
    ;}
    break;

  case 62:

/* Line 1455 of yacc.c  */
#line 768 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 63:

/* Line 1455 of yacc.c  */
#line 772 "parser.y"
    {
                    // This expr is the first (and only, for now) in the argument list.
                    // Its 'nextlist' field (interpreted as expr* next_in_arg_list) points to null.
                    (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
                    if ((yyval.exprVal)) ((expr*)(yyval.exprVal)) ->nextlist = nullptr; // Cast nextlist to expr* for linking
                ;}
    break;

  case 64:

/* Line 1455 of yacc.c  */
#line 779 "parser.y"
    {
                    // $1 is the list built so far. $3 is the new expression argument.
                    // Append $3 to the list headed by $1.
                    if ((yyvsp[(1) - (3)].exprVal)) {
                        expr* head = (yyvsp[(1) - (3)].exprVal);
                        // Traverse using nextlist, casting it to expr*
                        while( ((expr*)head)->nextlist != nullptr) {
                            head = (expr*)((expr*)head)->nextlist;
                        }
                        ((expr*)head)->nextlist = (quad_list*)(yyvsp[(3) - (3)].exprVal); // Link: store $3 (expr*) into nextlist (quad_list*)
                    }
                    if ((yyvsp[(3) - (3)].exprVal)) ((expr*)(yyvsp[(3) - (3)].exprVal))->nextlist = nullptr; // New tail
                    (yyval.exprVal) = (yyvsp[(1) - (3)].exprVal); // Return the head of the (now extended) list
                ;}
    break;

  case 65:

/* Line 1455 of yacc.c  */
#line 796 "parser.y"
    {
      expr* t = newexpr(newtable_e);
      // allocate a temp and grab its symbol
      expr* tmp   = newtemp(); t->sym = tmp->sym;
      emit(tablecreate,    NULL,    NULL,     t);
      // 4) Make it the value of this literal
      (yyval.exprVal) = t;
    ;}
    break;

  case 66:

/* Line 1455 of yacc.c  */
#line 805 "parser.y"
    {
          expr* t = newexpr(newtable_e);
        expr* tempExpr = newtemp();
        t->sym = tempExpr->sym;
        emit(tablecreate, NULL, NULL, t);
      // populate:
      expr* el = (yyvsp[(2) - (3)].exprVal);
      int idx = 0;
      while (el) {
          // literal index → tempnum
          expr* idx_expr = newexpr_constnum(idx++);
          emit(tablesetelem, idx_expr, el, t);
          el = (expr*)el->nextlist;
      }
      (yyval.exprVal) = t;
    ;}
    break;

  case 67:

/* Line 1455 of yacc.c  */
#line 822 "parser.y"
    {
         expr* t = newexpr(newtable_e);
    expr* tempExpr = newtemp();
    t->sym = tempExpr->sym;
    emit(tablecreate, NULL, NULL, t);
     expr* item = (yyvsp[(2) - (3)].exprVal);
      while (item) {
       // item->index and item itself are already set
       emit(tablesetelem, item->index, item, t);
       item = (expr*)item->nextlist;
     }
      (yyval.exprVal) = t;
    ;}
    break;

  case 68:

/* Line 1455 of yacc.c  */
#line 838 "parser.y"
    {
                    (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
                    if ((yyval.exprVal)) ((expr*)(yyval.exprVal)) ->nextlist = nullptr; // Cast to expr* to access nextlist as expr* link
                ;}
    break;

  case 69:

/* Line 1455 of yacc.c  */
#line 842 "parser.y"
    {
                    if ((yyvsp[(1) - (3)].exprVal)) {
                        expr* head = (yyvsp[(1) - (3)].exprVal);
                        while( ((expr*)head)->nextlist != nullptr) {       // Cast
                            head = (expr*)((expr*)head)->nextlist;      // Cast
                        }
                        ((expr*)head)->nextlist = (quad_list*)(yyvsp[(3) - (3)].exprVal);          // Cast: store expr* in quad_list* field
                    }
                    if ((yyvsp[(3) - (3)].exprVal)) ((expr*)(yyvsp[(3) - (3)].exprVal))->nextlist = nullptr;              // Cast
                    (yyval.exprVal) = (yyvsp[(1) - (3)].exprVal);
                ;}
    break;

  case 70:

/* Line 1455 of yacc.c  */
#line 857 "parser.y"
    {
              // head of the list
              (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
              ((expr*)(yyval.exprVal))->nextlist = NULL;
            ;}
    break;

  case 71:

/* Line 1455 of yacc.c  */
#line 863 "parser.y"
    {
              expr* head = (yyvsp[(1) - (3)].exprVal);
              while (((expr*)head)->nextlist)
                head = (expr*)((expr*)head)->nextlist;
              ((expr*)head)->nextlist = (quad_list*) (yyvsp[(3) - (3)].exprVal);
              ((expr*)(yyvsp[(3) - (3)].exprVal))->nextlist = NULL;
              (yyval.exprVal) = (yyvsp[(1) - (3)].exprVal);
            ;}
    break;

  case 72:

/* Line 1455 of yacc.c  */
#line 875 "parser.y"
    {
                    (yyval.exprVal) = (yyvsp[(4) - (5)].exprVal);
                    if ((yyval.exprVal)) {
                        (yyval.exprVal)->index = (yyvsp[(2) - (5)].exprVal);
                    }
                ;}
    break;

  case 73:

/* Line 1455 of yacc.c  */
#line 883 "parser.y"
    { symbolTable.enterScope(false); ;}
    break;

  case 74:

/* Line 1455 of yacc.c  */
#line 885 "parser.y"
    {
          symbolTable.exitScope();
          (yyval.exprVal) = (yyvsp[(3) - (4)].exprVal);  // Pass through the lists from stmt_list
        ;}
    break;

  case 75:

/* Line 1455 of yacc.c  */
#line 892 "parser.y"
    { 
                  Symbol* func_s = (yyvsp[(1) - (3)].sym);
            std::cerr << "[DBG] entering funcdef tail for " 
             << func_s->name << "  currscopeoffset=" 
            << currscopeoffset() 
            << "  offsetStack.size=" << offsetStack.size()
             << "  isInFunction=" << contextTracker.isInFunction()
             << "\n";
                  // 1) Leave the LOCAL space
                  std::cout << "1st scopespace in head named: " << currscopespace() << "\n";
                  exitscopespace();


                  // 2) Record #locals, restore quad-offset
                  func_s->totalLocals = (yyvsp[(3) - (3)].intval);
                  unsigned prev = offsetStack.back();
                  offsetStack.pop_back();
                  resetcurrscopeoffset(prev);
                  resetfunctionlocaloffset();
                  std::cout << "2nd scopespace in tail named: " << currscopespace() << "\n";
                  exitscopespace();
                  // 3) Pop the function symbol & its symbol-table scope
                  contextTracker.exitFunction();
                  symbolTable.exitScope(true);   // ← must match the enterScope(true)

                  unsigned func_end_quad = nextquad(); // Quad where FUNCEND will be emitted
                  backpatch(func_s->returnExitList, func_end_quad); // Patch all returns to jump HERE
                  delete func_s->returnExitList; func_s->returnExitList = nullptr; // Clean up
                  // 5) Finally emit the FUNCEND and patch the original jump-over
                  emit(funcend, nullptr, nullptr, newexpr_conststring(func_s->name));
                  patchlabel(func_s->aux_quad_val, nextquad());

                  expr* fe = newexpr(programfunc_e);
                  fe->sym = func_s;
                  (yyval.exprVal) = fe;
              ;}
    break;

  case 76:

/* Line 1455 of yacc.c  */
#line 929 "parser.y"
    { // Final action for anonymous function
                    Symbol* func_s = (yyvsp[(1) - (3)].sym); // $1 is funcdef_head_anon's $$
                    std::cerr << "[DBG] entering funcdef tail for ANON " 
                      << func_s->name << "  currscopeoffset=" 
                      << currscopeoffset() 
                      << "  offsetStack.size=" << offsetStack.size()
                      << "  isInFunction=" << contextTracker.isInFunction()
                      << "\n";
                    exitscopespace();  

                    // 2. record how many locals we saw
                    func_s->totalLocals = (yyvsp[(3) - (3)].intval);  

                    // 3. restore outer offset
                    unsigned prevOffset = offsetStack.back();  // assumes you pushed it earlier
                    offsetStack.pop_back();
                    // 2) Reset the current-scope offset to that value:
                    resetcurrscopeoffset(prevOffset);         // matches quads.cpp API :contentReference[oaicite:0]{index=0}
                    // 3) When you next re-enter LOCAL space, zero its counter:
                    resetfunctionlocaloffset();
                    std::cout << "2nd scopespace in tail ANON: " << currscopespace() << "\n";  
                    exitscopespace();
                    contextTracker.exitFunction();
                    symbolTable.exitScope(true);
                    unsigned func_end_quad = nextquad(); // Quad where FUNCEND will be emitted
                    backpatch(func_s->returnExitList, func_end_quad); // Patch all returns to jump HERE
                    delete func_s->returnExitList; func_s->returnExitList = nullptr; // Clean up
                    emit(funcend, nullptr, nullptr, newexpr_conststring(func_s->name));
                    patchlabel(func_s->aux_quad_val, nextquad());

                    expr* fe = newexpr(programfunc_e);
                    fe->sym = func_s;
                    (yyval.exprVal) = fe;
                ;}
    break;

  case 77:

/* Line 1455 of yacc.c  */
#line 967 "parser.y"
    {
        unsigned jump_over_body = nextquad();
        emit_jump(jump, nullptr, nullptr, 0);

        // 2. Register the function symbol & enter its scope
        Symbol* func_sym = handleFunctionDefinition(symbolTable, *(yyvsp[(2) - (2)].str), yylineno);
        std::cerr << "[DBG] right before HEAD enterscopespace: "
              << "currscopespace=" << currscopespace()
             << "\n";
        if (!func_sym) YYERROR;
            std::cerr << "[DBG] entered named head for <" << *(yyvsp[(2) - (2)].str)
              << ">  currscopeoffset=" << currscopeoffset()
              << "  offsetStack.size=" << offsetStack.size()
              << "\n";
        func_sym->returnExitList = nullptr; 
        contextTracker.enterFunction(func_sym);
        offsetStack.push_back(currscopeoffset());
        enterscopespace();            /* now in formal‐arg space */
        resetformalargoffset(); 
           std::cerr << "[DBG] after head: currscopeoffset=" << currscopeoffset()
              << "  offsetStack.top=" << offsetStack.back()
              << "\n";

        func_sym->aux_quad_val = jump_over_body;

        emit(funcstart, nullptr, nullptr, newexpr_conststring(func_sym->name));
        (yyval.sym) = func_sym; // The semantic value of funcdef_head_named is the Symbol*
    ;}
    break;

  case 78:

/* Line 1455 of yacc.c  */
#line 999 "parser.y"
    {
        unsigned jump_over_body = nextquad();
        emit_jump(jump, nullptr, nullptr, 0);

        static int anonCount = 0;
        char tmpname_buffer[32];
        sprintf(tmpname_buffer, "$%d", anonCount++);
        Symbol* func_sym = handleFunctionDefinition(symbolTable, std::string(tmpname_buffer), yylineno);
        if (!func_sym) YYERROR;
        func_sym->returnExitList = nullptr;
        contextTracker.enterFunction(func_sym);
                // — same formal‐arg setup as named head —
        offsetStack.push_back(currscopeoffset());
        enterscopespace();            /* now in FORMAL‐ARG space */
       resetformalargoffset();

        func_sym->aux_quad_val = jump_over_body; // Store jump quad

        emit(funcstart, nullptr, nullptr, newexpr_conststring(func_sym->name));
        (yyval.sym) = func_sym; // The semantic value of funcdef_head_anon is the Symbol*
    ;}
    break;

  case 79:

/* Line 1455 of yacc.c  */
#line 1024 "parser.y"
    {
          std::cerr << "[DBG] in funcargs: before enterscopespace, currscopeoffset="
            << currscopeoffset() << "\n";
      enterscopespace();           /* now in LOCAL space for locals */
      resetfunctionlocaloffset(); /* start locals offset at 0 */
          std::cerr << "[DBG] in funcargs: after enterscopespace, currscopeoffset="
              << currscopeoffset() << "\n";
    ;}
    break;

  case 80:

/* Line 1455 of yacc.c  */
#line 1036 "parser.y"
    {
          std::cerr << "[DBG] in funcbody: currscopeoffset=" 
            << currscopeoffset() << "\n"
              << "  currscopespace=" << currscopespace()
                << "\n";
        unsigned totalLocals = currscopeoffset();   /* lecture: $funcbody */
        std::cout << "scopespace in funcbody: " << currscopespace() << "\n";
        exitscopespace();                           /* leave locals space */
        (yyval.intval) = totalLocals;                           /* pass up #locals */
     ;}
    break;

  case 81:

/* Line 1455 of yacc.c  */
#line 1049 "parser.y"
    { (yyval.exprVal) = newexpr_constnum((yyvsp[(1) - (1)].intval)); ;}
    break;

  case 82:

/* Line 1455 of yacc.c  */
#line 1050 "parser.y"
    { (yyval.exprVal) = newexpr_constnum((yyvsp[(1) - (1)].floatval)); ;}
    break;

  case 83:

/* Line 1455 of yacc.c  */
#line 1051 "parser.y"
    { (yyval.exprVal) = newexpr_conststring(*(yyvsp[(1) - (1)].str)); ;}
    break;

  case 84:

/* Line 1455 of yacc.c  */
#line 1052 "parser.y"
    { (yyval.exprVal) = newexpr(nil_e); ;}
    break;

  case 85:

/* Line 1455 of yacc.c  */
#line 1053 "parser.y"
    { (yyval.exprVal) = newexpr_constbool(true); ;}
    break;

  case 86:

/* Line 1455 of yacc.c  */
#line 1054 "parser.y"
    { (yyval.exprVal) = newexpr_constbool(false); ;}
    break;

  case 87:

/* Line 1455 of yacc.c  */
#line 1058 "parser.y"
    {
              ;}
    break;

  case 88:

/* Line 1455 of yacc.c  */
#line 1061 "parser.y"
    {
                  // First formal parameter - use the handler function
                  Symbol* sym = handleFormalParameter(symbolTable, *(yyvsp[(1) - (1)].str), yylineno);
                  if (!sym) {
                      // Error already reported by the handler function
                      YYERROR;
                  }
              ;}
    break;

  case 89:

/* Line 1455 of yacc.c  */
#line 1070 "parser.y"
    {
                  // Formal parameter followed by more parameters - use the handler function
                  Symbol* sym = handleFormalParameter(symbolTable, *(yyvsp[(1) - (3)].str), yylineno);
                  if (!sym) {
                      // Error already reported by the handler function
                      YYERROR;
                  }
              ;}
    break;

  case 90:

/* Line 1455 of yacc.c  */
#line 1083 "parser.y"
    {
             expr* condition_value = emit_bool((yyvsp[(3) - (4)].exprVal)); // $3 is the condition expr
             // Emit: if_eq condition_value, true, (target for THEN part)
             // Target for THEN part is nextquad() + 2 (to skip the JUMP for the FALSE case)
             emit_jump(if_eq, condition_value, newexpr_constbool(true), nextquad() + 2);

             // Emit: jump ??? (this is the jump if condition is FALSE)
             // Store the quad number of THIS jump instruction. This is the semantic value of ifprefix.
             (yyval.quad) = nextquad(); // $$ is now unsigned int
            emit_jump(jump, nullptr, nullptr, 0); // Placeholder target, will be patched
         ;}
    break;

  case 91:

/* Line 1455 of yacc.c  */
#line 1096 "parser.y"
    {
              // This jump is for skipping the ELSE block if the THEN block was executed.
              // No, this jump is executed AFTER the THEN block, to skip over the ELSE block.
              // Store the quad number of THIS jump instruction.
              (yyval.quad) = nextquad(); // $$ is now unsigned int
             emit_jump(jump, nullptr, nullptr, 0); // Placeholder target, will be patched
          ;}
    break;

  case 92:

/* Line 1455 of yacc.c  */
#line 1105 "parser.y"
    { // if (expr) stmt1
          // $1 is the 'unsigned int' quad number of the "false_case_jump" from ifprefix.
          // $2 is stmt1 (the "then" part, an exprVal).

          // Patch the "false_case_jump" to jump to the instruction AFTER stmt1.
          patchlabel((yyvsp[(1) - (2)].quad), nextquad());

          // If 'ifstmt' needs to propagate a nextlist (e.g. from $2):
          (yyval.exprVal) = (yyvsp[(2) - (2)].exprVal); // Pass through stmt's properties (like nextlist)
                  // If $2 (stmt) correctly sets its nextlist to nullptr when it's self-contained.
                  // Or, if ifstmt has no further role in control flow lists:
          // $$ = newexpr(nil_e);
          // $$->nextlist = nullptr;
        ;}
    break;

  case 93:

/* Line 1455 of yacc.c  */
#line 1119 "parser.y"
    { // if (expr) stmt1 else stmt2
          // $1 is the 'unsigned int' "false_case_jump_quad" from ifprefix.
          // $2 is stmt1 (the "then" part, an exprVal).
          // $3 is the 'unsigned int' "skip_else_block_jump_quad" from elseprefix.
          // $4 is stmt2 (the "else" part, an exprVal).

          // Patch "false_case_jump" ($1) to target the start of the ELSE part.
          // The ELSE part (stmt2) starts immediately after the skip_else_block_jump_quad ($3).
          patchlabel((yyvsp[(1) - (4)].quad), (yyvsp[(3) - (4)].quad) + 1);

          // Patch "skip_else_block_jump_quad" ($3) to target instruction AFTER stmt2.
          patchlabel((yyvsp[(3) - (4)].quad), nextquad());

          // Determine the nextlist for the entire if-else.
          // For full evaluation, typically the jumps are resolved.
          // If stmt1 or stmt2 could break/return, those are handled internally.
          // Fall-through from stmt2 is the natural continuation.
          (yyval.exprVal) = (yyvsp[(4) - (4)].exprVal); // Pass through stmt2's properties.
                   // Or more simply if no complex list propagation:
          // $$ = newexpr(nil_e);
          // $$->nextlist = nullptr;
        ;}
    break;

  case 94:

/* Line 1455 of yacc.c  */
#line 1142 "parser.y"
    {
    contextTracker.enterLoop();
    (yyval.quad) = nextquad();
;}
    break;

  case 95:

/* Line 1455 of yacc.c  */
#line 1148 "parser.y"
    {
    emit_jump(if_eq, (yyvsp[(2) - (3)].exprVal), newexpr_constbool(true), nextquad() + 2);
    (yyval.quad) = nextquad();
    emit_jump(jump, nullptr, nullptr, 0);
;}
    break;

  case 96:

/* Line 1455 of yacc.c  */
#line 1155 "parser.y"
    {
    emit_jump(jump, nullptr, nullptr, (yyvsp[(1) - (3)].quad));
    patchlabel((yyvsp[(2) - (3)].quad), nextquad());
    
    if ((yyvsp[(3) - (3)].exprVal)) {
        backpatch((yyvsp[(3) - (3)].exprVal)->breaklist, nextquad());
        backpatch((yyvsp[(3) - (3)].exprVal)->continuelist, (yyvsp[(1) - (3)].quad));
        delete (yyvsp[(3) - (3)].exprVal)->breaklist; (yyvsp[(3) - (3)].exprVal)->breaklist = nullptr;
        delete (yyvsp[(3) - (3)].exprVal)->continuelist; (yyvsp[(3) - (3)].exprVal)->continuelist = nullptr;
    }
    
    contextTracker.exitLoop();
    (yyval.exprVal) = newexpr(nil_e);
    (yyval.exprVal)->nextlist = nullptr;
;}
    break;

  case 97:

/* Line 1455 of yacc.c  */
#line 1175 "parser.y"
    {
       contextTracker.enterLoop();
       ForPrefixInfo* info = new ForPrefixInfo();
       info->cond_start_label = (yyvsp[(5) - (7)].quad);

       // Simple approach like the lecture - just emit one if_eq
       unsigned jump_if_true = nextquad();
       emit_jump(if_eq, (yyvsp[(6) - (7)].exprVal), newexpr_constbool(true), 0);
       
       // Create lists with just this one jump
       info->true_list = newlist(jump_if_true);
       info->false_list = nullptr; // Will be handled by N1
       
       (yyval.forPrefixInfoVal) = info;
     ;}
    break;

  case 98:

/* Line 1455 of yacc.c  */
#line 1199 "parser.y"
    {
       unsigned N1 = (yyvsp[(2) - (7)].quad);
       unsigned N2 = (yyvsp[(5) - (7)].quad);
       unsigned N3 = (yyvsp[(7) - (7)].quad);
       ForPrefixInfo* prefix = (yyvsp[(1) - (7)].forPrefixInfoVal);

       /* 1) true‐branch → start of body = (N2 + 1) */
       backpatch(prefix->true_list, N2 + 1);

       /* 2) false‐exit → nextquad() (fall‐through past loop) */
       /* Add this missing line: */
       backpatch(prefix->false_list, nextquad());
       
       /* The N1 jump is redundant when using make_bool, but we still need to patch it
          to avoid unpatched jumps. Point it to the same place as false_list: */
       patchlabel(N1, nextquad());

       /* 3) loop‐back → re‐evaluate at cond_start_label (M) */
       patchlabel(N2, prefix->cond_start_label);

       /* 4) closure → after the false‐exit quad (N1 + 1) */
       patchlabel(N3, N1 + 1);

       /* 5) break/continue inside the body */
       if ((yyvsp[(6) - (7)].exprVal)) {
         backpatch((yyvsp[(6) - (7)].exprVal)->breaklist,    nextquad());
          backpatch((yyvsp[(6) - (7)].exprVal)->continuelist, N1 + 1);
        delete (yyvsp[(6) - (7)].exprVal)->breaklist; (yyvsp[(6) - (7)].exprVal)->breaklist = nullptr;
        delete (yyvsp[(6) - (7)].exprVal)->continuelist; (yyvsp[(6) - (7)].exprVal)->continuelist = nullptr;
       }

       /* clean up */
       delete prefix->true_list;
       delete prefix->false_list;
       delete prefix;
      contextTracker.exitLoop();
       (yyval.exprVal) = newexpr(nil_e);
       (yyval.exprVal)->nextlist = nullptr;
     ;}
    break;

  case 99:

/* Line 1455 of yacc.c  */
#line 1240 "parser.y"
    {
      if (!contextTracker.isInFunction()) { yyerror("Return outside function"); YYERROR; }
      expr* return_value_expr = (yyvsp[(2) - (3)].exprVal);
      if (return_value_expr && return_value_expr->type == boolexpr_e) {
          return_value_expr = emit_bool(return_value_expr);
      }
      emit(ret, nullptr, nullptr, return_value_expr); // Return value in q.result

      // Emit jump to be patched to funcend
      unsigned jump_to_funcend_quad = nextquad();
     emit_jump(jump, nullptr, nullptr, 0); // Placeholder target

      Symbol* current_func = contextTracker.getCurrentFunctionSymbol();
      if (current_func) {
          if (!current_func->returnExitList) current_func->returnExitList = new quad_list();
          current_func->returnExitList->push_back(jump_to_funcend_quad);
      } else { yyerror("Internal: No current function for return"); }
      (yyval.exprVal) = newexpr(nil_e);
    ;}
    break;

  case 100:

/* Line 1455 of yacc.c  */
#line 1260 "parser.y"
    {
      if (!contextTracker.isInFunction()) { yyerror("Return outside function"); YYERROR; }
      emit(ret, nullptr, nullptr, nullptr);

      unsigned jump_to_funcend_quad = nextquad();
      emit_jump(jump, nullptr, nullptr, 0);

      Symbol* current_func = contextTracker.getCurrentFunctionSymbol();
      if (current_func) {
          if (!current_func->returnExitList) current_func->returnExitList = new quad_list();
          current_func->returnExitList->push_back(jump_to_funcend_quad);
      } else { yyerror("Internal: No current function for return"); }
      (yyval.exprVal) = newexpr(nil_e);
    ;}
    break;

  case 101:

/* Line 1455 of yacc.c  */
#line 1277 "parser.y"
    {
    (yyval.quad) = nextquad();
  ;}
    break;

  case 102:

/* Line 1455 of yacc.c  */
#line 1283 "parser.y"
    {
        (yyval.quad) = nextquad(); // Quad number where this jump will be emitted
        emit_jump(jump, nullptr, nullptr, 0); // Emit placeholder jump
    ;}
    break;



/* Line 1455 of yacc.c  */
#line 3208 "parser.tab.cpp"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;

  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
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

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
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
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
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
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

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

#if !defined(yyoverflow) || YYERROR_VERBOSE
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}



/* Line 1675 of yacc.c  */
#line 1290 "parser.y"


void yyerror(const char* msg) {
    std::cerr << "Error at line " << yylineno << ": " << msg << std::endl;
}

int main(int argc, char *argv[]) {
    symbolTable.setCurrentLine(1);  // Start from line 1
    // Check if a file is provided as a command-line argument
    if (argc > 1) {
        // Open the file specified in the argument
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            std::cerr << "Cannot open file: " << argv[1] << std::endl;
            return 1;  // Return error if file cannot be opened
        }
    } else {
        // If no file provided, use stdin
        yyin = stdin;
    }

    // Debugging: Check if the file was successfully opened
    if (yyin == nullptr) {
        std::cerr << "Error: yyin is null!" << std::endl;
        return 1;
    }

    // Call the Bison-generated parser
    try {
        int result = yyparse();
        if (result != 0) {
            std::cerr << "Parser encountered an error." << std::endl;
        }else {
             printQuads();
        }
    } catch (const std::exception& e) {
        std::cerr << "Caught exception: " << e.what() << std::endl;
    }

    // Close the file if it was opened
    if (yyin != stdin) {
        fclose(yyin);
    }

    return 0;  // Return the result of the parser
}
