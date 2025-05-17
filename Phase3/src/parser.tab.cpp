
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
    



/* Line 214 of yacc.c  */
#line 205 "parser.tab.cpp"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 217 "parser.tab.cpp"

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
#define YYFINAL  76
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   326

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  58
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  41
/* YYNRULES -- Number of rules.  */
#define YYNRULES  99
/* YYNRULES -- Number of states.  */
#define YYNSTATES  188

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
      48,    50,    55,    57,    61,    65,    67,    71,    75,    79,
      83,    85,    89,    93,    95,    99,   103,   107,   109,   112,
     115,   118,   121,   124,   127,   129,   131,   133,   135,   139,
     143,   145,   147,   150,   153,   155,   159,   163,   168,   173,
     178,   185,   186,   188,   190,   194,   197,   201,   205,   207,
     211,   213,   217,   223,   224,   229,   235,   241,   244,   246,
     250,   252,   254,   256,   258,   260,   262,   263,   265,   269,
     276,   286,   288,   292,   297,   298,   299,   314,   318,   321
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      59,     0,    -1,    60,    -1,    61,    98,    60,    -1,    -1,
      62,    50,    -1,    90,    -1,    93,    -1,    94,    -1,    97,
      -1,    21,    50,    -1,    22,    50,    -1,    82,    -1,    84,
      -1,    50,    -1,    63,    -1,    64,    -1,    72,    30,    62,
      -1,    65,    -1,    64,    25,    98,    65,    -1,    66,    -1,
      65,    23,    98,    66,    -1,    67,    -1,    66,    36,    67,
      -1,    66,    37,    67,    -1,    68,    -1,    67,    41,    68,
      -1,    67,    43,    68,    -1,    67,    40,    68,    -1,    67,
      42,    68,    -1,    69,    -1,    68,    31,    69,    -1,    68,
      32,    69,    -1,    70,    -1,    69,    33,    70,    -1,    69,
      34,    70,    -1,    69,    35,    70,    -1,    71,    -1,    24,
      70,    -1,    32,    70,    -1,    38,    72,    -1,    72,    38,
      -1,    39,    72,    -1,    72,    39,    -1,    72,    -1,    74,
      -1,    75,    -1,    78,    -1,    48,    62,    49,    -1,    48,
      84,    49,    -1,    88,    -1,     3,    -1,    26,     3,    -1,
      53,     3,    -1,    73,    -1,    72,    54,     3,    -1,    73,
      54,     3,    -1,    72,    46,    62,    47,    -1,    73,    46,
      62,    47,    -1,    71,    48,    76,    49,    -1,    71,    55,
       3,    48,    76,    49,    -1,    -1,    77,    -1,    62,    -1,
      77,    51,    62,    -1,    46,    47,    -1,    46,    79,    47,
      -1,    46,    80,    47,    -1,    62,    -1,    79,    51,    62,
      -1,    81,    -1,    80,    51,    81,    -1,    44,    62,    52,
      62,    45,    -1,    -1,    44,    83,    60,    45,    -1,    85,
      48,    89,    49,    87,    -1,    86,    48,    89,    49,    87,
      -1,    19,     3,    -1,    19,    -1,    44,    60,    45,    -1,
      13,    -1,    14,    -1,     4,    -1,    29,    -1,    27,    -1,
      28,    -1,    -1,     3,    -1,     3,    51,    89,    -1,    15,
      48,    62,    49,    98,    61,    -1,    15,    48,    62,    49,
      98,    61,    16,    98,    61,    -1,    17,    -1,    48,    62,
      49,    -1,    91,    92,    98,    61,    -1,    -1,    -1,    18,
      48,    76,    50,    98,    62,    50,    95,    98,    76,    49,
      96,    98,    61,    -1,    20,    62,    50,    -1,    20,    50,
      -1,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,    90,    90,    97,   105,   111,   116,   120,   124,   128,
     131,   142,   153,   157,   161,   166,   167,   170,   203,   204,
     222,   223,   241,   242,   243,   246,   247,   248,   249,   250,
     253,   254,   260,   268,   269,   275,   281,   289,   296,   316,
     322,   336,   359,   360,   364,   365,   366,   367,   368,   369,
     370,   407,   413,   419,   425,   431,   439,   445,   451,   462,
     491,   525,   528,   532,   539,   555,   561,   580,   602,   606,
     620,   624,   639,   647,   646,   659,   677,   694,   711,   730,
     742,   743,   744,   745,   746,   747,   751,   753,   762,   777,
     788,   853,   856,   872,   929,   937,   926,   971,   983,   997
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
  "relational_expr", "additive_expr", "multiplicative_expr", "unary_expr",
  "primary", "lvalue", "member", "normal_call", "method_call", "elist",
  "expr_list", "objectdef", "table_initializers", "indexed_initializers",
  "single_indexed_init", "block", "$@1", "funcdef", "funcdef_head_named",
  "funcdef_head_anon", "function_body", "const", "idlist", "ifstmt",
  "whilestart", "whilecond", "whilestmt", "forstmt", "$@2", "$@3",
  "returnstmt", "M", 0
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
      70,    70,    70,    70,    71,    71,    71,    71,    71,    71,
      71,    72,    72,    72,    72,    73,    73,    73,    73,    74,
      75,    76,    76,    77,    77,    78,    78,    78,    79,    79,
      80,    80,    81,    83,    82,    84,    84,    85,    86,    87,
      88,    88,    88,    88,    88,    88,    89,    89,    89,    90,
      90,    91,    92,    93,    95,    96,    94,    97,    97,    98
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     3,     0,     2,     1,     1,     1,     1,
       2,     2,     1,     1,     1,     1,     1,     3,     1,     4,
       1,     4,     1,     3,     3,     1,     3,     3,     3,     3,
       1,     3,     3,     1,     3,     3,     3,     1,     2,     2,
       2,     2,     2,     2,     1,     1,     1,     1,     3,     3,
       1,     1,     2,     2,     1,     3,     3,     4,     4,     4,
       6,     0,     1,     1,     3,     2,     3,     3,     1,     3,
       1,     3,     5,     0,     4,     5,     5,     2,     1,     3,
       1,     1,     1,     1,     1,     1,     0,     1,     3,     6,
       9,     1,     3,     4,     0,     0,    14,     3,     2,     0
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       4,    51,    82,    80,    81,     0,    91,     0,    78,     0,
       0,     0,     0,     0,    84,    85,    83,     0,     0,     0,
      73,     0,     0,    14,     0,     0,     2,    99,     0,    15,
      16,    18,    20,    22,    25,    30,    33,    37,    44,    54,
      45,    46,    47,    12,    13,     0,     0,    50,     6,     0,
       7,     8,     9,     0,    61,    77,    98,     0,    10,    11,
      38,    44,    52,    39,    40,    42,     4,     0,    65,    68,
       0,     0,    70,     0,     0,    53,     1,     4,     5,    99,
      99,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    61,     0,     0,    41,    43,     0,     0,     0,
       0,    86,    86,     0,    99,     0,    63,     0,    62,    97,
       0,     0,    66,     0,    67,     0,    48,    49,     3,     0,
       0,    23,    24,    28,    26,    29,    27,    31,    32,    34,
      35,    36,     0,     0,    17,     0,    55,     0,    56,    87,
       0,     0,     0,     0,    99,    99,     0,    74,     0,    69,
      71,    19,    21,    59,    61,    57,    58,    86,     0,     0,
      92,    93,     0,     0,    64,     0,     0,    88,     4,    75,
      76,    89,     0,    72,    60,     0,    99,    94,    79,     0,
      99,    90,    61,     0,    95,    99,     0,    96
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,   107,   108,
      42,    70,    71,    72,    43,    66,    44,    45,    46,   169,
      47,   140,    48,    49,   104,    50,    51,   180,   185,    52,
      77
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -133
static const yytype_int16 yypact[] =
{
     138,  -133,  -133,  -133,  -133,   -23,  -133,   -14,    25,   213,
      13,    19,   273,    56,  -133,  -133,  -133,   273,     0,     0,
    -133,   176,   243,  -133,    81,    89,  -133,  -133,    41,  -133,
      68,    75,   -27,     9,     5,    22,  -133,   -17,    -6,   -32,
    -133,  -133,  -133,  -133,  -133,    51,    52,  -133,  -133,    53,
    -133,  -133,  -133,   273,   273,  -133,  -133,    55,  -133,  -133,
    -133,   -19,  -133,  -133,   -25,   -25,   138,   273,  -133,  -133,
      -8,    -5,  -133,    54,    58,  -133,  -133,   138,  -133,  -133,
    -133,   273,   273,   273,   273,   273,   273,   273,   273,   273,
     273,   273,   273,    99,   273,  -133,  -133,   273,   107,   273,
     108,   109,   109,   273,  -133,    65,  -133,    66,    64,  -133,
      73,    67,  -133,   273,  -133,    76,  -133,  -133,  -133,   273,
     273,     9,     9,     5,     5,     5,     5,    22,    22,  -133,
    -133,  -133,    72,    77,  -133,    79,  -133,    80,  -133,    78,
      74,    82,    83,   138,  -133,  -133,   273,  -133,   273,  -133,
    -133,    75,   -27,  -133,   273,  -133,  -133,   109,    84,    84,
    -133,  -133,   138,   273,  -133,    85,    86,  -133,   138,  -133,
    -133,   117,    88,  -133,  -133,    91,  -133,  -133,  -133,   138,
    -133,  -133,   273,    94,  -133,  -133,   138,  -133
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -133,  -133,   -62,  -132,    -9,  -133,  -133,    15,     4,   -20,
     -18,    -1,     6,  -133,   -11,  -133,  -133,  -133,   -90,  -133,
    -133,  -133,  -133,    29,  -133,  -133,   118,  -133,  -133,   -13,
    -133,   -97,  -133,  -133,  -133,  -133,  -133,  -133,  -133,  -133,
     -63
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1
static const yytype_uint8 yytable[] =
{
      57,    61,   132,     1,   110,   141,    61,    64,    65,    81,
      82,   161,    69,    73,    99,   118,   119,   120,    60,    95,
      96,    97,   100,    63,    94,    53,    13,    97,    55,    98,
     171,    92,    95,    96,    54,    98,    87,    88,    93,   112,
      97,   143,   114,   113,   105,   106,   115,   181,    98,    83,
      84,    85,    86,    24,   187,    89,    90,    91,   111,    62,
     167,   121,   122,    58,   166,   123,   124,   125,   126,    59,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,   162,   163,   106,    75,   134,   127,   128,   135,    76,
     137,    78,   183,    79,   142,   129,   130,   131,    80,   101,
     102,   103,   133,   116,   149,   109,   175,   117,    61,    61,
     136,   138,   139,   179,   144,   146,   145,   182,   147,   148,
      67,   153,   186,   158,   152,   154,   155,   156,   168,   157,
     173,   159,   160,   176,   151,   174,   178,   164,   177,   165,
      74,     1,     2,   184,   150,   106,   170,     0,     0,     0,
       0,     3,     4,     5,   172,     6,     7,     8,     9,    10,
      11,     0,    12,     0,    13,    14,    15,    16,     0,     0,
      17,     0,     0,   106,     0,     0,    18,    19,     0,     1,
       2,     0,    20,     0,    21,     0,    22,     0,    23,     3,
       4,    24,     0,     0,     0,     0,     0,     0,     0,     0,
      12,     0,    13,    14,    15,    16,     0,     0,    17,     0,
       0,     0,     0,     0,    18,    19,     1,     2,     0,     0,
      67,     0,    21,    68,    22,     0,     3,     4,     0,    24,
       0,     0,     0,     0,     0,     0,     0,    12,     0,    13,
      14,    15,    16,     0,     0,    17,     1,     2,     0,     0,
       0,    18,    19,     0,     0,     0,     3,     4,     0,    21,
       0,    22,     8,    56,     0,     0,    24,    12,     0,    13,
      14,    15,    16,     0,     0,    17,     1,     2,     0,     0,
       0,    18,    19,     0,     0,     0,     3,     4,     0,    21,
       0,    22,     0,     0,     0,     0,    24,    12,     0,    13,
      14,    15,    16,     0,     0,    17,     0,     0,     0,     0,
       0,    18,    19,     0,     0,     0,     0,     0,     0,    21,
       0,    22,     0,     0,     0,     0,    24
};

static const yytype_int16 yycheck[] =
{
       9,    12,    92,     3,    66,   102,    17,    18,    19,    36,
      37,   143,    21,    22,    46,    77,    79,    80,    12,    38,
      39,    46,    54,    17,    30,    48,    26,    46,     3,    54,
     162,    48,    38,    39,    48,    54,    31,    32,    55,    47,
      46,   104,    47,    51,    53,    54,    51,   179,    54,    40,
      41,    42,    43,    53,   186,    33,    34,    35,    67,     3,
     157,    81,    82,    50,   154,    83,    84,    85,    86,    50,
      81,    82,    83,    84,    85,    86,    87,    88,    89,    90,
      91,   144,   145,    92,     3,    94,    87,    88,    97,     0,
      99,    50,   182,    25,   103,    89,    90,    91,    23,    48,
      48,    48,     3,    49,   113,    50,   168,    49,   119,   120,
       3,     3,     3,   176,    49,    51,    50,   180,    45,    52,
      44,    49,   185,    49,   120,    48,    47,    47,    44,    51,
      45,    49,    49,    16,   119,    49,    45,   146,    50,   148,
      22,     3,     4,    49,   115,   154,   159,    -1,    -1,    -1,
      -1,    13,    14,    15,   163,    17,    18,    19,    20,    21,
      22,    -1,    24,    -1,    26,    27,    28,    29,    -1,    -1,
      32,    -1,    -1,   182,    -1,    -1,    38,    39,    -1,     3,
       4,    -1,    44,    -1,    46,    -1,    48,    -1,    50,    13,
      14,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      24,    -1,    26,    27,    28,    29,    -1,    -1,    32,    -1,
      -1,    -1,    -1,    -1,    38,    39,     3,     4,    -1,    -1,
      44,    -1,    46,    47,    48,    -1,    13,    14,    -1,    53,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    24,    -1,    26,
      27,    28,    29,    -1,    -1,    32,     3,     4,    -1,    -1,
      -1,    38,    39,    -1,    -1,    -1,    13,    14,    -1,    46,
      -1,    48,    19,    50,    -1,    -1,    53,    24,    -1,    26,
      27,    28,    29,    -1,    -1,    32,     3,     4,    -1,    -1,
      -1,    38,    39,    -1,    -1,    -1,    13,    14,    -1,    46,
      -1,    48,    -1,    -1,    -1,    -1,    53,    24,    -1,    26,
      27,    28,    29,    -1,    -1,    32,    -1,    -1,    -1,    -1,
      -1,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    46,
      -1,    48,    -1,    -1,    -1,    -1,    53
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     3,     4,    13,    14,    15,    17,    18,    19,    20,
      21,    22,    24,    26,    27,    28,    29,    32,    38,    39,
      44,    46,    48,    50,    53,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    71,    72,    73,
      74,    75,    78,    82,    84,    85,    86,    88,    90,    91,
      93,    94,    97,    48,    48,     3,    50,    62,    50,    50,
      70,    72,     3,    70,    72,    72,    83,    44,    47,    62,
      79,    80,    81,    62,    84,     3,     0,    98,    50,    25,
      23,    36,    37,    40,    41,    42,    43,    31,    32,    33,
      34,    35,    48,    55,    30,    38,    39,    46,    54,    46,
      54,    48,    48,    48,    92,    62,    62,    76,    77,    50,
      60,    62,    47,    51,    47,    51,    49,    49,    60,    98,
      98,    67,    67,    68,    68,    68,    68,    69,    69,    70,
      70,    70,    76,     3,    62,    62,     3,    62,     3,     3,
      89,    89,    62,    98,    49,    50,    51,    45,    52,    62,
      81,    65,    66,    49,    48,    47,    47,    51,    49,    49,
      49,    61,    98,    98,    62,    62,    76,    89,    44,    87,
      87,    61,    62,    45,    49,    60,    16,    50,    45,    98,
      95,    61,    98,    76,    49,    96,    98,    61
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
#line 91 "parser.y"
    {
                 //symbolTable.print();
              ;}
    break;

  case 3:

/* Line 1455 of yacc.c  */
#line 98 "parser.y"
    {
                if ((yyvsp[(1) - (3)].exprVal)) backpatch((yyvsp[(1) - (3)].exprVal)->nextlist, (yyvsp[(2) - (3)].quad)); // Patch prev_stmt's fall-through/exits to start of next
                (yyval.exprVal) = newexpr(nil_e);
                if ((yyvsp[(3) - (3)].exprVal)) (yyval.exprVal)->nextlist = (yyvsp[(3) - (3)].exprVal)->nextlist; // Overall nextlist is from the tail
                else (yyval.exprVal)->nextlist = nullptr;
              ;}
    break;

  case 4:

/* Line 1455 of yacc.c  */
#line 105 "parser.y"
    {
                 (yyval.exprVal) = newexpr(nil_e);
                 (yyval.exprVal)->nextlist = nullptr;
              ;}
    break;

  case 5:

/* Line 1455 of yacc.c  */
#line 111 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = newexpr(nil_e);
                  // No nextlist needs to be added here
                ;}
    break;

  case 6:

/* Line 1455 of yacc.c  */
#line 116 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from ifstmt
                ;}
    break;

  case 7:

