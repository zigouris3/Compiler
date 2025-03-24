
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
#include ".../include/symTable.h"
#include "semantics.h"

extern int yylineno;
extern char* yytext;
void yyerror(const char* msg);
extern int yylex();
extern int yyparse();
extern FILE* yyin;

// Global symbol table instance
SymbolTable symbolTable;


/* Line 189 of yacc.c  */
#line 93 "parser.tab.c"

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
     INTEGER = 260,
     FLOAT = 261,
     IF = 262,
     ELSE = 263,
     WHILE = 264,
     FOR = 265,
     FUNCTION = 266,
     RETURN = 267,
     BREAK = 268,
     CONTINUE = 269,
     AND = 270,
     NOT = 271,
     OR = 272,
     LOCAL = 273,
     TRUE = 274,
     FALSE = 275,
     NIL = 276,
     ASSIGN = 277,
     PLUS = 278,
     MINUS = 279,
     MULTI = 280,
     DIV = 281,
     MOD = 282,
     EQUAL = 283,
     NEQUAL = 284,
     INC = 285,
     DEC = 286,
     GT = 287,
     LT = 288,
     GTE = 289,
     LTE = 290,
     LAB = 291,
     RAB = 292,
     LB = 293,
     RB = 294,
     LP = 295,
     RP = 296,
     SEMI = 297,
     COMMA = 298,
     COLON = 299,
     NS = 300,
     DOT = 301,
     DD = 302,
     UMINUS = 303
   };
#endif



#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
{

/* Line 214 of yacc.c  */
#line 20 "parser.y"

    char* str;
    int intval;
    float floatval;
    Symbol* sym;



/* Line 214 of yacc.c  */
#line 186 "parser.tab.c"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 198 "parser.tab.c"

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
#define YYFINAL  68
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   541

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  49
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  29
/* YYNRULES -- Number of rules.  */
#define YYNRULES  87
/* YYNRULES -- Number of states.  */
#define YYNSTATES  173

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   303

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
      45,    46,    47,    48
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     5,     8,     9,    12,    14,    16,    18,
      20,    23,    26,    28,    31,    33,    35,    39,    43,    47,
      51,    55,    59,    63,    67,    71,    75,    79,    83,    87,
      89,    93,    96,    99,   102,   105,   108,   111,   113,   117,
     119,   121,   123,   127,   129,   131,   134,   137,   139,   143,
     148,   152,   157,   162,   165,   172,   174,   176,   180,   186,
     187,   189,   193,   197,   201,   203,   207,   213,   214,   219,
     220,   228,   229,   236,   238,   240,   242,   244,   246,   248,
     249,   251,   255,   263,   269,   275,   285,   289
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      50,     0,    -1,    51,    -1,    52,    51,    -1,    -1,    53,
      42,    -1,    74,    -1,    75,    -1,    76,    -1,    77,    -1,
      13,    42,    -1,    14,    42,    -1,    67,    -1,    69,    42,
      -1,    42,    -1,    55,    -1,    53,    23,    53,    -1,    53,
      24,    53,    -1,    53,    25,    53,    -1,    53,    26,    53,
      -1,    53,    27,    53,    -1,    53,    32,    53,    -1,    53,
      34,    53,    -1,    53,    33,    53,    -1,    53,    35,    53,
      -1,    53,    28,    53,    -1,    53,    29,    53,    -1,    53,
      15,    53,    -1,    53,    17,    53,    -1,    54,    -1,    40,
      53,    41,    -1,    24,    53,    -1,    16,    53,    -1,    30,
      57,    -1,    57,    30,    -1,    31,    57,    -1,    57,    31,
      -1,    56,    -1,    57,    22,    53,    -1,    57,    -1,    59,
      -1,    64,    -1,    40,    69,    41,    -1,    72,    -1,     3,
      -1,    18,     3,    -1,    45,     3,    -1,    58,    -1,    57,
      46,     3,    -1,    57,    38,    53,    39,    -1,    59,    46,
       3,    -1,    59,    38,    53,    39,    -1,    59,    40,    63,
      41,    -1,    57,    60,    -1,    40,    69,    41,    40,    63,
      41,    -1,    61,    -1,    62,    -1,    40,    63,    41,    -1,
      47,     3,    40,    63,    41,    -1,    -1,    53,    -1,    53,
      43,    63,    -1,    38,    63,    39,    -1,    38,    65,    39,
      -1,    66,    -1,    66,    43,    65,    -1,    36,    53,    44,
      53,    37,    -1,    -1,    36,    68,    51,    37,    -1,    -1,
      11,     3,    70,    40,    73,    41,    67,    -1,    -1,    11,
      71,    40,    73,    41,    67,    -1,     5,    -1,     6,    -1,
       4,    -1,    21,    -1,    19,    -1,    20,    -1,    -1,     3,
      -1,     3,    43,    73,    -1,     7,    40,    53,    41,    52,
       8,    52,    -1,     7,    40,    53,    41,    52,    -1,     9,
      40,    53,    41,    52,    -1,    10,    40,    63,    42,    53,
      42,    63,    41,    52,    -1,    12,    53,    42,    -1,    12,
      42,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,    61,    61,    70,    75,    80,    84,    85,    86,    87,
      88,    92,    96,    97,   101,   107,   112,   117,   122,   127,
     132,   137,   142,   147,   152,   157,   162,   167,   172,   177,
     184,   189,   194,   199,   208,   217,   226,   235,   242,   253,
     258,   263,   268,   273,   280,   290,   300,   310,   317,   323,
     329,   335,   343,   352,   361,   369,   373,   379,   385,   392,
     395,   399,   405,   409,   415,   419,   425,   432,   431,   446,
     445,   463,   462,   486,   490,   494,   498,   502,   506,   513,
     516,   525,   536,   540,   546,   552,   558,   562
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "IDENTIFIER", "STRING", "INTEGER",
  "FLOAT", "IF", "ELSE", "WHILE", "FOR", "FUNCTION", "RETURN", "BREAK",
  "CONTINUE", "AND", "NOT", "OR", "LOCAL", "TRUE", "FALSE", "NIL",
  "ASSIGN", "PLUS", "MINUS", "MULTI", "DIV", "MOD", "EQUAL", "NEQUAL",
  "INC", "DEC", "GT", "LT", "GTE", "LTE", "LAB", "RAB", "LB", "RB", "LP",
  "RP", "SEMI", "COMMA", "COLON", "NS", "DOT", "DD", "UMINUS", "$accept",
  "program", "stmt_list", "stmt", "expr", "term", "assignexpr", "primary",
  "lvalue", "member", "call", "callsuffix", "normcall", "methodcall",
  "elist", "objectdef", "indexed", "indexedelem", "block", "$@1",
  "funcdef", "@2", "@3", "const", "idlist", "ifstmt", "whilestmt",
  "forstmt", "returnstmt", 0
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
     295,   296,   297,   298,   299,   300,   301,   302,   303
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    49,    50,    51,    51,    52,    52,    52,    52,    52,
      52,    52,    52,    52,    52,    53,    53,    53,    53,    53,
      53,    53,    53,    53,    53,    53,    53,    53,    53,    53,
      54,    54,    54,    54,    54,    54,    54,    54,    55,    56,
      56,    56,    56,    56,    57,    57,    57,    57,    58,    58,
      58,    58,    59,    59,    59,    60,    60,    61,    62,    63,
      63,    63,    64,    64,    65,    65,    66,    68,    67,    70,
      69,    71,    69,    72,    72,    72,    72,    72,    72,    73,
      73,    73,    74,    74,    75,    76,    77,    77
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     2,     0,     2,     1,     1,     1,     1,
       2,     2,     1,     2,     1,     1,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     1,
       3,     2,     2,     2,     2,     2,     2,     1,     3,     1,
       1,     1,     3,     1,     1,     2,     2,     1,     3,     4,
       3,     4,     4,     2,     6,     1,     1,     3,     5,     0,
       1,     3,     3,     3,     1,     3,     5,     0,     4,     0,
       7,     0,     6,     1,     1,     1,     1,     1,     1,     0,
       1,     3,     7,     5,     5,     9,     3,     2
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       4,    44,    75,    73,    74,     0,     0,     0,    71,     0,
       0,     0,     0,     0,    77,    78,    76,     0,     0,     0,
      67,    59,     0,    14,     0,     0,     2,     4,     0,    29,
      15,    37,    39,    47,    40,    41,    12,     0,    43,     6,
       7,     8,     9,     0,     0,    59,    69,     0,    87,     0,
      10,    11,    32,    45,    31,     0,    33,     0,    35,     4,
       0,    60,     0,     0,    64,     0,     0,    46,     1,     3,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     5,     0,    34,    36,     0,    59,     0,
       0,    53,    55,    56,     0,    59,     0,    13,     0,     0,
       0,     0,    79,    86,     0,     0,     0,    59,    62,    63,
       0,    30,    42,    27,    28,    16,    17,    18,    19,    20,
      25,    26,    21,    23,    22,    24,    38,     0,     0,    48,
       0,     0,     0,    50,     0,     0,     0,    79,    80,     0,
       0,    68,     0,    61,    65,    59,    49,    57,    59,    51,
      52,    83,    84,     0,     0,    79,     0,     0,     0,     0,
       0,    59,     0,    81,    72,    66,    54,    58,    82,     0,
      70,     0,    85
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    25,    26,    27,    61,    29,    30,    31,    32,    33,
      34,    91,    92,    93,    62,    35,    63,    64,    36,    59,
      37,   101,    47,    38,   139,    39,    40,    41,    42
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -153
static const yytype_int16 yypact[] =
{
     134,  -153,  -153,  -153,  -153,   -29,   -22,    -5,    18,   177,
      -3,    19,   230,    34,  -153,  -153,  -153,   230,     2,     2,
    -153,    10,   207,  -153,    50,    67,  -153,   134,   297,  -153,
    -153,  -153,    61,  -153,    11,  -153,  -153,    26,  -153,  -153,
    -153,  -153,  -153,   230,   230,   230,  -153,    45,  -153,   318,
    -153,  -153,  -153,  -153,  -153,    75,    16,    11,    16,   134,
     230,   276,    49,    51,    46,   360,    52,  -153,  -153,  -153,
     230,   230,   230,   230,   230,   230,   230,   230,   230,   230,
     230,   230,   230,  -153,   230,  -153,  -153,   230,   230,    92,
      93,  -153,  -153,  -153,   230,   230,    94,  -153,   381,   402,
      56,    60,   100,  -153,    63,    69,   254,   230,  -153,  -153,
      73,  -153,    70,   493,   480,    -2,    -2,  -153,  -153,  -153,
     506,   506,   232,   232,   232,   232,   465,   423,    71,  -153,
      74,   444,    76,  -153,   134,   134,   230,   100,    72,    85,
      70,  -153,   230,  -153,  -153,   230,  -153,  -153,   230,  -153,
    -153,   108,  -153,   339,    86,   100,   113,    96,    91,   110,
     134,   230,   113,  -153,  -153,  -153,  -153,  -153,  -153,   115,
    -153,   134,  -153
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -153,  -153,   -21,  -102,     0,  -153,  -153,  -153,   -11,  -153,
      47,  -153,  -153,  -153,   -43,  -153,    53,  -153,  -152,  -153,
     -19,  -153,  -153,  -153,  -136,  -153,  -153,  -153,  -153
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1
static const yytype_int16 yytable[] =
{
      28,   154,   100,    66,   164,     1,    69,    56,    58,    49,
     170,    43,    52,     1,     2,     3,     4,    54,    44,   163,
      13,    46,    65,    74,    75,    76,    12,    28,    13,    14,
      15,    16,   151,   152,    17,    45,   104,    53,   105,    50,
      18,    19,    55,    98,    99,   128,    60,    24,    21,    94,
      22,    95,   132,    67,    87,    24,    88,    96,   168,    28,
     106,    51,    89,    90,   143,    57,    57,    68,    97,   172,
     113,   114,   115,   116,   117,   118,   119,   120,   121,   122,
     123,   124,   125,    84,   126,   102,     8,   127,   108,   110,
     109,    85,    86,   112,   131,   129,   130,   133,   136,    87,
     137,    88,   158,   138,   140,   159,   141,    89,    90,    60,
     145,    70,   147,    71,   148,   155,   160,   150,   169,    72,
      73,    74,    75,    76,    77,    78,   156,   162,    79,    80,
      81,    82,   166,   165,    28,    28,   153,     1,     2,     3,
       4,     5,   157,     6,     7,     8,     9,    10,    11,    20,
      12,   167,    13,    14,    15,    16,   171,     0,    17,     0,
      28,     0,     0,   144,    18,    19,     0,     0,     0,     0,
      20,    28,    21,     0,    22,     0,    23,     0,     0,    24,
       1,     2,     3,     4,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    12,     0,    13,    14,    15,    16,     0,
       0,    17,     0,     0,     0,     0,     0,    18,    19,     0,
       1,     2,     3,     4,     0,    21,     0,    22,     8,    48,
       0,     0,    24,    12,     0,    13,    14,    15,    16,     0,
       0,    17,     0,     1,     2,     3,     4,    18,    19,     0,
       0,     0,     0,     0,     0,    21,    12,    22,    13,    14,
      15,    16,    24,     0,    17,    72,    73,    74,    75,    76,
      18,    19,     0,     0,    -1,    -1,    -1,    -1,    21,    70,
      22,    71,     0,     0,     0,    24,     0,    72,    73,    74,
      75,    76,    77,    78,     0,     0,    79,    80,    81,    82,
       0,    70,     0,    71,     0,     0,     0,     0,   142,    72,
      73,    74,    75,    76,    77,    78,     0,     0,    79,    80,
      81,    82,    70,     0,    71,     0,     0,     0,     0,   107,
      72,    73,    74,    75,    76,    77,    78,     0,     0,    79,
      80,    81,    82,    70,     0,    71,     0,     0,     0,    83,
       0,    72,    73,    74,    75,    76,    77,    78,     0,     0,
      79,    80,    81,    82,    70,     0,    71,     0,     0,     0,
     103,     0,    72,    73,    74,    75,    76,    77,    78,     0,
       0,    79,    80,    81,    82,    70,     0,    71,     0,     0,
       0,   161,     0,    72,    73,    74,    75,    76,    77,    78,
       0,     0,    79,    80,    81,    82,    70,     0,    71,     0,
       0,   111,     0,     0,    72,    73,    74,    75,    76,    77,
      78,     0,     0,    79,    80,    81,    82,    70,     0,    71,
       0,     0,   134,     0,     0,    72,    73,    74,    75,    76,
      77,    78,     0,     0,    79,    80,    81,    82,    70,     0,
      71,     0,     0,   135,     0,     0,    72,    73,    74,    75,
      76,    77,    78,     0,     0,    79,    80,    81,    82,    70,
       0,    71,   146,     0,     0,     0,     0,    72,    73,    74,
      75,    76,    77,    78,     0,     0,    79,    80,    81,    82,
      70,     0,    71,   149,     0,     0,     0,     0,    72,    73,
      74,    75,    76,    77,    78,    70,     0,    79,    80,    81,
      82,     0,     0,    72,    73,    74,    75,    76,    77,    78,
       0,     0,    79,    80,    81,    82,    72,    73,    74,    75,
      76,    77,    78,     0,     0,    79,    80,    81,    82,    72,
      73,    74,    75,    76,    -1,    -1,     0,     0,    79,    80,
      81,    82
};

static const yytype_int16 yycheck[] =
{
       0,   137,    45,    22,   156,     3,    27,    18,    19,     9,
     162,    40,    12,     3,     4,     5,     6,    17,    40,   155,
      18,     3,    22,    25,    26,    27,    16,    27,    18,    19,
      20,    21,   134,   135,    24,    40,    55,     3,    59,    42,
      30,    31,    40,    43,    44,    88,    36,    45,    38,    38,
      40,    40,    95,     3,    38,    45,    40,    46,   160,    59,
      60,    42,    46,    47,   107,    18,    19,     0,    42,   171,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,    82,    22,    84,    40,    11,    87,    39,    43,
      39,    30,    31,    41,    94,     3,     3,     3,    42,    38,
      40,    40,   145,     3,    41,   148,    37,    46,    47,    36,
      40,    15,    41,    17,    40,    43,     8,    41,   161,    23,
      24,    25,    26,    27,    28,    29,    41,    41,    32,    33,
      34,    35,    41,    37,   134,   135,   136,     3,     4,     5,
       6,     7,   142,     9,    10,    11,    12,    13,    14,    36,
      16,    41,    18,    19,    20,    21,    41,    -1,    24,    -1,
     160,    -1,    -1,   110,    30,    31,    -1,    -1,    -1,    -1,
      36,   171,    38,    -1,    40,    -1,    42,    -1,    -1,    45,
       3,     4,     5,     6,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    16,    -1,    18,    19,    20,    21,    -1,
      -1,    24,    -1,    -1,    -1,    -1,    -1,    30,    31,    -1,
       3,     4,     5,     6,    -1,    38,    -1,    40,    11,    42,
      -1,    -1,    45,    16,    -1,    18,    19,    20,    21,    -1,
      -1,    24,    -1,     3,     4,     5,     6,    30,    31,    -1,
      -1,    -1,    -1,    -1,    -1,    38,    16,    40,    18,    19,
      20,    21,    45,    -1,    24,    23,    24,    25,    26,    27,
      30,    31,    -1,    -1,    32,    33,    34,    35,    38,    15,
      40,    17,    -1,    -1,    -1,    45,    -1,    23,    24,    25,
      26,    27,    28,    29,    -1,    -1,    32,    33,    34,    35,
      -1,    15,    -1,    17,    -1,    -1,    -1,    -1,    44,    23,
      24,    25,    26,    27,    28,    29,    -1,    -1,    32,    33,
      34,    35,    15,    -1,    17,    -1,    -1,    -1,    -1,    43,
      23,    24,    25,    26,    27,    28,    29,    -1,    -1,    32,
      33,    34,    35,    15,    -1,    17,    -1,    -1,    -1,    42,
      -1,    23,    24,    25,    26,    27,    28,    29,    -1,    -1,
      32,    33,    34,    35,    15,    -1,    17,    -1,    -1,    -1,
      42,    -1,    23,    24,    25,    26,    27,    28,    29,    -1,
      -1,    32,    33,    34,    35,    15,    -1,    17,    -1,    -1,
      -1,    42,    -1,    23,    24,    25,    26,    27,    28,    29,
      -1,    -1,    32,    33,    34,    35,    15,    -1,    17,    -1,
      -1,    41,    -1,    -1,    23,    24,    25,    26,    27,    28,
      29,    -1,    -1,    32,    33,    34,    35,    15,    -1,    17,
      -1,    -1,    41,    -1,    -1,    23,    24,    25,    26,    27,
      28,    29,    -1,    -1,    32,    33,    34,    35,    15,    -1,
      17,    -1,    -1,    41,    -1,    -1,    23,    24,    25,    26,
      27,    28,    29,    -1,    -1,    32,    33,    34,    35,    15,
      -1,    17,    39,    -1,    -1,    -1,    -1,    23,    24,    25,
      26,    27,    28,    29,    -1,    -1,    32,    33,    34,    35,
      15,    -1,    17,    39,    -1,    -1,    -1,    -1,    23,    24,
      25,    26,    27,    28,    29,    15,    -1,    32,    33,    34,
      35,    -1,    -1,    23,    24,    25,    26,    27,    28,    29,
      -1,    -1,    32,    33,    34,    35,    23,    24,    25,    26,
      27,    28,    29,    -1,    -1,    32,    33,    34,    35,    23,
      24,    25,    26,    27,    28,    29,    -1,    -1,    32,    33,
      34,    35
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     3,     4,     5,     6,     7,     9,    10,    11,    12,
      13,    14,    16,    18,    19,    20,    21,    24,    30,    31,
      36,    38,    40,    42,    45,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    64,    67,    69,    72,    74,
      75,    76,    77,    40,    40,    40,     3,    71,    42,    53,
      42,    42,    53,     3,    53,    40,    57,    59,    57,    68,
      36,    53,    63,    65,    66,    53,    69,     3,     0,    51,
      15,    17,    23,    24,    25,    26,    27,    28,    29,    32,
      33,    34,    35,    42,    22,    30,    31,    38,    40,    46,
      47,    60,    61,    62,    38,    40,    46,    42,    53,    53,
      63,    70,    40,    42,    69,    51,    53,    43,    39,    39,
      43,    41,    41,    53,    53,    53,    53,    53,    53,    53,
      53,    53,    53,    53,    53,    53,    53,    53,    63,     3,
       3,    53,    63,     3,    41,    41,    42,    40,     3,    73,
      41,    37,    44,    63,    65,    40,    39,    41,    40,    39,
      41,    52,    52,    53,    73,    43,    41,    53,    63,    63,
       8,    42,    41,    73,    67,    37,    41,    41,    52,    63,
      67,    41,    52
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
#line 62 "parser.y"
    {
                  std::cout << "program -> stmt_list" << std::endl;
                  
                  // At the end of parsing, print the symbol table
                  symbolTable.print();
              ;}
    break;

  case 3:

/* Line 1455 of yacc.c  */
#line 71 "parser.y"
    {
                  std::cout << "stmt_list -> stmt stmt_list" << std::endl;
              ;}
    break;

  case 4:

/* Line 1455 of yacc.c  */
#line 75 "parser.y"
    {
                  std::cout << "stmt_list -> empty" << std::endl;
              ;}
    break;

  case 5:

/* Line 1455 of yacc.c  */
#line 81 "parser.y"
    {
                  std::cout << "stmt -> expr;" << std::endl;
              ;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 89 "parser.y"
    {
                  std::cout << "stmt -> break;" << std::endl;
              ;}
    break;

  case 11:

/* Line 1455 of yacc.c  */
#line 93 "parser.y"
    {
                  std::cout << "stmt -> continue;" << std::endl;
              ;}
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 98 "parser.y"
    {
                  std::cout << "stmt -> funcdef;" << std::endl;
              ;}
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 102 "parser.y"
    {
                  std::cout << "stmt -> ;" << std::endl;
              ;}
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 108 "parser.y"
    {
                  std::cout << "expr -> assignexpr" << std::endl;
                  (yyval.sym) = (yyvsp[(1) - (1)].sym);
              ;}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 113 "parser.y"
    {
                  std::cout << "expr -> expr + expr" << std::endl;
                  (yyval.sym) = nullptr; // For expressions, we're not tracking intermediate symbols
              ;}
    break;

  case 17:

/* Line 1455 of yacc.c  */
#line 118 "parser.y"
    {
                  std::cout << "expr -> expr - expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 18:

/* Line 1455 of yacc.c  */
#line 123 "parser.y"
    {
                  std::cout << "expr -> expr * expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 19:

/* Line 1455 of yacc.c  */
#line 128 "parser.y"
    {
                  std::cout << "expr -> expr / expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 20:

/* Line 1455 of yacc.c  */
#line 133 "parser.y"
    {
                  std::cout << "expr -> expr % expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 21:

/* Line 1455 of yacc.c  */
#line 138 "parser.y"
    {
                  std::cout << "expr -> expr > expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 22:

/* Line 1455 of yacc.c  */
#line 143 "parser.y"
    {
                  std::cout << "expr -> expr >= expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 23:

/* Line 1455 of yacc.c  */
#line 148 "parser.y"
    {
                  std::cout << "expr -> expr < expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 24:

/* Line 1455 of yacc.c  */
#line 153 "parser.y"
    {
                  std::cout << "expr -> expr <= expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 25:

/* Line 1455 of yacc.c  */
#line 158 "parser.y"
    {
                  std::cout << "expr -> expr == expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 26:

/* Line 1455 of yacc.c  */
#line 163 "parser.y"
    {
                  std::cout << "expr -> expr != expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 27:

/* Line 1455 of yacc.c  */
#line 168 "parser.y"
    {
                  std::cout << "expr -> expr and expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 28:

/* Line 1455 of yacc.c  */
#line 173 "parser.y"
    {
                  std::cout << "expr -> expr or expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 29:

/* Line 1455 of yacc.c  */
#line 178 "parser.y"
    {
                  std::cout << "expr -> term" << std::endl;
                  (yyval.sym) = (yyvsp[(1) - (1)].sym);
              ;}
    break;

  case 30:

/* Line 1455 of yacc.c  */
#line 185 "parser.y"
    {
                  std::cout << "term -> ( expr )" << std::endl;
                  (yyval.sym) = (yyvsp[(2) - (3)].sym);
              ;}
    break;

  case 31:

/* Line 1455 of yacc.c  */
#line 190 "parser.y"
    {
                  std::cout << "term -> -expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 32:

/* Line 1455 of yacc.c  */
#line 195 "parser.y"
    {
                  std::cout << "term -> not expr" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 33:

/* Line 1455 of yacc.c  */
#line 200 "parser.y"
    {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, (yyvsp[(2) - (2)].sym), yylineno)) {
                      YYERROR;
                  }
                  std::cout << "term -> ++lvalue" << std::endl;
                  (yyval.sym) = (yyvsp[(2) - (2)].sym);
              ;}
    break;

  case 34:

/* Line 1455 of yacc.c  */
#line 209 "parser.y"
    {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, (yyvsp[(1) - (2)].sym), yylineno)) {
                      YYERROR;
                  }
                  std::cout << "term -> lvalue++" << std::endl;
                  (yyval.sym) = (yyvsp[(1) - (2)].sym);
              ;}
    break;

  case 35:

/* Line 1455 of yacc.c  */
#line 218 "parser.y"
    {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, (yyvsp[(2) - (2)].sym), yylineno)) {
                      YYERROR;
                  }
                  std::cout << "term -> --lvalue" << std::endl;
                  (yyval.sym) = (yyvsp[(2) - (2)].sym);
              ;}
    break;

  case 36:

/* Line 1455 of yacc.c  */
#line 227 "parser.y"
    {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, (yyvsp[(1) - (2)].sym), yylineno)) {
                      YYERROR;
                  }
                  std::cout << "term -> lvalue--" << std::endl;
                  (yyval.sym) = (yyvsp[(1) - (2)].sym);
              ;}
    break;

  case 37:

/* Line 1455 of yacc.c  */
#line 236 "parser.y"
    {
                  std::cout << "term -> primary" << std::endl;
                  (yyval.sym) = (yyvsp[(1) - (1)].sym);
              ;}
    break;

  case 38:

/* Line 1455 of yacc.c  */
#line 243 "parser.y"
    {
                  // Check if lvalue is assignable
                  if (!checkAssignable(symbolTable, (yyvsp[(1) - (3)].sym), yylineno)) {
                      YYERROR;
                  }
                  std::cout << "assignexpr -> lvalue = expr" << std::endl;
                  (yyval.sym) = (yyvsp[(1) - (3)].sym);
              ;}
    break;

  case 39:

/* Line 1455 of yacc.c  */
#line 254 "parser.y"
    {
                  std::cout << "primary -> lvalue" << std::endl;
                  (yyval.sym) = (yyvsp[(1) - (1)].sym);
              ;}
    break;

  case 40:

/* Line 1455 of yacc.c  */
#line 259 "parser.y"
    {
                  std::cout << "primary -> call" << std::endl;
                  (yyval.sym) = (yyvsp[(1) - (1)].sym);
              ;}
    break;

  case 41:

/* Line 1455 of yacc.c  */
#line 264 "parser.y"
    {
                  std::cout << "primary -> objectdef" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 42:

/* Line 1455 of yacc.c  */
#line 269 "parser.y"
    {
                  std::cout << "primary -> ( funcdef )" << std::endl;
                  (yyval.sym) = (yyvsp[(2) - (3)].sym);
              ;}
    break;

  case 43:

/* Line 1455 of yacc.c  */
#line 274 "parser.y"
    {
                  std::cout << "primary -> const" << std::endl;
                  (yyval.sym) = nullptr;
              ;}
    break;

  case 44:

/* Line 1455 of yacc.c  */
#line 281 "parser.y"
    {
                  // Plain identifier reference
                  Symbol* sym = handlePlainIdentifier(symbolTable, (yyvsp[(1) - (1)].str), yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  (yyval.sym) = sym;
                  std::cout << "lvalue -> " << (yyvsp[(1) - (1)].str) << std::endl;
              ;}
    break;

  case 45:

/* Line 1455 of yacc.c  */
#line 291 "parser.y"
    {
                  // Local identifier reference
                  Symbol* sym = handleLocalIdentifier(symbolTable, (yyvsp[(2) - (2)].str), yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  (yyval.sym) = sym;
                  std::cout << "lvalue -> local " << (yyvsp[(2) - (2)].str) << std::endl;
              ;}
    break;

  case 46:

/* Line 1455 of yacc.c  */
#line 301 "parser.y"
    {
                  // Global identifier reference
                  Symbol* sym = handleGlobalIdentifier(symbolTable, (yyvsp[(2) - (2)].str), yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  (yyval.sym) = sym;
                  std::cout << "lvalue -> :: " << (yyvsp[(2) - (2)].str) << std::endl;
              ;}
    break;

  case 47:

/* Line 1455 of yacc.c  */
#line 311 "parser.y"
    {
                  std::cout << "lvalue -> member" << std::endl;
                  (yyval.sym) = (yyvsp[(1) - (1)].sym);
              ;}
    break;

  case 48:

/* Line 1455 of yacc.c  */
#line 318 "parser.y"
    {
                  std::cout << "member -> lvalue . " << (yyvsp[(3) - (3)].str) << std::endl;
                  // For now, just pass through the lvalue symbol
                  (yyval.sym) = (yyvsp[(1) - (3)].sym);
              ;}
    break;

  case 49:

/* Line 1455 of yacc.c  */
#line 324 "parser.y"
    {
                  std::cout << "member -> lvalue [ expr ]" << std::endl;
                  // For now, just pass through the lvalue symbol
                  (yyval.sym) = (yyvsp[(1) - (4)].sym);
              ;}
    break;

  case 50:

/* Line 1455 of yacc.c  */
#line 330 "parser.y"
    {
                  std::cout << "member -> call . " << (yyvsp[(3) - (3)].str) << std::endl;
                  // For now, just pass through the call symbol
                  (yyval.sym) = (yyvsp[(1) - (3)].sym);
              ;}
    break;

  case 51:

/* Line 1455 of yacc.c  */
#line 336 "parser.y"
    {
                  std::cout << "member -> call [ expr ]" << std::endl;
                  // For now, just pass through the call symbol
                  (yyval.sym) = (yyvsp[(1) - (4)].sym);
              ;}
    break;

  case 52:

/* Line 1455 of yacc.c  */
#line 344 "parser.y"
    {
                  // Check if the call expression is a function
                  if (!checkCallable(symbolTable, (yyvsp[(1) - (4)].sym), yylineno)) {
                      YYERROR;
                  }
                  std::cout << "call -> call ( elist )" << std::endl;
                  (yyval.sym) = (yyvsp[(1) - (4)].sym);
              ;}
    break;

  case 53:

/* Line 1455 of yacc.c  */
#line 353 "parser.y"
    {
                  // Check if lvalue is callable
                  if (!checkCallable(symbolTable, (yyvsp[(1) - (2)].sym), yylineno)) {
                      YYERROR;
                  }
                  std::cout << "call -> lvalue callsuffix" << std::endl;
                  (yyval.sym) = (yyvsp[(1) - (2)].sym);
              ;}
    break;

  case 54:

/* Line 1455 of yacc.c  */
#line 362 "parser.y"
    {
                  // Anonymous function call
                  std::cout << "call -> ( funcdef ) ( elist )" << std::endl;
                  (yyval.sym) = (yyvsp[(2) - (6)].sym);
              ;}
    break;

  case 55:

/* Line 1455 of yacc.c  */
#line 370 "parser.y"
    {
                  std::cout << "callsuffix -> normcall" << std::endl;
              ;}
    break;

  case 56:

/* Line 1455 of yacc.c  */
#line 374 "parser.y"
    {
                  std::cout << "callsuffix -> methodcall" << std::endl;
              ;}
    break;

  case 57:

/* Line 1455 of yacc.c  */
#line 380 "parser.y"
    {
                  std::cout << "normcall -> ( elist )" << std::endl;
              ;}
    break;

  case 58:

/* Line 1455 of yacc.c  */
#line 386 "parser.y"
    {
                  std::cout << "methodcall -> .. " << (yyvsp[(2) - (5)].str) << " ( elist )" << std::endl;
              ;}
    break;

  case 59:

/* Line 1455 of yacc.c  */
#line 392 "parser.y"
    {
                  std::cout << "elist -> empty" << std::endl;
              ;}
    break;

  case 60:

/* Line 1455 of yacc.c  */
#line 396 "parser.y"
    {
                  std::cout << "elist -> expr" << std::endl;
              ;}
    break;

  case 61:

/* Line 1455 of yacc.c  */
#line 400 "parser.y"
    {
                  std::cout << "elist -> expr , elist" << std::endl;
              ;}
    break;

  case 62:

/* Line 1455 of yacc.c  */
#line 406 "parser.y"
    {
                  std::cout << "objectdef -> [ elist ]" << std::endl;
              ;}
    break;

  case 63:

/* Line 1455 of yacc.c  */
#line 410 "parser.y"
    {
                  std::cout << "objectdef -> [ indexed ]" << std::endl;
              ;}
    break;

  case 64:

/* Line 1455 of yacc.c  */
#line 416 "parser.y"
    {
                  std::cout << "indexed -> indexedelem" << std::endl;
              ;}
    break;

  case 65:

/* Line 1455 of yacc.c  */
#line 420 "parser.y"
    {
                  std::cout << "indexed -> indexedelem , indexed" << std::endl;
              ;}
    break;

  case 66:

/* Line 1455 of yacc.c  */
#line 426 "parser.y"
    {
                  std::cout << "indexedelem -> { expr : expr }" << std::endl;
              ;}
    break;

  case 67:

/* Line 1455 of yacc.c  */
#line 432 "parser.y"
    {
                  // Enter a new non-function scope
                  symbolTable.enterScope(false);
                  std::cout << "block -> { (enter scope)" << std::endl;
              ;}
    break;

  case 68:

/* Line 1455 of yacc.c  */
#line 438 "parser.y"
    {
                  // Exit the scope when leaving the block
                  symbolTable.exitScope();
                  std::cout << "block -> { stmt_list } (exit scope)" << std::endl;
              ;}
    break;

  case 69:

/* Line 1455 of yacc.c  */
#line 446 "parser.y"
    {
                  // Handle function definition start
                  Symbol* sym = handleFunctionDefinition(symbolTable, (yyvsp[(2) - (2)].str), yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  (yyval.sym) = sym;  // Save function symbol for later
              ;}
    break;

  case 70:

/* Line 1455 of yacc.c  */
#line 456 "parser.y"
    {
                  // Exit function scope after processing the function body
                  symbolTable.exitScope();
                  (yyval.sym) = (yyvsp[(3) - (7)].sym);  // Use the saved function symbol
                  std::cout << "funcdef -> function " << (yyvsp[(2) - (7)].str) << " ( idlist ) block" << std::endl;
              ;}
    break;

  case 71:

/* Line 1455 of yacc.c  */
#line 463 "parser.y"
    {
                  // Generate a unique name for anonymous function
                  static int anonymousFuncCounter = 0;
                  char uniqueName[32];
                  sprintf(uniqueName, "$_f%d", anonymousFuncCounter++);
                  
                  // Handle anonymous function definition
                  Symbol* sym = handleFunctionDefinition(symbolTable, uniqueName, yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  (yyval.sym) = sym;  // Save function symbol for later
              ;}
    break;

  case 72:

/* Line 1455 of yacc.c  */
#line 478 "parser.y"
    {
                  // Exit function scope after processing the function body
                  symbolTable.exitScope();
                  (yyval.sym) = (yyvsp[(2) - (6)].sym);  // Use the saved function symbol
                  std::cout << "funcdef -> function ( idlist ) block" << std::endl;
              ;}
    break;

  case 73:

/* Line 1455 of yacc.c  */
#line 487 "parser.y"
    {
                  std::cout << "const -> " << (yyvsp[(1) - (1)].intval) << std::endl;
              ;}
    break;

  case 74:

/* Line 1455 of yacc.c  */
#line 491 "parser.y"
    {
                  std::cout << "const -> " << (yyvsp[(1) - (1)].floatval) << std::endl;
              ;}
    break;

  case 75:

/* Line 1455 of yacc.c  */
#line 495 "parser.y"
    {
                  std::cout << "const -> " << (yyvsp[(1) - (1)].str) << std::endl;
              ;}
    break;

  case 76:

/* Line 1455 of yacc.c  */
#line 499 "parser.y"
    {
                  std::cout << "const -> nil" << std::endl;
              ;}
    break;

  case 77:

/* Line 1455 of yacc.c  */
#line 503 "parser.y"
    {
                  std::cout << "const -> true" << std::endl;
              ;}
    break;

  case 78:

/* Line 1455 of yacc.c  */
#line 507 "parser.y"
    {
                  std::cout << "const -> false" << std::endl;
              ;}
    break;

  case 79:

/* Line 1455 of yacc.c  */
#line 513 "parser.y"
    {
                  std::cout << "idlist -> empty" << std::endl;
              ;}
    break;

  case 80:

/* Line 1455 of yacc.c  */
#line 517 "parser.y"
    {
                  // First formal parameter
                  Symbol* sym = handleFormalParameter(symbolTable, (yyvsp[(1) - (1)].str), yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  std::cout << "idlist -> " << (yyvsp[(1) - (1)].str) << std::endl;
              ;}
    break;

  case 81:

/* Line 1455 of yacc.c  */
#line 526 "parser.y"
    {
                  // Formal parameter followed by more parameters
                  Symbol* sym = handleFormalParameter(symbolTable, (yyvsp[(1) - (3)].str), yylineno);
                  if (!sym) {
                      YYERROR;
                  }
                  std::cout << "idlist -> " << (yyvsp[(1) - (3)].str) << ", idlist" << std::endl;
              ;}
    break;

  case 82:

/* Line 1455 of yacc.c  */
#line 537 "parser.y"
    {
                  std::cout << "ifstmt -> if ( expr ) stmt else stmt" << std::endl;
              ;}
    break;

  case 83:

/* Line 1455 of yacc.c  */
#line 541 "parser.y"
    {
                  std::cout << "ifstmt -> if ( expr ) stmt" << std::endl;
              ;}
    break;

  case 84:

/* Line 1455 of yacc.c  */
#line 547 "parser.y"
    {
                  std::cout << "whilestmt -> while ( expr ) stmt" << std::endl;
              ;}
    break;

  case 85:

/* Line 1455 of yacc.c  */
#line 553 "parser.y"
    {
                  std::cout << "forstmt -> for ( elist ; expr ; elist ) stmt" << std::endl;
              ;}
    break;

  case 86:

/* Line 1455 of yacc.c  */
#line 559 "parser.y"
    {
                  std::cout << "returnstmt -> return expr;" << std::endl;
              ;}
    break;

  case 87:

/* Line 1455 of yacc.c  */
#line 563 "parser.y"
    {
                  std::cout << "returnstmt -> return;" << std::endl;
              ;}
    break;



/* Line 1455 of yacc.c  */
#line 2472 "parser.tab.c"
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
#line 568 "parser.y"


void yyerror(const char* msg) {
    std::cerr << "Error at line " << yylineno << ": " << msg << std::endl;
}

int main(int argc, char *argv[]) {
    symbolTable.setCurrentLine(1);  // Start from line 1
    
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            std::cerr << "Cannot open file: " << argv[1] << std::endl;
            return 1;
        }
    } else {
        yyin = stdin;
    }
    
    int result = yyparse();
    
    if (yyin != stdin) {
        fclose(yyin);
    }
    
    return result;
}