/* Line 1455 of yacc.c  */
#line 120 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from whilestmt
                ;}
    break;

  case 8:

/* Line 1455 of yacc.c  */
#line 124 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from forstmt
                ;}
    break;

  case 9:

/* Line 1455 of yacc.c  */
#line 128 "parser.y"
    {
                  (yyval.exprVal) = newexpr(nil_e);  // No nextlist needed for return
                ;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 132 "parser.y"
    {
                resettemp();
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno << ": 'break' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
                   (yyval.exprVal) = newexpr(nil_e);
                  (yyval.exprVal)->breaklist = newlist(nextquad());
                  emit(jump, nullptr, nullptr, nullptr);
              ;}
    break;

  case 11:

/* Line 1455 of yacc.c  */
#line 143 "parser.y"
    {
                resettemp();
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno << ": 'continue' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
                  (yyval.exprVal) = newexpr(nil_e);
                  (yyval.exprVal)->continuelist = newlist(nextquad());
                  emit(jump, nullptr, nullptr, nullptr);
              ;}
    break;

  case 12:

/* Line 1455 of yacc.c  */
#line 153 "parser.y"
    {
                resettemp();
                (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from block
              ;}
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 157 "parser.y"
    {
                resettemp();
                (yyval.exprVal) = newexpr(nil_e);  // Function definitions don't need a nextlist
              ;}
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 161 "parser.y"
    {
                resettemp();
                (yyval.exprVal) = newexpr(nil_e);  // Empty statements don't need a nextlist
              ;}
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 166 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 167 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 17:

/* Line 1455 of yacc.c  */
#line 171 "parser.y"
    { // Your full corrected assignexpr action
                    if (!checkAssignable(symbolTable, (yyvsp[(1) - (3)].exprVal)->sym, yylineno)) YYERROR;
                    expr* rhs_evaluated = (yyvsp[(3) - (3)].exprVal);
                    if (rhs_evaluated && rhs_evaluated->type == boolexpr_e) {
                        rhs_evaluated = emit_bool(rhs_evaluated);
                    }

                    if (!(yyvsp[(1) - (3)].exprVal)) { yyerror("LHS of assignment is null"); (yyval.exprVal) = nullptr; }
                    else if ((yyvsp[(1) - (3)].exprVal)->type == tableitem_e) {
                        if ((yyvsp[(1) - (3)].exprVal)->index && rhs_evaluated) emit(tablesetelem, (yyvsp[(1) - (3)].exprVal)->index, rhs_evaluated, (yyvsp[(1) - (3)].exprVal));
                        else if (!(yyvsp[(1) - (3)].exprVal)->index) yyerror("Table item assignment missing index");
                        else if (!rhs_evaluated) yyerror("RHS of table item assignment is null");

                        expr* chain_temp_for_table_assign = newtemp();
                        if (rhs_evaluated && chain_temp_for_table_assign) {
                            emit(assign, rhs_evaluated, nullptr, chain_temp_for_table_assign);
                        } else if (!chain_temp_for_table_assign) { YYERROR; /* newtemp failed */ }
                        (yyval.exprVal) = chain_temp_for_table_assign;

                    } else { // Simple variable
                        if (rhs_evaluated) emit(assign, rhs_evaluated, nullptr, (yyvsp[(1) - (3)].exprVal));
                        else yyerror("RHS of assignment is null");

                        expr* chain_temp = newtemp();
                        if (chain_temp && (yyvsp[(1) - (3)].exprVal)) emit(assign, (yyvsp[(1) - (3)].exprVal), nullptr, chain_temp);
                        else if (!chain_temp) { YYERROR; /* newtemp failed */ }
                        (yyval.exprVal) = chain_temp;
                    }
                ;}
    break;

  case 18:

/* Line 1455 of yacc.c  */
#line 203 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 19:

/* Line 1455 of yacc.c  */
#line 205 "parser.y"
    {
                      expr* lhs_eval = ((yyvsp[(1) - (4)].exprVal) && (yyvsp[(1) - (4)].exprVal)->type == boolexpr_e ? (yyvsp[(1) - (4)].exprVal) : make_bool((yyvsp[(1) - (4)].exprVal)));
                      expr* rhs_eval = ((yyvsp[(4) - (4)].exprVal) && (yyvsp[(4) - (4)].exprVal)->type == boolexpr_e ? (yyvsp[(4) - (4)].exprVal) : make_bool((yyvsp[(4) - (4)].exprVal)));

                      if (!lhs_eval || !rhs_eval) { yyerror("Invalid operands for OR"); (yyval.exprVal) = nullptr; }
                      else {
                          backpatch(lhs_eval->falselist, (yyvsp[(3) - (4)].quad));
                          (yyval.exprVal) = newexpr(boolexpr_e);
                          (yyval.exprVal)->truelist  = merge(lhs_eval->truelist, rhs_eval->truelist);
                          (yyval.exprVal)->falselist = rhs_eval->falselist;
                          if (rhs_eval != (yyvsp[(4) - (4)].exprVal) && rhs_eval) { if(rhs_eval->falselist) delete rhs_eval->falselist; /* free_expr(rhs_eval); */ }
                          else if (rhs_eval) { rhs_eval->falselist = nullptr; }
                          if (lhs_eval != (yyvsp[(1) - (4)].exprVal) && lhs_eval) { /* if make_bool created new, manage its original lists/node */ }
                      }
                  ;}
    break;

  case 20:

/* Line 1455 of yacc.c  */
#line 222 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 21:

/* Line 1455 of yacc.c  */
#line 224 "parser.y"
    {
                      expr* lhs_eval = ((yyvsp[(1) - (4)].exprVal) && (yyvsp[(1) - (4)].exprVal)->type == boolexpr_e ? (yyvsp[(1) - (4)].exprVal) : make_bool((yyvsp[(1) - (4)].exprVal)));
                      expr* rhs_eval = ((yyvsp[(4) - (4)].exprVal) && (yyvsp[(4) - (4)].exprVal)->type == boolexpr_e ? (yyvsp[(4) - (4)].exprVal) : make_bool((yyvsp[(4) - (4)].exprVal)));

                      if (!lhs_eval || !rhs_eval) { yyerror("Invalid operands for AND"); (yyval.exprVal) = nullptr; }
                      else {
                          backpatch(lhs_eval->truelist, (yyvsp[(3) - (4)].quad));
                          (yyval.exprVal) = newexpr(boolexpr_e);
                          (yyval.exprVal)->truelist  = rhs_eval->truelist;
                          (yyval.exprVal)->falselist = merge(lhs_eval->falselist, rhs_eval->falselist);
                          if (rhs_eval != (yyvsp[(4) - (4)].exprVal) && rhs_eval) { if(rhs_eval->truelist) delete rhs_eval->truelist; /* free_expr(rhs_eval); */ }
                          else if (rhs_eval) { rhs_eval->truelist = nullptr; }
                          if (lhs_eval != (yyvsp[(1) - (4)].exprVal) && lhs_eval) { /* manage lhs_eval */ }
                      }
                  ;}
    break;

  case 22:

/* Line 1455 of yacc.c  */
#line 241 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 23:

/* Line 1455 of yacc.c  */
#line 242 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_eq); ;}
    break;

  case 24:

/* Line 1455 of yacc.c  */
#line 243 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_noteq); ;}
    break;

  case 25:

/* Line 1455 of yacc.c  */
#line 246 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 26:

/* Line 1455 of yacc.c  */
#line 247 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_less); ;}
    break;

  case 27:

/* Line 1455 of yacc.c  */
#line 248 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_lesseq); ;}
    break;

  case 28:

/* Line 1455 of yacc.c  */
#line 249 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_greater); ;}
    break;

  case 29:

/* Line 1455 of yacc.c  */
#line 250 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_greatereq); ;}
    break;

  case 30:

/* Line 1455 of yacc.c  */
#line 253 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 31:

/* Line 1455 of yacc.c  */
#line 255 "parser.y"
    { // Your existing action for PLUS
                    expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
                    emit(add,  (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
                    (yyval.exprVal) = newexpr(arithexpr_e); if(res) (yyval.exprVal)->sym = res->sym; else (yyval.exprVal)->sym = nullptr;
                ;}
    break;

  case 32:

/* Line 1455 of yacc.c  */
#line 261 "parser.y"
    { // Your existing action for MINUS
                    expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
                    emit(sub,  (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
                    (yyval.exprVal) = newexpr(arithexpr_e); if(res) (yyval.exprVal)->sym = res->sym; else (yyval.exprVal)->sym = nullptr;
                ;}
    break;

  case 33:

/* Line 1455 of yacc.c  */
#line 268 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 34:

/* Line 1455 of yacc.c  */
#line 270 "parser.y"
    { // Your existing action for MULTI
                          expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
                          emit(mul,  (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
                          (yyval.exprVal) = newexpr(arithexpr_e); if(res) (yyval.exprVal)->sym = res->sym; else (yyval.exprVal)->sym = nullptr;
                      ;}
    break;

  case 35:

/* Line 1455 of yacc.c  */
#line 276 "parser.y"
    { // Your existing action for DIV
                          expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
                          emit(divi, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
                          (yyval.exprVal) = newexpr(arithexpr_e); if(res) (yyval.exprVal)->sym = res->sym; else (yyval.exprVal)->sym = nullptr;
                      ;}
    break;

  case 36:

/* Line 1455 of yacc.c  */
#line 282 "parser.y"
    { // Your existing action for MOD
                          expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
                          emit(mod,  (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
                          (yyval.exprVal) = newexpr(arithexpr_e); if(res) (yyval.exprVal)->sym = res->sym; else (yyval.exprVal)->sym = nullptr;
                      ;}
    break;

  case 37:

/* Line 1455 of yacc.c  */
#line 289 "parser.y"
    { 
                                  if ((yyvsp[(1) - (1)].exprVal) && (yyvsp[(1) - (1)].exprVal)->type == tableitem_e) {
                                      // Ensure $1 itself is not null before accessing type
                                      (yyval.exprVal) = emit_iftableitem((yyvsp[(1) - (1)].exprVal));
                                  } else {
                                      (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
                                  } ;}
    break;

  case 38:

/* Line 1455 of yacc.c  */
#line 297 "parser.y"
    { // Your existing action for NOT, ensure operand is boolean
                    expr* operand_raw = (yyvsp[(2) - (2)].exprVal);
                    expr* operand_bool = (operand_raw && operand_raw->type == boolexpr_e) ? operand_raw : make_bool(operand_raw);

                    if (!operand_bool) { yyerror("Invalid operand for NOT"); (yyval.exprVal) = nullptr; }
                    else {
                        (yyval.exprVal) = newexpr(boolexpr_e);
                        (yyval.exprVal)->truelist  = operand_bool->falselist;
                        (yyval.exprVal)->falselist = operand_bool->truelist;
                        // Manage memory of operand_bool's lists and node if it was created by make_bool
                        if (operand_bool != operand_raw && operand_bool) {
                           if(operand_bool->truelist) delete operand_bool->truelist; operand_bool->truelist = nullptr;
                           if(operand_bool->falselist) delete operand_bool->falselist; operand_bool->falselist = nullptr;
                           delete operand_bool;
                        } else if (operand_bool) { // operand_bool was operand_raw
                           operand_bool->truelist = nullptr; operand_bool->falselist = nullptr; // $$ took ownership
                        }
                    }
                ;}
    break;

  case 39:

/* Line 1455 of yacc.c  */
#line 317 "parser.y"
    { // Your existing action for UMINUS
                    expr* res = isTemp((yyvsp[(2) - (2)].exprVal)) ? (yyvsp[(2) - (2)].exprVal) : newtemp();
                    emit(uminus, (yyvsp[(2) - (2)].exprVal), nullptr, res);
                    (yyval.exprVal) = newexpr(arithexpr_e); if(res) (yyval.exprVal)->sym = res->sym; else (yyval.exprVal)->sym = nullptr;
                ;}
    break;

  case 40:

/* Line 1455 of yacc.c  */
#line 323 "parser.y"
    { // Your existing action for ++lvalue
                    if (!checkAssignable(symbolTable, (yyvsp[(2) - (2)].exprVal)->sym, yylineno)) YYERROR;
                    if ((yyvsp[(2) - (2)].exprVal) && (yyvsp[(2) - (2)].exprVal)->type == tableitem_e) {
                        expr* old = emit_iftableitem((yyvsp[(2) - (2)].exprVal)); expr* one = newexpr_constnum(1);
                        expr* added = newtemp(); emit(add, old, one, added);
                        if((yyvsp[(2) - (2)].exprVal)->index) emit(tablesetelem, (yyvsp[(2) - (2)].exprVal)->index, added, (yyvsp[(2) - (2)].exprVal));
                        (yyval.exprVal) = emit_iftableitem((yyvsp[(2) - (2)].exprVal));
                    } else if ((yyvsp[(2) - (2)].exprVal)) {
                        expr* one = newexpr_constnum(1); expr* tmp = newtemp();
                        emit(add, (yyvsp[(2) - (2)].exprVal), one, tmp); emit(assign, tmp, nullptr, (yyvsp[(2) - (2)].exprVal));
                        (yyval.exprVal) = (yyvsp[(2) - (2)].exprVal);
                    } else { YYERROR; (yyval.exprVal) = nullptr; }
                ;}
    break;

  case 41:

/* Line 1455 of yacc.c  */
#line 337 "parser.y"
    { // Your existing action for lvalue++
                    if (!checkAssignable(symbolTable, (yyvsp[(1) - (2)].exprVal)->sym, yylineno)) YYERROR;
                    (yyval.exprVal) = newexpr(var_e); // $$ will hold the original value
                    if ((yyvsp[(1) - (2)].exprVal) && (yyvsp[(1) - (2)].exprVal)->sym) (yyval.exprVal)->sym = newtemp()->sym; // Give $$ its own temporary storage symbol
                    else { (yyval.exprVal)->sym = nullptr; YYERROR; }


                    if ((yyvsp[(1) - (2)].exprVal) && (yyvsp[(1) - (2)].exprVal)->type == tableitem_e) {
                        expr* old_val_temp = emit_iftableitem((yyvsp[(1) - (2)].exprVal)); // Get current value of table item
                        if ((yyval.exprVal)) emit(assign, old_val_temp, nullptr, (yyval.exprVal)); // Store original value in $$'s temp

                        expr* one = newexpr_constnum(1); expr* added = newtemp();
                        emit(add, old_val_temp, one, added); // Increment
                        if((yyvsp[(1) - (2)].exprVal)->index) emit(tablesetelem, (yyvsp[(1) - (2)].exprVal)->index, added, (yyvsp[(1) - (2)].exprVal)); // Store back
                    } else if ((yyvsp[(1) - (2)].exprVal)) {
                        if ((yyval.exprVal)) emit(assign, (yyvsp[(1) - (2)].exprVal), nullptr, (yyval.exprVal)); // Store original value of $1 in $$'s temp

                        expr* one = newexpr_constnum(1); expr* tmp_incremented = newtemp();
                        emit(add, (yyvsp[(1) - (2)].exprVal), one, tmp_incremented); // Increment $1
                        emit(assign, tmp_incremented, nullptr, (yyvsp[(1) - (2)].exprVal)); // Store back into $1
                    } else { YYERROR; if((yyval.exprVal))delete (yyval.exprVal); (yyval.exprVal) = nullptr; }
                ;}
    break;

  case 42:

/* Line 1455 of yacc.c  */
#line 359 "parser.y"
    { /* Your INC lvalue action, but with SUB */ ;}
    break;

  case 43:

/* Line 1455 of yacc.c  */
#line 360 "parser.y"
    { /* Your lvalue INC action, but with SUB */ ;}
    break;

  case 44:

/* Line 1455 of yacc.c  */
#line 364 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 45:

/* Line 1455 of yacc.c  */
#line 365 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 46:

/* Line 1455 of yacc.c  */
#line 366 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 47:

/* Line 1455 of yacc.c  */
#line 367 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 48:

/* Line 1455 of yacc.c  */
#line 368 "parser.y"
    { (yyval.exprVal) = (yyvsp[(2) - (3)].exprVal); ;}
    break;

  case 49:

/* Line 1455 of yacc.c  */
#line 369 "parser.y"
    { (yyval.exprVal) = (yyvsp[(2) - (3)].exprVal); ;}
    break;

  case 50:

/* Line 1455 of yacc.c  */
#line 370 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 51:

/* Line 1455 of yacc.c  */
#line 407 "parser.y"
    {
      Symbol* sym = handlePlainIdentifier(symbolTable, *(yyvsp[(1) - (1)].str), yylineno);
      if (!sym) YYERROR;
      (yyval.exprVal) = newexpr(var_e);
      (yyval.exprVal)->sym = sym;
    ;}
    break;

  case 52:

/* Line 1455 of yacc.c  */
#line 413 "parser.y"
    {
      Symbol* sym = handleLocalIdentifier(symbolTable, *(yyvsp[(2) - (2)].str), yylineno);
      if (!sym) YYERROR;
      (yyval.exprVal) = newexpr(var_e);
      (yyval.exprVal)->sym = sym;
    ;}
    break;

  case 53:

/* Line 1455 of yacc.c  */
#line 419 "parser.y"
    {
      Symbol* sym = handleGlobalIdentifier(symbolTable, *(yyvsp[(2) - (2)].str), yylineno);
      if (!sym) YYERROR;
      (yyval.exprVal) = newexpr(var_e);
      (yyval.exprVal)->sym = sym;
    ;}
    break;

  case 54:

/* Line 1455 of yacc.c  */
#line 425 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 55:

/* Line 1455 of yacc.c  */
#line 431 "parser.y"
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
#line 439 "parser.y"
    {
     expr* obj = flattenTableChain((yyvsp[(1) - (3)].exprVal));
     (yyval.exprVal) = newexpr(tableitem_e);
     (yyval.exprVal)->sym   = obj->sym;
     (yyval.exprVal)->index = newexpr_conststring(*(yyvsp[(3) - (3)].str));
   ;}
    break;

  case 57:

/* Line 1455 of yacc.c  */
#line 445 "parser.y"
    {
     expr* obj = flattenTableChain((yyvsp[(1) - (4)].exprVal));
     (yyval.exprVal) = newexpr(tableitem_e);
     (yyval.exprVal)->sym   = obj->sym;
     (yyval.exprVal)->index = (yyvsp[(3) - (4)].exprVal);
   ;}
    break;

  case 58:

/* Line 1455 of yacc.c  */
#line 451 "parser.y"
    {
     expr* obj = flattenTableChain((yyvsp[(1) - (4)].exprVal));
     (yyval.exprVal) = newexpr(tableitem_e);
     (yyval.exprVal)->sym   = obj->sym;
     (yyval.exprVal)->index = (yyvsp[(3) - (4)].exprVal);
   ;}
    break;

  case 59:

/* Line 1455 of yacc.c  */
#line 463 "parser.y"
    {
      expr* funcAddr = flattenTableChain((yyvsp[(1) - (4)].exprVal));
      if (!funcAddr || !checkCallable(symbolTable, funcAddr->sym, yylineno)) YYERROR; // Added null check for funcAddr

      // $3 is expr* elist_head = $3; (head of the argument list)
      std::vector<expr*> args_to_emit_in_reverse;
      expr* current_arg = (yyvsp[(3) - (4)].exprVal);
      while(current_arg) {
         args_to_emit_in_reverse.push_back(current_arg);
         current_arg = (expr*)current_arg->nextlist; // Iterate using nextlist cast to expr*
      }
      for (auto it = args_to_emit_in_reverse.rbegin(); it != args_to_emit_in_reverse.rend(); ++it) {
          emit(param, *it, nullptr, nullptr);
      }
      // if ($3) { /* TODO: recursively delete the expr nodes in the elist if they were temp and only for this list */ }


      emit(call, funcAddr, nullptr, nullptr);
      expr* result = newtemp();
      emit(getretval, nullptr, nullptr, result);
      (yyval.exprVal) = result;
    ;}
    break;

  case 60:

/* Line 1455 of yacc.c  */
#line 492 "parser.y"
    {
     expr* obj = flattenTableChain((yyvsp[(1) - (6)].exprVal));
     expr* meth = newexpr(tableitem_e);
     meth->sym   = obj ? obj->sym : nullptr; // Handle obj being null
     meth->index = newexpr_conststring(*(yyvsp[(3) - (6)].str));
     expr* funcAddr = emit_iftableitem(meth);

     if (!funcAddr || !checkCallable(symbolTable, funcAddr->sym, yylineno)) YYERROR;

     // Emit 'self' param first
     if(obj) emit(param, obj, nullptr, nullptr); // Pass the original object instance

     // Iterate over the argument list from elist ($5) and emit params
     std::vector<expr*> args_to_emit_in_reverse;
     expr* current_arg = (yyvsp[(5) - (6)].exprVal); // $5 is the head of the arg list from elist
     while(current_arg) {
         args_to_emit_in_reverse.push_back(current_arg);
         current_arg = (expr*)current_arg->nextlist; // Iterate using nextlist cast to expr*
     }
     for (auto it = args_to_emit_in_reverse.rbegin(); it != args_to_emit_in_reverse.rend(); ++it) {
         emit(param, *it, nullptr, nullptr);
     }
     // if ($5) { /* TODO: cleanup elist expr nodes */ }


     emit(call, funcAddr, nullptr, nullptr);
     expr* result = newtemp();
     emit(getretval, nullptr, nullptr, result);
     (yyval.exprVal) = result;
     ;}
    break;

  case 61:

/* Line 1455 of yacc.c  */
#line 525 "parser.y"
    {
      (yyval.exprVal) = nullptr;
    ;}
    break;

  case 62:

/* Line 1455 of yacc.c  */
#line 529 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 63:

/* Line 1455 of yacc.c  */
#line 533 "parser.y"
    {
                    // This expr is the first (and only, for now) in the argument list.
                    // Its 'nextlist' field (interpreted as expr* next_in_arg_list) points to null.
                    (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
                    if ((yyval.exprVal)) ((expr*)(yyval.exprVal)) ->nextlist = nullptr; // Cast nextlist to expr* for linking
                ;}
    break;

  case 64:

/* Line 1455 of yacc.c  */
#line 540 "parser.y"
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
#line 555 "parser.y"
    { // Empty table: []
                    expr* t = newexpr(newtable_e);
                    t->sym = newtemp()->sym;
                    emit(tablecreate, nullptr, nullptr, t);
                    (yyval.exprVal) = t;
                ;}
    break;

  case 66:

/* Line 1455 of yacc.c  */
#line 561 "parser.y"
    { // For [elem1, elem2, ...]
                    expr* t = newexpr(newtable_e);
                    t->sym = newtemp()->sym;
                    emit(tablecreate, nullptr, nullptr, t);

                    expr* current_element_expr = (yyvsp[(2) - (3)].exprVal); // $2 is head from table_initializers
                    unsigned int table_idx = 0;
                    while (current_element_expr) {
                        expr* value_to_set = current_element_expr;
                        if (value_to_set && value_to_set->type == boolexpr_e) {
                            value_to_set = emit_bool(value_to_set);
                        }
                        expr* index_expr = newexpr_constnum(static_cast<double>(table_idx++));
                        emit(tablesetelem, index_expr, value_to_set, t);
                        current_element_expr = (expr*)current_element_expr->nextlist; // Use nextlist (cast)
                    }
                    // if ($2) { /* TODO: cleanup table_initializers expr nodes if temporary */ }
                    (yyval.exprVal) = t;
                ;}
    break;

  case 67:

/* Line 1455 of yacc.c  */
#line 580 "parser.y"
    { // For [{key:val}, {key:val}, ...]
                    expr* t = newexpr(newtable_e);
                    t->sym = newtemp()->sym;
                    emit(tablecreate, nullptr, nullptr, t);

                    expr* current_item_expr = (yyvsp[(2) - (3)].exprVal); // $2 is head from indexed_initializers
                    while (current_item_expr) {
                        expr* key_to_set = current_item_expr->index;
                        expr* value_to_set = current_item_expr;

                        if (key_to_set && key_to_set->type == boolexpr_e) key_to_set = emit_bool(key_to_set);
                        if (value_to_set && value_to_set->type == boolexpr_e) value_to_set = emit_bool(value_to_set);

                        emit(tablesetelem, key_to_set, value_to_set, t);
                        current_item_expr = (expr*)current_item_expr->nextlist; // Use nextlist (cast)
                    }
                    // if ($2) { /* TODO: cleanup indexed_initializers expr nodes if temporary */ }
                    (yyval.exprVal) = t;
                ;}
    break;

  case 68:

/* Line 1455 of yacc.c  */
#line 602 "parser.y"
    {
                    (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
                    if ((yyval.exprVal)) ((expr*)(yyval.exprVal)) ->nextlist = nullptr; // Cast to expr* to access nextlist as expr* link
                ;}
    break;

  case 69:

/* Line 1455 of yacc.c  */
#line 606 "parser.y"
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
#line 620 "parser.y"
    {
                    (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
                    if ((yyval.exprVal)) ((expr*)(yyval.exprVal)) ->nextlist = nullptr; // Cast
                ;}
    break;

  case 71:

/* Line 1455 of yacc.c  */
#line 624 "parser.y"
    {
                    if ((yyvsp[(1) - (3)].exprVal)) {
                        expr* head = (yyvsp[(1) - (3)].exprVal);
                        while( ((expr*)head)->nextlist != nullptr) {       // Cast
                            head = (expr*)((expr*)head)->nextlist;      // Cast
                        }
                        ((expr*)head)->nextlist = (quad_list*)(yyvsp[(3) - (3)].exprVal);          // Cast
                    }
                    if ((yyvsp[(3) - (3)].exprVal)) ((expr*)(yyvsp[(3) - (3)].exprVal))->nextlist = nullptr;              // Cast
                    (yyval.exprVal) = (yyvsp[(1) - (3)].exprVal);
                ;}
    break;

  case 72:

/* Line 1455 of yacc.c  */
#line 639 "parser.y"
    {
                    (yyval.exprVal) = (yyvsp[(4) - (5)].exprVal);
                    if ((yyval.exprVal)) {
                        (yyval.exprVal)->index = (yyvsp[(2) - (5)].exprVal);
                    }
                ;}
    break;

  case 73:

/* Line 1455 of yacc.c  */
#line 647 "parser.y"
    {
                  // Enter a new non-function scope
                  symbolTable.enterScope(false);
              ;}
    break;

  case 74:

/* Line 1455 of yacc.c  */
#line 652 "parser.y"
    {
                  // Exit the scope when leaving the block
                  symbolTable.exitScope();
                   (yyval.exprVal) = (yyvsp[(3) - (4)].exprVal); 
              ;}
    break;

  case 75:

/* Line 1455 of yacc.c  */
#line 660 "parser.y"
    { // Final action for named function
                    // $1 is the Symbol* from funcdef_head_named
                    // $2 is the jump quad from funcdef_head_named (if we made funcdef_head_named return a struct)
                    // Let's assume funcdef_head_named just sets $1 (Symbol*) and we retrieve jump from $1->aux_quad_val

                    Symbol* func_s = (yyvsp[(1) - (5)].sym); // $1 is funcdef_head_named's $$

                    contextTracker.exitFunction();
                    symbolTable.exitScope(true);

                    emit(funcend, nullptr, nullptr, newexpr_conststring(func_s->name));
                    patchlabel(func_s->aux_quad_val, nextquad());

                    expr* fe = newexpr(programfunc_e);
                    fe->sym = func_s;
                    (yyval.exprVal) = fe;
                ;}
    break;

  case 76:

/* Line 1455 of yacc.c  */
#line 678 "parser.y"
    { // Final action for anonymous function
                    Symbol* func_s = (yyvsp[(1) - (5)].sym); // $1 is funcdef_head_anon's $$

                    contextTracker.exitFunction();
                    symbolTable.exitScope(true);

                    emit(funcend, nullptr, nullptr, newexpr_conststring(func_s->name));
                    patchlabel(func_s->aux_quad_val, nextquad());

                    expr* fe = newexpr(programfunc_e);
                    fe->sym = func_s;
                    (yyval.exprVal) = fe;
                ;}
    break;

  case 77:

/* Line 1455 of yacc.c  */
#line 695 "parser.y"
    {
        unsigned int jump_over_body_quad = nextquad();
        emit(jump, nullptr, nullptr, nullptr); // Placeholder jump

        Symbol* func_sym = handleFunctionDefinition(symbolTable, *(yyvsp[(2) - (2)].str), yylineno);
        if (!func_sym) YYERROR;
        contextTracker.enterFunction();

        func_sym->aux_quad_val = jump_over_body_quad; // Store jump quad in the symbol

        emit(funcstart, nullptr, nullptr, newexpr_conststring(func_sym->name));
        (yyval.sym) = func_sym; // The semantic value of funcdef_head_named is the Symbol*
    ;}
    break;

  case 78:

/* Line 1455 of yacc.c  */
#line 712 "parser.y"
    {
        unsigned int jump_over_body_quad = nextquad();
        emit(jump, nullptr, nullptr, nullptr);

        static int anonCount = 0;
        char tmpname_buffer[32];
        sprintf(tmpname_buffer, "$%d", anonCount++);
        Symbol* func_sym = handleFunctionDefinition(symbolTable, std::string(tmpname_buffer), yylineno);
        if (!func_sym) YYERROR;
        contextTracker.enterFunction();

        func_sym->aux_quad_val = jump_over_body_quad; // Store jump quad

        emit(funcstart, nullptr, nullptr, newexpr_conststring(func_sym->name));
        (yyval.sym) = func_sym; // The semantic value of funcdef_head_anon is the Symbol*
    ;}
    break;

  case 79:

/* Line 1455 of yacc.c  */
#line 731 "parser.y"
    {
                    // $$ for function_body might be $2 (stmt_list's value) if needed,
                    // but funcdef doesn't use function_body's value directly here.
                    // For simplicity, if function_body doesn't need to return a value
                    // that funcdef uses, you can omit $$ = ... or assign a dummy exprVal.
                    // If stmt_list has type exprVal:
                    (yyval.exprVal) = (yyvsp[(2) - (3)].exprVal);
                ;}
    break;

  case 80:

/* Line 1455 of yacc.c  */
#line 742 "parser.y"
    { (yyval.exprVal) = newexpr_constnum((yyvsp[(1) - (1)].intval)); ;}
    break;

  case 81:

/* Line 1455 of yacc.c  */
#line 743 "parser.y"
    { (yyval.exprVal) = newexpr_constnum((yyvsp[(1) - (1)].floatval)); ;}
    break;

  case 82:

/* Line 1455 of yacc.c  */
#line 744 "parser.y"
    { (yyval.exprVal) = newexpr_conststring(*(yyvsp[(1) - (1)].str)); ;}
    break;

  case 83:

/* Line 1455 of yacc.c  */
#line 745 "parser.y"
    { (yyval.exprVal) = newexpr(nil_e); ;}
    break;

  case 84:

/* Line 1455 of yacc.c  */
#line 746 "parser.y"
    { (yyval.exprVal) = newexpr_constbool(true); ;}
    break;

  case 85:

/* Line 1455 of yacc.c  */
#line 747 "parser.y"
    { (yyval.exprVal) = newexpr_constbool(false); ;}
    break;

  case 86:

/* Line 1455 of yacc.c  */
#line 751 "parser.y"
    {
              ;}
    break;

  case 87:

/* Line 1455 of yacc.c  */
#line 754 "parser.y"
    {
                  // First formal parameter - use the handler function
                  Symbol* sym = handleFormalParameter(symbolTable, *(yyvsp[(1) - (1)].str), yylineno);
                  if (!sym) {
                      // Error already reported by the handler function
                      YYERROR;
                  }
              ;}
    break;

  case 88:

/* Line 1455 of yacc.c  */
#line 763 "parser.y"
    {
                  // Formal parameter followed by more parameters - use the handler function
                  Symbol* sym = handleFormalParameter(symbolTable, *(yyvsp[(1) - (3)].str), yylineno);
                  if (!sym) {
                      // Error already reported by the handler function
                      YYERROR;
                  }
              ;}
    break;

  case 89:

/* Line 1455 of yacc.c  */
#line 777 "parser.y"
    { // if (expr) stmt
            // $3 is condition_expr*
            // $5 (M) is stmt_start_label
            // $6 is stmt_expr*

            backpatch((yyvsp[(3) - (6)].exprVal)->truelist, (yyvsp[(5) - (6)].quad)); // If condition true, jump to stmt start
            (yyval.exprVal) = newexpr(nil_e);
            // Nextlist for if-stmt is merger of condition's falselist (skip stmt)
            // and stmt's nextlist (fall through after stmt).
            (yyval.exprVal)->nextlist = merge((yyvsp[(3) - (6)].exprVal)->falselist, (yyvsp[(6) - (6)].exprVal)->nextlist);
         ;}
    break;

  case 90:

/* Line 1455 of yacc.c  */
#line 788 "parser.y"
    { // if (expr) stmt1 else stmt2
            // $3 is condition_expr*
            // $5 (first M) is stmt1_start_label
            // $6 is stmt1_expr*
            // $8 (second M) is stmt2_start_label
            // $9 is stmt2_expr*

            backpatch((yyvsp[(3) - (9)].exprVal)->truelist, (yyvsp[(5) - (9)].quad));  // If condition true, jump to stmt1 start
            backpatch((yyvsp[(3) - (9)].exprVal)->falselist, (yyvsp[(8) - (9)].quad)); // If condition false, jump to stmt2 start

            // After stmt1 executes, it needs to jump *past* stmt2.
            // Create a jump quad after stmt1.
            // This jump's target will be nextquad() *after* stmt2 has been processed.
            // This requires $6->nextlist to be a jump to after stmt2.
            // It's often easier: stmt1's natural nextlist should be empty for this structure,
            // and we emit an explicit jump.
            // quad_list* jump_past_else = newlist(nextquad());
            emit(jump, nullptr, nullptr, nullptr); // Placeholder jump after stmt1

            // The overall nextlist for the if-else is the merger of:
            //  1. The jump_past_else (which is stmt1's effective next)
            //  2. stmt2's own nextlist
            // This needs $6 to contribute its nextlist to jump_past_else if it has fall-through logic,
            // or simply, backpatch($6->nextlist, $M_after_stmt2) then merge.

            // Simpler:
            // The nextlist for the if-else statement is formed by merging the
            // nextlists of stmt1 and stmt2. We also need a jump from the end of stmt1
            // to the end of the entire if-else statement.
            (yyval.exprVal) = newexpr(nil_e);
            quad_list* stmt1_exit_jump = newlist(nextquad()); // placeholder after stmt1 if no explicit nextlist
            emit(jump, nullptr, nullptr, nullptr);
            backpatch((yyvsp[(6) - (9)].exprVal)->nextlist, stmt1_exit_jump->front()); // If stmt1 has next, make it this jump

            (yyval.exprVal)->nextlist = merge(stmt1_exit_jump, (yyvsp[(9) - (9)].exprVal)->nextlist);
            // The target for stmt1_exit_jump and any fall-through from stmt2 will be patched by the rule consuming the ifstmt.
            // No, actually, the jump target for stmt1_exit_jump is nextquad() *after* the current if-else.
            // And the nextlist from $9 is also this.
            // So, they are merged and passed up.
            // Let's be more explicit as per Dragon Book:
            // S -> if E then M1 S1 N else M2 S2
            // E.true = M1.quad
            // E.false = M2.quad
            // S.nextlist = merge(S1.nextlist, N.nextlist, S2.nextlist)
            // N.nextlist = newlist(nextquad); emit(jump goto _)

            // Your M rule: M: { $$ = nextquad(); };
            // N rule (for jump after stmt1): N: { $$ = newlist(nextquad()); emit(jump,_,_,_); };
            // You don't have an N rule. Let's inline it.

            // After stmt1 ($6), we need to jump past stmt2.
            // The target of this jump is whatever comes after the entire if-else.
            // This jump instruction itself becomes part of the overall nextlist for the if-else.
            backpatch((yyvsp[(6) - (9)].exprVal)->nextlist, nextquad()); // If stmt1 falls through, it falls to this jump
            quad_list* skip_else_jump = newlist(nextquad());
            emit(jump, nullptr, nullptr, nullptr); // This jump skips stmt2

            // The nextlist for the entire if-else is the merge of:
            // 1. The jump that skips the else part (skip_else_jump)
            // 2. The nextlist from the else part (stmt2, $9->nextlist)
            (yyval.exprVal)->nextlist = merge(skip_else_jump, (yyvsp[(9) - (9)].exprVal)->nextlist);
       ;}
    break;

  case 91:

/* Line 1455 of yacc.c  */
#line 853 "parser.y"
    { contextTracker.enterLoop(); (yyvsp[(1) - (1)].quad) = nextquad(); /* This is loop_condition_start_label */ ;}
    break;

  case 92:

/* Line 1455 of yacc.c  */
#line 857 "parser.y"
    {
        // $2 is the expr* for the entire condition, which should be the $$ from the OR rule
        std::cout << "\n--- WHILECOND RULE ---" << std::endl;
        std::cout << "  Condition expr ($2) received at address: " << static_cast<void*>((yyvsp[(2) - (3)].exprVal)) << std::endl;
        if ((yyvsp[(2) - (3)].exprVal)) {
            print_quad_list_with_addr_for_debug("    $2->truelist: ", (yyvsp[(2) - (3)].exprVal)->truelist);
            print_quad_list_with_addr_for_debug("    $2->falselist: ", (yyvsp[(2) - (3)].exprVal)->falselist);
        } else {
            std::cout << "    $2 (condition expr) is NULL" << std::endl;
        }
        (yyval.exprVal) = (yyvsp[(2) - (3)].exprVal); // Pass the condition expr through
        std::cout << "--- END WHILECOND RULE ---" << std::endl;
    ;}
    break;

  case 93:

/* Line 1455 of yacc.c  */
#line 872 "parser.y"
    {
    // $1 = loop_condition_start_label
    // $2 = condition_expr* from whilecond
    // $3 = M_body_start_label
    // $4 = stmt_expr*

    std::cout << "\n--- WHILESTMT RULE ---" << std::endl;
    std::cout << "  whilestart_quad ($1): " << (yyvsp[(1) - (4)].quad) << std::endl;
    std::cout << "  Condition expr ($2) received at address: " << static_cast<void*>((yyvsp[(2) - (4)].exprVal)) << std::endl;

    expr* cond_to_use = (yyvsp[(2) - (4)].exprVal); // No need for make_bool here if bool_operand already did it.
                            // If $2 comes directly from 'expr', then make_bool here is safer.
                            // Given your whilecond is `LP expr RP`, $2 is the raw expr. So make_bool is needed.
    if ((yyvsp[(2) - (4)].exprVal) && (yyvsp[(2) - (4)].exprVal)->type != boolexpr_e) { // Check if $2 itself needs conversion
        std::cout << "  WHILESTMT: $2 was not boolexpr_e, calling make_bool." << std::endl;
        cond_to_use = make_bool((yyvsp[(2) - (4)].exprVal));
    } else if (!(yyvsp[(2) - (4)].exprVal)) {
        std::cout << "  WHILESTMT: $2 (condition expr) is NULL. Creating dummy." << std::endl;
        cond_to_use = newexpr(boolexpr_e); // Avoid crash, but this is an error state
        cond_to_use->falselist = newlist(nextquad()); // Make it always false by default
        emit(jump, nullptr, nullptr, nullptr);
    }


    std::cout << "  Final condition expr (cond_to_use) to backpatch at address: " << static_cast<void*>(cond_to_use) << std::endl;
    print_quad_list_with_addr_for_debug("    cond_to_use->truelist: ", cond_to_use ? cond_to_use->truelist : nullptr);
    print_quad_list_with_addr_for_debug("    cond_to_use->falselist: ", cond_to_use ? cond_to_use->falselist : nullptr);
    std::cout << "  M_body_start_quad ($3): " << (yyvsp[(3) - (4)].quad) << std::endl;


    backpatch(cond_to_use ? cond_to_use->truelist : nullptr, (yyvsp[(3) - (4)].quad));
    // ... (rest of whilestmt as before) ...
    backpatch((yyvsp[(4) - (4)].exprVal) ? (yyvsp[(4) - (4)].exprVal)->nextlist : nullptr, (yyvsp[(1) - (4)].quad));
    backpatch((yyvsp[(4) - (4)].exprVal) ? (yyvsp[(4) - (4)].exprVal)->continuelist : nullptr, (yyvsp[(1) - (4)].quad));
    emit(jump, nullptr, nullptr, newexpr_constnum((yyvsp[(1) - (4)].quad)));

    (yyval.exprVal) = newexpr(nil_e);
    (yyval.exprVal)->nextlist = cond_to_use ? cond_to_use->falselist : new quad_list();
    if(cond_to_use && cond_to_use != (yyvsp[(2) - (4)].exprVal)) { // If make_bool created a new expr
        if(cond_to_use->falselist) cond_to_use->falselist = nullptr; // We took ownership
        // delete cond_to_use->truelist; // It was patched, contents are "used"
        // free_expr(cond_to_use); // Delete the temporary expr made by make_bool
    } else if (cond_to_use) { // cond_to_use was $2
        if(cond_to_use->falselist) cond_to_use->falselist = nullptr;
    }


    (yyval.exprVal)->nextlist = merge((yyval.exprVal)->nextlist, (yyvsp[(4) - (4)].exprVal) ? (yyvsp[(4) - (4)].exprVal)->breaklist : nullptr);
    print_quad_list_with_addr_for_debug("  WHILESTMT $$->nextlist (for exit): ", (yyval.exprVal)->nextlist);
    std::cout << "--- END WHILESTMT RULE ---" << std::endl;

    contextTracker.exitLoop();
;}
    break;

  case 94:

/* Line 1455 of yacc.c  */
#line 929 "parser.y"
    {
             // Make sure the condition is a boolean expression
             if ((yyvsp[(6) - (7)].exprVal)->type != boolexpr_e) {
                 (yyvsp[(6) - (7)].exprVal) = make_bool((yyvsp[(6) - (7)].exprVal));
             }
         ;}
    break;

  case 95:

/* Line 1455 of yacc.c  */
#line 937 "parser.y"
    {
            contextTracker.enterLoop();  // Enter loop context BEFORE processing stmt
         ;}
    break;

  case 96:

/* Line 1455 of yacc.c  */
#line 941 "parser.y"
    {
    // First elist is the initialization - already executed
    
    // M after initialization is the start of the condition ($5)
    
    // If expr is true, jump to stmt ($13 now)
    backpatch((yyvsp[(6) - (14)].exprVal)->truelist, (yyvsp[(13) - (14)].quad));
    
    // After stmt, jump to the update (elist2) ($9)
    backpatch((yyvsp[(14) - (14)].exprVal)->nextlist, (yyvsp[(9) - (14)].quad));  // $14 is the stmt
    
    // After update, jump back to condition
    emit(jump, nullptr, nullptr, newexpr_constnum((yyvsp[(5) - (14)].quad)));
    
    // If expr is false, exit loop
    (yyval.exprVal) = newexpr(nil_e);
    (yyval.exprVal)->nextlist = (yyvsp[(6) - (14)].exprVal)->falselist;
    
    // Handle break and continue
    if ((yyvsp[(14) - (14)].exprVal)->breaklist && !(yyvsp[(14) - (14)].exprVal)->breaklist->empty()) {  // $14 is the stmt
        (yyval.exprVal)->nextlist = merge((yyval.exprVal)->nextlist, (yyvsp[(14) - (14)].exprVal)->breaklist);
    }
    
    if ((yyvsp[(14) - (14)].exprVal)->continuelist && !(yyvsp[(14) - (14)].exprVal)->continuelist->empty()) {  // $14 is the stmt
        backpatch((yyvsp[(14) - (14)].exprVal)->continuelist, (yyvsp[(9) - (14)].quad));
    }
    
    contextTracker.exitLoop();  // Exit loop context AFTER processing stmt
;}
    break;

  case 97:

/* Line 1455 of yacc.c  */
#line 972 "parser.y"
    {
                  // Check if return is used inside a function
                  if (!contextTracker.isInFunction()) {
                      std::cerr << "Error at line " << yylineno 
                                << ": 'return' statement must be inside a function" << std::endl;
                      YYERROR;
                  }
                   emit(ret, (yyvsp[(2) - (3)].exprVal), nullptr, nullptr);

                  (yyval.exprVal) = newexpr(nil_e);
              ;}
    break;

  case 98:

/* Line 1455 of yacc.c  */
#line 984 "parser.y"
    {
                  // Check if return is used inside a function
                  if (!contextTracker.isInFunction()) {
                      std::cerr << "Error at line " << yylineno 
                                << ": 'return' statement must be inside a function" << std::endl;
                      YYERROR;
                  }
                    emit(ret, nullptr, nullptr, nullptr);
    
                    (yyval.exprVal) = newexpr(nil_e);
              ;}
    break;

  case 99:

/* Line 1455 of yacc.c  */
#line 997 "parser.y"
    {
    (yyval.quad) = nextquad();
  ;}
    break;



/* Line 1455 of yacc.c  */
#line 2944 "parser.tab.cpp"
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
#line 1003 "parser.y"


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
           printJumpQuads();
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
