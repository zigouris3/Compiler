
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
#line 204 "parser.tab.cpp"
} YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
#endif


/* Copy the second part of user declarations.  */


/* Line 264 of yacc.c  */
#line 216 "parser.tab.cpp"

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
#define YYFINAL  60
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   590

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  58
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  33
/* YYNRULES -- Number of rules.  */
#define YYNRULES  87
/* YYNRULES -- Number of states.  */
#define YYNSTATES  164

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
       0,     0,     3,     5,     8,     9,    12,    14,    16,    18,
      20,    23,    26,    28,    30,    32,    34,    38,    42,    46,
      50,    54,    58,    62,    66,    70,    74,    78,    79,    85,
      86,    92,    95,    98,   101,   104,   107,   110,   112,   116,
     118,   122,   124,   126,   128,   129,   133,   135,   137,   140,
     143,   145,   149,   153,   158,   163,   168,   175,   176,   178,
     180,   184,   185,   190,   191,   199,   200,   207,   211,   213,
     215,   217,   219,   221,   223,   224,   226,   230,   240,   247,
     249,   253,   258,   259,   260,   275,   279,   282
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      59,     0,    -1,    60,    -1,    61,    60,    -1,    -1,    62,
      50,    -1,    82,    -1,    85,    -1,    86,    -1,    89,    -1,
      21,    50,    -1,    22,    50,    -1,    74,    -1,    76,    -1,
      50,    -1,    66,    -1,    62,    31,    62,    -1,    62,    32,
      62,    -1,    62,    33,    62,    -1,    62,    34,    62,    -1,
      62,    35,    62,    -1,    62,    41,    62,    -1,    62,    43,
      62,    -1,    62,    40,    62,    -1,    62,    42,    62,    -1,
      62,    36,    62,    -1,    62,    37,    62,    -1,    -1,    62,
      23,    63,    90,    62,    -1,    -1,    62,    25,    64,    90,
      62,    -1,    32,    62,    -1,    24,    62,    -1,    38,    68,
      -1,    68,    38,    -1,    39,    68,    -1,    68,    39,    -1,
      65,    -1,    48,    62,    49,    -1,    67,    -1,    68,    30,
      62,    -1,    68,    -1,    70,    -1,    71,    -1,    -1,    48,
      76,    49,    -1,    80,    -1,     3,    -1,    26,     3,    -1,
      53,     3,    -1,    69,    -1,    68,    54,     3,    -1,    69,
      54,     3,    -1,    68,    46,    62,    47,    -1,    69,    46,
      62,    47,    -1,    67,    48,    72,    49,    -1,    67,    55,
       3,    48,    72,    49,    -1,    -1,    73,    -1,    62,    -1,
      73,    51,    62,    -1,    -1,    44,    75,    60,    45,    -1,
      -1,    19,     3,    77,    48,    81,    49,    79,    -1,    -1,
      19,    78,    48,    81,    49,    79,    -1,    44,    60,    45,
      -1,    13,    -1,    14,    -1,     4,    -1,    29,    -1,    27,
      -1,    28,    -1,    -1,     3,    -1,     3,    51,    81,    -1,
      15,    48,    62,    49,    90,    61,    16,    90,    61,    -1,
      15,    48,    62,    49,    90,    61,    -1,    17,    -1,    48,
      62,    49,    -1,    83,    84,    90,    61,    -1,    -1,    -1,
      18,    48,    72,    50,    90,    62,    50,    87,    90,    72,
      49,    88,    90,    61,    -1,    20,    62,    50,    -1,    20,
      50,    -1,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,    72,    72,    79,    85,    90,    95,    99,   103,   107,
     110,   121,   132,   136,   140,   146,   148,   154,   160,   166,
     172,   178,   179,   180,   181,   182,   183,   185,   184,   205,
     204,   222,   228,   235,   254,   273,   291,   311,   314,   321,
     333,   364,   365,   366,   367,   368,   369,   374,   380,   386,
     392,   398,   401,   404,   410,   422,   440,   463,   466,   471,
     476,   520,   519,   533,   532,   556,   555,   578,   583,   584,
     585,   586,   587,   588,   592,   594,   603,   613,   633,   643,
     652,   665,   684,   692,   681,   726,   738,   752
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
  "program", "stmt_list", "stmt", "expr", "$@1", "$@2", "factor",
  "assignexpr", "primary", "lvalue", "member", "normal_call",
  "method_call", "elist", "expr_list", "block", "$@3", "funcdef", "$@4",
  "$@5", "function_body", "const", "idlist", "ifstmt", "whilestart",
  "whilecond", "whilestmt", "forstmt", "$@6", "$@7", "returnstmt", "M", 0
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
      61,    61,    61,    61,    61,    62,    62,    62,    62,    62,
      62,    62,    62,    62,    62,    62,    62,    63,    62,    64,
      62,    62,    62,    62,    62,    62,    62,    62,    65,    65,
      66,    67,    67,    67,    67,    67,    67,    68,    68,    68,
      68,    69,    69,    69,    69,    70,    71,    72,    72,    73,
      73,    75,    74,    77,    76,    78,    76,    79,    80,    80,
      80,    80,    80,    80,    81,    81,    81,    82,    82,    83,
      84,    85,    87,    88,    86,    89,    89,    90
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     2,     0,     2,     1,     1,     1,     1,
       2,     2,     1,     1,     1,     1,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     0,     5,     0,
       5,     2,     2,     2,     2,     2,     2,     1,     3,     1,
       3,     1,     1,     1,     0,     3,     1,     1,     2,     2,
       1,     3,     3,     4,     4,     4,     6,     0,     1,     1,
       3,     0,     4,     0,     7,     0,     6,     3,     1,     1,
       1,     1,     1,     1,     0,     1,     3,     9,     6,     1,
       3,     4,     0,     0,    14,     3,     2,     0
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
      44,    47,    70,    68,    69,     0,    79,     0,    65,    44,
       0,     0,    44,     0,    72,    73,    71,    44,     0,     0,
      61,    44,    14,     0,     0,     2,    44,     0,    37,    15,
      39,    41,    50,    42,    43,    12,    13,    46,     6,     0,
       7,     8,     9,    44,    44,    63,     0,    86,     0,    10,
      11,    32,    48,    31,    33,    35,    44,     0,     0,    49,
       1,     3,    27,    29,    44,    44,    44,    44,    44,    44,
      44,    44,    44,    44,    44,     5,    44,     0,    44,    34,
      36,    44,     0,    44,     0,    44,    87,     0,    59,     0,
      58,     0,    74,    85,     0,    38,    45,    87,    87,    16,
      17,    18,    19,    20,    25,    26,    23,    21,    24,    22,
       0,     0,    40,     0,    51,     0,    52,     0,    44,    87,
      87,    44,    74,    75,     0,    62,    44,    44,    55,    44,
      53,    54,    80,    81,    44,    44,    60,     0,    74,     0,
      28,    30,     0,    78,     0,     0,    76,    44,    66,    56,
      87,    82,    64,     0,    44,    87,    67,    77,    44,     0,
      83,    87,    44,    84
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    24,    25,    26,    27,    97,    98,    28,    29,    30,
      31,    32,    33,    34,    89,    90,    35,    56,    36,    91,
      46,   148,    37,   124,    38,    39,    86,    40,    41,   155,
     161,    42,   118
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -118
static const yytype_int16 yypact[] =
{
     167,  -118,  -118,  -118,  -118,   -41,  -118,   -30,    24,   284,
     -22,   -21,   314,    27,  -118,  -118,  -118,   314,    -1,    -1,
    -118,    77,  -118,    29,    33,  -118,   124,   338,  -118,  -118,
     -29,    48,   -40,  -118,  -118,  -118,  -118,  -118,  -118,   -12,
    -118,  -118,  -118,   314,   314,  -118,    -7,  -118,   359,  -118,
    -118,  -118,  -118,  -118,   -37,   -37,   209,   401,   -10,  -118,
    -118,  -118,  -118,  -118,   314,   314,   314,   314,   314,   314,
     314,   314,   314,   314,   314,  -118,   314,    39,   314,  -118,
    -118,   314,    40,   314,    41,   314,  -118,   422,   506,    -5,
      -4,    -2,    46,  -118,     5,  -118,  -118,  -118,  -118,   -11,
     -11,  -118,  -118,  -118,   534,   534,   316,   316,   316,   316,
       2,     6,   506,   464,  -118,   485,  -118,   443,   252,  -118,
    -118,   314,    46,    19,     4,  -118,   314,   314,  -118,   314,
    -118,  -118,  -118,  -118,   252,   314,   506,    22,    46,    31,
     547,   521,    28,    66,   380,    31,  -118,   209,  -118,  -118,
    -118,  -118,  -118,    38,   252,  -118,  -118,  -118,   314,    35,
    -118,  -118,   252,  -118
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
    -118,  -118,   -25,  -114,    -9,  -118,  -118,  -118,  -118,  -118,
      -8,  -118,  -118,  -118,   -63,  -118,  -118,  -118,    64,  -118,
    -118,   -57,  -118,  -117,  -118,  -118,  -118,  -118,  -118,  -118,
    -118,  -118,   -82
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -5
static const yytype_int16 yytable[] =
{
      48,    61,     1,    51,   133,   137,    83,    43,    53,    81,
      54,    55,    57,   110,    84,   126,   127,    82,    44,    76,
     143,   146,    66,    67,    68,    13,    77,    45,    49,    50,
      52,    94,    59,    60,    87,    88,    85,   134,   135,    96,
     157,    92,   111,   114,   116,   120,   122,   121,   163,   123,
     125,   128,    23,   139,   129,    99,   100,   101,   102,   103,
     104,   105,   106,   107,   108,   109,   142,    88,   154,   112,
     138,   145,   113,   158,   115,   147,   117,   149,    78,   162,
       1,     2,   150,   156,   160,    58,    79,    80,   152,     0,
       3,     4,     0,     0,    81,   159,     8,     0,     0,     0,
       0,    12,    82,    13,    14,    15,    16,     0,     0,    17,
       0,     0,   136,     0,     0,    18,    19,   140,   141,     0,
      88,     0,   153,     0,    -4,    21,   144,     1,     2,     0,
      23,     0,     0,     0,     0,     0,     0,     3,     4,     5,
       0,     6,     7,     8,     9,    10,    11,     0,    12,    88,
      13,    14,    15,    16,     0,     0,    17,     0,     0,     0,
       0,     0,    18,    19,     0,     0,     0,    -4,    20,    -4,
       1,     2,    21,     0,    22,     0,     0,    23,     0,     0,
       3,     4,     5,     0,     6,     7,     8,     9,    10,    11,
       0,    12,     0,    13,    14,    15,    16,     0,     0,    17,
       0,     0,     0,     0,     0,    18,    19,     0,     0,     0,
       0,    20,     1,     2,     0,    21,     0,    22,     0,     0,
      23,     0,     3,     4,     5,     0,     6,     7,     8,     9,
      10,    11,     0,    12,     0,    13,    14,    15,    16,     0,
       0,    17,     0,     0,     0,     0,     0,    18,    19,     0,
       0,     0,     0,    20,    -4,     1,     2,    21,     0,    22,
       0,     0,    23,     0,     0,     3,     4,     5,     0,     6,
       7,     8,     9,    10,    11,     0,    12,     0,    13,    14,
      15,    16,     0,     0,    17,     0,     0,     1,     2,     0,
      18,    19,     0,     0,     0,     0,    20,     3,     4,     0,
      21,     0,    22,     0,     0,    23,     0,     0,    12,     0,
      13,    14,    15,    16,     0,     0,    17,     1,     2,     0,
       0,     0,    18,    19,     0,     0,     0,     3,     4,     0,
       0,     0,    21,     0,    47,     0,     0,    23,    12,     0,
      13,    14,    15,    16,     0,     0,    17,    64,    65,    66,
      67,    68,    18,    19,     0,     0,    -5,    -5,    -5,    -5,
       0,    62,    21,    63,     0,     0,     0,    23,     0,    64,
      65,    66,    67,    68,    69,    70,     0,     0,    71,    72,
      73,    74,    62,     0,    63,     0,     0,     0,    75,     0,
      64,    65,    66,    67,    68,    69,    70,     0,     0,    71,
      72,    73,    74,    62,     0,    63,     0,     0,     0,    93,
       0,    64,    65,    66,    67,    68,    69,    70,     0,     0,
      71,    72,    73,    74,    62,     0,    63,     0,     0,     0,
     151,     0,    64,    65,    66,    67,    68,    69,    70,     0,
       0,    71,    72,    73,    74,    62,     0,    63,     0,     0,
      95,     0,     0,    64,    65,    66,    67,    68,    69,    70,
       0,     0,    71,    72,    73,    74,    62,     0,    63,     0,
       0,   119,     0,     0,    64,    65,    66,    67,    68,    69,
      70,     0,     0,    71,    72,    73,    74,    62,     0,    63,
       0,     0,   132,     0,     0,    64,    65,    66,    67,    68,
      69,    70,     0,     0,    71,    72,    73,    74,    62,     0,
      63,   130,     0,     0,     0,     0,    64,    65,    66,    67,
      68,    69,    70,     0,     0,    71,    72,    73,    74,    62,
       0,    63,   131,     0,     0,     0,     0,    64,    65,    66,
      67,    68,    69,    70,    62,     0,    71,    72,    73,    74,
       0,     0,    64,    65,    66,    67,    68,    69,    70,     0,
       0,    71,    72,    73,    74,    64,    65,    66,    67,    68,
      -5,    -5,     0,     0,    71,    72,    73,    74,    64,    65,
      66,    67,    68,    69,    70,     0,     0,    71,    72,    73,
      74
};

static const yytype_int16 yycheck[] =
{
       9,    26,     3,    12,   118,   122,    46,    48,    17,    46,
      18,    19,    21,    76,    54,    97,    98,    54,    48,    48,
     134,   138,    33,    34,    35,    26,    55,     3,    50,    50,
       3,    56,     3,     0,    43,    44,    48,   119,   120,    49,
     154,    48,     3,     3,     3,    50,    48,    51,   162,     3,
      45,    49,    53,    49,    48,    64,    65,    66,    67,    68,
      69,    70,    71,    72,    73,    74,   129,    76,   150,    78,
      51,    49,    81,   155,    83,    44,    85,    49,    30,   161,
       3,     4,    16,    45,    49,    21,    38,    39,   145,    -1,
      13,    14,    -1,    -1,    46,   158,    19,    -1,    -1,    -1,
      -1,    24,    54,    26,    27,    28,    29,    -1,    -1,    32,
      -1,    -1,   121,    -1,    -1,    38,    39,   126,   127,    -1,
     129,    -1,   147,    -1,     0,    48,   135,     3,     4,    -1,
      53,    -1,    -1,    -1,    -1,    -1,    -1,    13,    14,    15,
      -1,    17,    18,    19,    20,    21,    22,    -1,    24,   158,
      26,    27,    28,    29,    -1,    -1,    32,    -1,    -1,    -1,
      -1,    -1,    38,    39,    -1,    -1,    -1,     0,    44,    45,
       3,     4,    48,    -1,    50,    -1,    -1,    53,    -1,    -1,
      13,    14,    15,    -1,    17,    18,    19,    20,    21,    22,
      -1,    24,    -1,    26,    27,    28,    29,    -1,    -1,    32,
      -1,    -1,    -1,    -1,    -1,    38,    39,    -1,    -1,    -1,
      -1,    44,     3,     4,    -1,    48,    -1,    50,    -1,    -1,
      53,    -1,    13,    14,    15,    -1,    17,    18,    19,    20,
      21,    22,    -1,    24,    -1,    26,    27,    28,    29,    -1,
      -1,    32,    -1,    -1,    -1,    -1,    -1,    38,    39,    -1,
      -1,    -1,    -1,    44,    45,     3,     4,    48,    -1,    50,
      -1,    -1,    53,    -1,    -1,    13,    14,    15,    -1,    17,
      18,    19,    20,    21,    22,    -1,    24,    -1,    26,    27,
      28,    29,    -1,    -1,    32,    -1,    -1,     3,     4,    -1,
      38,    39,    -1,    -1,    -1,    -1,    44,    13,    14,    -1,
      48,    -1,    50,    -1,    -1,    53,    -1,    -1,    24,    -1,
      26,    27,    28,    29,    -1,    -1,    32,     3,     4,    -1,
      -1,    -1,    38,    39,    -1,    -1,    -1,    13,    14,    -1,
      -1,    -1,    48,    -1,    50,    -1,    -1,    53,    24,    -1,
      26,    27,    28,    29,    -1,    -1,    32,    31,    32,    33,
      34,    35,    38,    39,    -1,    -1,    40,    41,    42,    43,
      -1,    23,    48,    25,    -1,    -1,    -1,    53,    -1,    31,
      32,    33,    34,    35,    36,    37,    -1,    -1,    40,    41,
      42,    43,    23,    -1,    25,    -1,    -1,    -1,    50,    -1,
      31,    32,    33,    34,    35,    36,    37,    -1,    -1,    40,
      41,    42,    43,    23,    -1,    25,    -1,    -1,    -1,    50,
      -1,    31,    32,    33,    34,    35,    36,    37,    -1,    -1,
      40,    41,    42,    43,    23,    -1,    25,    -1,    -1,    -1,
      50,    -1,    31,    32,    33,    34,    35,    36,    37,    -1,
      -1,    40,    41,    42,    43,    23,    -1,    25,    -1,    -1,
      49,    -1,    -1,    31,    32,    33,    34,    35,    36,    37,
      -1,    -1,    40,    41,    42,    43,    23,    -1,    25,    -1,
      -1,    49,    -1,    -1,    31,    32,    33,    34,    35,    36,
      37,    -1,    -1,    40,    41,    42,    43,    23,    -1,    25,
      -1,    -1,    49,    -1,    -1,    31,    32,    33,    34,    35,
      36,    37,    -1,    -1,    40,    41,    42,    43,    23,    -1,
      25,    47,    -1,    -1,    -1,    -1,    31,    32,    33,    34,
      35,    36,    37,    -1,    -1,    40,    41,    42,    43,    23,
      -1,    25,    47,    -1,    -1,    -1,    -1,    31,    32,    33,
      34,    35,    36,    37,    23,    -1,    40,    41,    42,    43,
      -1,    -1,    31,    32,    33,    34,    35,    36,    37,    -1,
      -1,    40,    41,    42,    43,    31,    32,    33,    34,    35,
      36,    37,    -1,    -1,    40,    41,    42,    43,    31,    32,
      33,    34,    35,    36,    37,    -1,    -1,    40,    41,    42,
      43
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     3,     4,    13,    14,    15,    17,    18,    19,    20,
      21,    22,    24,    26,    27,    28,    29,    32,    38,    39,
      44,    48,    50,    53,    59,    60,    61,    62,    65,    66,
      67,    68,    69,    70,    71,    74,    76,    80,    82,    83,
      85,    86,    89,    48,    48,     3,    78,    50,    62,    50,
      50,    62,     3,    62,    68,    68,    75,    62,    76,     3,
       0,    60,    23,    25,    31,    32,    33,    34,    35,    36,
      37,    40,    41,    42,    43,    50,    48,    55,    30,    38,
      39,    46,    54,    46,    54,    48,    84,    62,    62,    72,
      73,    77,    48,    50,    60,    49,    49,    63,    64,    62,
      62,    62,    62,    62,    62,    62,    62,    62,    62,    62,
      72,     3,    62,    62,     3,    62,     3,    62,    90,    49,
      50,    51,    48,     3,    81,    45,    90,    90,    49,    48,
      47,    47,    49,    61,    90,    90,    62,    81,    51,    49,
      62,    62,    72,    61,    62,    49,    81,    44,    79,    49,
      16,    50,    79,    60,    90,    87,    45,    61,    90,    72,
      49,    88,    90,    61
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
#line 73 "parser.y"
    {
                 //symbolTable.print();
              ;}
    break;

  case 3:

/* Line 1455 of yacc.c  */
#line 80 "parser.y"
    {
                (yyval.exprVal) = newexpr(nil_e);
                (yyval.exprVal)->nextlist = merge((yyvsp[(1) - (2)].exprVal)->nextlist, (yyvsp[(2) - (2)].exprVal)->nextlist);
              ;}
    break;

  case 4:

/* Line 1455 of yacc.c  */
#line 85 "parser.y"
    {
                 (yyval.exprVal) = newexpr(nil_e);  // Empty statement list has empty nextlist
              ;}
    break;

  case 5:

/* Line 1455 of yacc.c  */
#line 90 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = newexpr(nil_e);
                  // No nextlist needs to be added here
                ;}
    break;

  case 6:

/* Line 1455 of yacc.c  */
#line 95 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from ifstmt
                ;}
    break;

  case 7:

/* Line 1455 of yacc.c  */
#line 99 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from whilestmt
                ;}
    break;

  case 8:

/* Line 1455 of yacc.c  */
#line 103 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from forstmt
                ;}
    break;

  case 9:

/* Line 1455 of yacc.c  */
#line 107 "parser.y"
    {
                  (yyval.exprVal) = newexpr(nil_e);  // No nextlist needed for return
                ;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 111 "parser.y"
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
#line 122 "parser.y"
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
#line 132 "parser.y"
    {
                resettemp();
                (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from block
              ;}
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 136 "parser.y"
    {
                resettemp();
                (yyval.exprVal) = newexpr(nil_e);  // Function definitions don't need a nextlist
              ;}
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 140 "parser.y"
    {
                resettemp();
                (yyval.exprVal) = newexpr(nil_e);  // Empty statements don't need a nextlist
              ;}
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 146 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 148 "parser.y"
    {
    expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
    emit(add,  (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = res->sym;
;}
    break;

  case 17:

/* Line 1455 of yacc.c  */
#line 154 "parser.y"
    {
    expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
    emit(sub,  (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = res->sym;
;}
    break;

  case 18:

/* Line 1455 of yacc.c  */
#line 160 "parser.y"
    {
    expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
    emit(mul,  (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = res->sym;
;}
    break;

  case 19:

/* Line 1455 of yacc.c  */
#line 166 "parser.y"
    {
    expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
    emit(divi, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = res->sym;
;}
    break;

  case 20:

/* Line 1455 of yacc.c  */
#line 172 "parser.y"
    {
    expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
    emit(mod,  (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = res->sym;
;}
    break;

  case 21:

/* Line 1455 of yacc.c  */
#line 178 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_less); ;}
    break;

  case 22:

/* Line 1455 of yacc.c  */
#line 179 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_lesseq); ;}
    break;

  case 23:

/* Line 1455 of yacc.c  */
#line 180 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_greater); ;}
    break;

  case 24:

/* Line 1455 of yacc.c  */
#line 181 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_greatereq); ;}
    break;

  case 25:

/* Line 1455 of yacc.c  */
#line 182 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_eq); ;}
    break;

  case 26:

/* Line 1455 of yacc.c  */
#line 183 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_noteq); ;}
    break;

  case 27:

/* Line 1455 of yacc.c  */
#line 185 "parser.y"
    { 
      /* 1) as soon as you see “AND”, turn the LHS into a partial‐bool */
      savedL = ((yyvsp[(1) - (2)].exprVal)->type==boolexpr_e ? (yyvsp[(1) - (2)].exprVal) : make_bool((yyvsp[(1) - (2)].exprVal)));
    ;}
    break;

  case 28:

/* Line 1455 of yacc.c  */
#line 190 "parser.y"
    {
      /* 2) backpatch all LHS‐true exits to the spot marked by M ($2) */
      backpatch(savedL->truelist, (yyvsp[(4) - (5)].quad));

      /* 3) ensure RHS is also in partial‐bool form */
      expr *R = ((yyvsp[(5) - (5)].exprVal)->type==boolexpr_e ? (yyvsp[(5) - (5)].exprVal) : make_bool((yyvsp[(5) - (5)].exprVal)));

      /* 4) build the combined boolean expr */
      (yyval.exprVal) = newexpr(boolexpr_e);
      (yyval.exprVal)->truelist  = R->truelist;                            // only true if RHS is true
      (yyval.exprVal)->falselist = merge(savedL->falselist, R->falselist); // false if either side is false
    ;}
    break;

  case 29:

/* Line 1455 of yacc.c  */
#line 205 "parser.y"
    {
      /* 1) partial‐bool the LHS now */
      savedL = ((yyvsp[(1) - (2)].exprVal)->type==boolexpr_e ? (yyvsp[(1) - (2)].exprVal) : make_bool((yyvsp[(1) - (2)].exprVal)));
    ;}
    break;

  case 30:

/* Line 1455 of yacc.c  */
#line 210 "parser.y"
    {
      /* 2) backpatch all LHS‐false exits to here ($2) */
      backpatch(savedL->falselist, (yyvsp[(4) - (5)].quad));

      /* 3) partial‐bool the RHS */
      expr *R = ((yyvsp[(5) - (5)].exprVal)->type==boolexpr_e ? (yyvsp[(5) - (5)].exprVal) : make_bool((yyvsp[(5) - (5)].exprVal)));

      /* 4) combine into one boolean expr */
      (yyval.exprVal) = newexpr(boolexpr_e);
      (yyval.exprVal)->truelist  = merge(savedL->truelist,  R->truelist); // true if either side true
      (yyval.exprVal)->falselist = R->falselist;                         // false only if both false
    ;}
    break;

  case 31:

/* Line 1455 of yacc.c  */
#line 222 "parser.y"
    {
    expr* res = isTemp((yyvsp[(2) - (2)].exprVal)) ? (yyvsp[(2) - (2)].exprVal) : newtemp();
    emit(uminus, (yyvsp[(2) - (2)].exprVal), nullptr, res);
    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = res->sym;
;}
    break;

  case 32:

/* Line 1455 of yacc.c  */
#line 228 "parser.y"
    {
      expr* operand = ((yyvsp[(2) - (2)].exprVal)->type==boolexpr_e ? (yyvsp[(2) - (2)].exprVal) : make_bool((yyvsp[(2) - (2)].exprVal)));
      (yyval.exprVal) = newexpr(boolexpr_e);
      (yyval.exprVal)->truelist  = operand->falselist;
      (yyval.exprVal)->falselist = operand->truelist;
  ;}
    break;

  case 33:

/* Line 1455 of yacc.c  */
#line 235 "parser.y"
    {
    // prefix 
    if (!checkAssignable(symbolTable, (yyvsp[(2) - (2)].exprVal)->sym, yylineno)) YYERROR;
    if ((yyvsp[(2) - (2)].exprVal)->type == tableitem_e) {
      // tableMember: read old, add 1, store back, return new
      expr* old = emit_iftableitem((yyvsp[(2) - (2)].exprVal));
      expr* one = newexpr_constnum(1);
      expr* added = newtemp();
      emit(add, old, one, added);
      emit(tablesetelem, (yyvsp[(2) - (2)].exprVal)->index, added, (yyvsp[(2) - (2)].exprVal));
      (yyval.exprVal) = emit_iftableitem((yyvsp[(2) - (2)].exprVal));
    } else {
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(add, (yyvsp[(2) - (2)].exprVal), one, tmp);
      emit(assign, tmp, nullptr, (yyvsp[(2) - (2)].exprVal));
      (yyval.exprVal) = (yyvsp[(2) - (2)].exprVal);
    }
  ;}
    break;

  case 34:

/* Line 1455 of yacc.c  */
#line 254 "parser.y"
    {
    // postfix 
    if (!checkAssignable(symbolTable, (yyvsp[(1) - (2)].exprVal)->sym, yylineno)) YYERROR;
    if ((yyvsp[(1) - (2)].exprVal)->type == tableitem_e) {
      expr* old = emit_iftableitem((yyvsp[(1) - (2)].exprVal));
      expr* one = newexpr_constnum(1);
      expr* added = newtemp();
      emit(add, old, one, added);
      emit(tablesetelem, (yyvsp[(1) - (2)].exprVal)->index, added, (yyvsp[(1) - (2)].exprVal));
      (yyval.exprVal) = old;
    } else {
      expr* old = newexpr(arithexpr_e); old->sym = (yyvsp[(1) - (2)].exprVal)->sym;
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(add, (yyvsp[(1) - (2)].exprVal), one, tmp);
      emit(assign, tmp, nullptr, (yyvsp[(1) - (2)].exprVal));
      (yyval.exprVal) = old;
    }
  ;}
    break;

  case 35:

/* Line 1455 of yacc.c  */
#line 273 "parser.y"
    {
    // prefix --
    if (!checkAssignable(symbolTable, (yyvsp[(2) - (2)].exprVal)->sym, yylineno)) YYERROR;
    if ((yyvsp[(2) - (2)].exprVal)->type == tableitem_e) {
      expr* old = emit_iftableitem((yyvsp[(2) - (2)].exprVal));
      expr* one = newexpr_constnum(1);
      expr* subd = newtemp();
      emit(sub, old, one, subd);
      emit(tablesetelem, (yyvsp[(2) - (2)].exprVal)->index, subd, (yyvsp[(2) - (2)].exprVal));
      (yyval.exprVal) = emit_iftableitem((yyvsp[(2) - (2)].exprVal));
    } else {
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(sub, (yyvsp[(2) - (2)].exprVal), one, tmp);
      emit(assign, tmp, nullptr, (yyvsp[(2) - (2)].exprVal));
      (yyval.exprVal) = (yyvsp[(2) - (2)].exprVal);
    }
  ;}
    break;

  case 36:

/* Line 1455 of yacc.c  */
#line 291 "parser.y"
    {
    // postfix --
    if (!checkAssignable(symbolTable, (yyvsp[(1) - (2)].exprVal)->sym, yylineno)) YYERROR;
    if ((yyvsp[(1) - (2)].exprVal)->type == tableitem_e) {
      expr* old = emit_iftableitem((yyvsp[(1) - (2)].exprVal));
      expr* one = newexpr_constnum(1);
      expr* subd = newtemp();
      emit(sub, old, one, subd);
      emit(tablesetelem, (yyvsp[(1) - (2)].exprVal)->index, subd, (yyvsp[(1) - (2)].exprVal));
      (yyval.exprVal) = old;
    } else {
      expr* old = newexpr(arithexpr_e); old->sym = (yyvsp[(1) - (2)].exprVal)->sym;
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(sub, (yyvsp[(1) - (2)].exprVal), one, tmp);
      emit(assign, tmp, nullptr, (yyvsp[(1) - (2)].exprVal));
      (yyval.exprVal) = old;
    }
  ;}
    break;

  case 37:

/* Line 1455 of yacc.c  */
#line 311 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 38:

/* Line 1455 of yacc.c  */
#line 315 "parser.y"
    {
                /* just unwrap the expr inside the () */
                (yyval.exprVal) = (yyvsp[(2) - (3)].exprVal);
                ;}
    break;

  case 39:

/* Line 1455 of yacc.c  */
#line 322 "parser.y"
    {
                if ((yyvsp[(1) - (1)].exprVal)->type == tableitem_e) {
                    (yyval.exprVal) = emit_iftableitem((yyvsp[(1) - (1)].exprVal));
                } else {
                    (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
                }
                ;}
    break;

  case 40:

/* Line 1455 of yacc.c  */
#line 333 "parser.y"
    {
      /* 1) Flatten RHS booleans if needed */
      expr* rhs = (yyvsp[(3) - (3)].exprVal);
      if (rhs->type == boolexpr_e) rhs = emit_bool(rhs);

      if ((yyvsp[(1) - (3)].exprVal)->type == tableitem_e) {
        /* 2a) Store into the table */
          emit(tablesetelem,
         (yyvsp[(1) - (3)].exprVal)->index,   // ARG1 = index
         rhs,         // ARG2 = value
         (yyvsp[(1) - (3)].exprVal));         // RESULT = table
        /* 2b) Chain‐get that element back as the value of the whole “lvalue=…” */
        (yyval.exprVal) = emit_iftableitem((yyvsp[(1) - (3)].exprVal));
        (yyval.exprVal)->type = assignexpr_e;
      }
      else {
        /* 3) Simple variable assignment */
        emit(assign, rhs, nullptr, (yyvsp[(1) - (3)].exprVal));
        /* 4) Chain into a hidden temp for the value of the expression */
        expr* tmp = newexpr(assignexpr_e);
        tmp->sym = newtemp()->sym;
        emit(assign, (yyvsp[(1) - (3)].exprVal), nullptr, tmp);
        (yyval.exprVal) = tmp;
      }
  ;}
    break;

  case 41:

/* Line 1455 of yacc.c  */
#line 364 "parser.y"
    { (yyval.exprVal) = emit_iftableitem((yyvsp[(1) - (1)].exprVal)); ;}
    break;

  case 42:

/* Line 1455 of yacc.c  */
#line 365 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 43:

/* Line 1455 of yacc.c  */
#line 366 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 44:

/* Line 1455 of yacc.c  */
#line 367 "parser.y"
    { /* table literals TBD */ ;}
    break;

  case 45:

/* Line 1455 of yacc.c  */
#line 368 "parser.y"
    { (yyval.exprVal) = (yyvsp[(2) - (3)].exprVal); ;}
    break;

  case 46:

/* Line 1455 of yacc.c  */
#line 369 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 47:

/* Line 1455 of yacc.c  */
#line 374 "parser.y"
    {
      Symbol* sym = handlePlainIdentifier(symbolTable, *(yyvsp[(1) - (1)].str), yylineno);
      if (!sym) YYERROR;
      (yyval.exprVal) = newexpr(var_e);
      (yyval.exprVal)->sym = sym;
    ;}
    break;

  case 48:

/* Line 1455 of yacc.c  */
#line 380 "parser.y"
    {
      Symbol* sym = handleLocalIdentifier(symbolTable, *(yyvsp[(2) - (2)].str), yylineno);
      if (!sym) YYERROR;
      (yyval.exprVal) = newexpr(var_e);
      (yyval.exprVal)->sym = sym;
    ;}
    break;

  case 49:

/* Line 1455 of yacc.c  */
#line 386 "parser.y"
    {
      Symbol* sym = handleGlobalIdentifier(symbolTable, *(yyvsp[(2) - (2)].str), yylineno);
      if (!sym) YYERROR;
      (yyval.exprVal) = newexpr(var_e);
      (yyval.exprVal)->sym = sym;
    ;}
    break;

  case 50:

/* Line 1455 of yacc.c  */
#line 392 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 51:

/* Line 1455 of yacc.c  */
#line 398 "parser.y"
    {
      (yyval.exprVal) = member_item((yyvsp[(1) - (3)].exprVal), *(yyvsp[(3) - (3)].str));
    ;}
    break;

  case 52:

/* Line 1455 of yacc.c  */
#line 401 "parser.y"
    {
      (yyval.exprVal) = member_item((yyvsp[(1) - (3)].exprVal), *(yyvsp[(3) - (3)].str));
    ;}
    break;

  case 53:

/* Line 1455 of yacc.c  */
#line 404 "parser.y"
    {
      expr* base = emit_iftableitem((yyvsp[(1) - (4)].exprVal));
      (yyval.exprVal) = newexpr(tableitem_e);
      (yyval.exprVal)->sym   = base->sym;
      (yyval.exprVal)->index = (yyvsp[(3) - (4)].exprVal);
    ;}
    break;

  case 54:

/* Line 1455 of yacc.c  */
#line 410 "parser.y"
    {
      expr* base = emit_iftableitem((yyvsp[(1) - (4)].exprVal));
      (yyval.exprVal) = newexpr(tableitem_e);
      (yyval.exprVal)->sym   = base->sym;
      (yyval.exprVal)->index = (yyvsp[(3) - (4)].exprVal);
    ;}
    break;

  case 55:

/* Line 1455 of yacc.c  */
#line 423 "parser.y"
    {
      /* primary→function address */
           // flatten any chained table lookups
      expr* funcAddr = flattenTableChain((yyvsp[(1) - (4)].exprVal));
     emit(call, funcAddr, nullptr, nullptr);


      expr* result = newtemp();
      emit(getretval, nullptr, nullptr, result);
      (yyval.exprVal) = result;
    ;}
    break;

  case 56:

/* Line 1455 of yacc.c  */
#line 441 "parser.y"
    {
      /* build tableitem_e for obj.method */
      expr* meth = newexpr(tableitem_e);
      meth->sym   = (yyvsp[(1) - (6)].exprVal)->sym;
      meth->index = newexpr_conststring(*(yyvsp[(3) - (6)].str));

      /* fetch the function address */
      expr* funcAddr = emit_iftableitem(meth);

      /* first arg = the object itself */
      emit(param, (yyvsp[(1) - (6)].exprVal), nullptr, nullptr);
      /* elist has done the rest */

      /* call + getretval */
      emit(call, funcAddr, nullptr, nullptr);
      expr* result = newtemp();
      emit(getretval, nullptr, nullptr, result);
      (yyval.exprVal) = result;
    ;}
    break;

  case 57:

/* Line 1455 of yacc.c  */
#line 463 "parser.y"
    {
      /* no args → nothing to emit */
    ;}
    break;

  case 58:

/* Line 1455 of yacc.c  */
#line 467 "parser.y"
    { /* expr_list has already emitted all `param` quads */ ;}
    break;

  case 59:

/* Line 1455 of yacc.c  */
#line 472 "parser.y"
    {
      /* push one arg */
      emit(param, (yyvsp[(1) - (1)].exprVal), nullptr, nullptr);
    ;}
    break;

  case 60:

/* Line 1455 of yacc.c  */
#line 477 "parser.y"
    {
      /* push next arg */
      emit(param, (yyvsp[(3) - (3)].exprVal), nullptr, nullptr);
    ;}
    break;

  case 61:

/* Line 1455 of yacc.c  */
#line 520 "parser.y"
    {
                  // Enter a new non-function scope
                  symbolTable.enterScope(false);
              ;}
    break;

  case 62:

/* Line 1455 of yacc.c  */
#line 525 "parser.y"
    {
                  // Exit the scope when leaving the block
                  symbolTable.exitScope();
                   (yyval.exprVal) = (yyvsp[(3) - (4)].exprVal); 
              ;}
    break;

  case 63:

/* Line 1455 of yacc.c  */
#line 533 "parser.y"
    {
                /* create and enter the new function symbol */
                Symbol* sym = handleFunctionDefinition(symbolTable, *(yyvsp[(2) - (2)].str), yylineno);
                if (!sym) YYERROR;
                contextTracker.enterFunction();
                /* stash the Symbol* in the <sym> field of this production */
                (yyvsp[(1) - (2)].sym) = sym;
                 emit(funcstart, nullptr, nullptr, newexpr_conststring(sym->name));
                ;}
    break;

  case 64:

/* Line 1455 of yacc.c  */
#line 543 "parser.y"
    {
                /* exit function scope */
                contextTracker.exitFunction();
                symbolTable.exitScope(true);
                emit(funcend, nullptr, nullptr, newexpr_conststring((yyvsp[(1) - (7)].sym)->name));
                /* now wrap that Symbol* into an expr* */
                expr* fe = newexpr(programfunc_e);
                fe->sym = (yyvsp[(1) - (7)].sym);
                (yyval.exprVal) = fe;
                ;}
    break;

  case 65:

/* Line 1455 of yacc.c  */
#line 556 "parser.y"
    {
                /* generate a unique name */
                static int anonCount = 0;
                char tmpname[32];
                sprintf(tmpname, "$anon%d", anonCount++);
                Symbol* sym = handleFunctionDefinition(symbolTable, tmpname, yylineno);
                if (!sym) YYERROR;
                contextTracker.enterFunction();
                (yyvsp[(1) - (1)].sym) = sym;
                ;}
    break;

  case 66:

/* Line 1455 of yacc.c  */
#line 567 "parser.y"
    {
                symbolTable.exitScope(true);
                contextTracker.exitFunction();

                expr* fe = newexpr(programfunc_e);
                fe->sym = (yyvsp[(1) - (6)].sym);
                (yyval.exprVal) = fe;
                ;}
    break;

  case 68:

/* Line 1455 of yacc.c  */
#line 583 "parser.y"
    { (yyval.exprVal) = newexpr_constnum((yyvsp[(1) - (1)].intval)); ;}
    break;

  case 69:

/* Line 1455 of yacc.c  */
#line 584 "parser.y"
    { (yyval.exprVal) = newexpr_constnum((yyvsp[(1) - (1)].floatval)); ;}
    break;

  case 70:

/* Line 1455 of yacc.c  */
#line 585 "parser.y"
    { (yyval.exprVal) = newexpr_conststring(*(yyvsp[(1) - (1)].str)); ;}
    break;

  case 71:

/* Line 1455 of yacc.c  */
#line 586 "parser.y"
    { (yyval.exprVal) = newexpr(nil_e); ;}
    break;

  case 72:

/* Line 1455 of yacc.c  */
#line 587 "parser.y"
    { (yyval.exprVal) = newexpr_constbool(true); ;}
    break;

  case 73:

/* Line 1455 of yacc.c  */
#line 588 "parser.y"
    { (yyval.exprVal) = newexpr_constbool(false); ;}
    break;

  case 74:

/* Line 1455 of yacc.c  */
#line 592 "parser.y"
    {
              ;}
    break;

  case 75:

/* Line 1455 of yacc.c  */
#line 595 "parser.y"
    {
                  // First formal parameter - use the handler function
                  Symbol* sym = handleFormalParameter(symbolTable, *(yyvsp[(1) - (1)].str), yylineno);
                  if (!sym) {
                      // Error already reported by the handler function
                      YYERROR;
                  }
              ;}
    break;

  case 76:

/* Line 1455 of yacc.c  */
#line 604 "parser.y"
    {
                  // Formal parameter followed by more parameters - use the handler function
                  Symbol* sym = handleFormalParameter(symbolTable, *(yyvsp[(1) - (3)].str), yylineno);
                  if (!sym) {
                      // Error already reported by the handler function
                      YYERROR;
                  }
              ;}
    break;

  case 77:

/* Line 1455 of yacc.c  */
#line 613 "parser.y"
    {
          expr* bexpr = make_bool((yyvsp[(3) - (9)].exprVal));
          
          // If expr is true, execute first stmt
          backpatch(bexpr->truelist, (yyvsp[(5) - (9)].quad));
          
          // If expr is false, execute second stmt
          backpatch(bexpr->falselist, (yyvsp[(8) - (9)].quad));
          
          // Create a jump to skip the else part when if-branch executes
          quad_list* skipElse = newlist(nextquad());
          emit(jump, nullptr, nullptr, nullptr);
          
          // Backpatch the skip jump after we know where to jump to
          backpatch(skipElse, nextquad());
          
          // After either stmt, continue
          (yyval.exprVal) = newexpr(nil_e);
          (yyval.exprVal)->nextlist = merge((yyvsp[(6) - (9)].exprVal)->nextlist, (yyvsp[(9) - (9)].exprVal)->nextlist);
      ;}
    break;

  case 78:

/* Line 1455 of yacc.c  */
#line 633 "parser.y"
    {
           expr* bexpr = make_bool((yyvsp[(3) - (6)].exprVal));
            backpatch(bexpr->truelist, (yyvsp[(5) - (6)].quad));
            // If expr is false, skip stmt
            // After stmt, continue with next statement
            (yyval.exprVal) = newexpr(nil_e);
            (yyval.exprVal)->nextlist = merge(bexpr->falselist, (yyvsp[(6) - (6)].exprVal)->nextlist);
        ;}
    break;

  case 79:

/* Line 1455 of yacc.c  */
#line 644 "parser.y"
    {
      contextTracker.enterLoop();
      (yyvsp[(1) - (1)].quad) = nextquad();    
    ;}
    break;

  case 80:

/* Line 1455 of yacc.c  */
#line 653 "parser.y"
    {
      /* 1) Flatten into one temp (handle both boolexpr and non-bool) */
      expr* tmp = emit_bool((yyvsp[(2) - (3)].exprVal));

      /* 2) Test it to jump into the body on true */
      (yyvsp[(1) - (3)].quad) = nextquad();
      emit(if_eq, tmp, newexpr_constbool(true), nullptr);
    ;}
    break;

  case 81:

/* Line 1455 of yacc.c  */
#line 666 "parser.y"
    {
      /* 1) Patch the if_eq (quad in $2) to land at the body start ($3) */
      backpatch(newlist((yyvsp[(2) - (4)].quad)), (yyvsp[(3) - (4)].quad));

      /* 2) After the body ($4), jump back to the loop-back ($1) */
      backpatch((yyvsp[(4) - (4)].exprVal)->nextlist, (yyvsp[(1) - (4)].quad));
      emit(jump, nullptr, nullptr, newexpr_constnum((yyvsp[(1) - (4)].quad)));

      /* 3) Build the exit list from any breaks in $4 */
      (yyval.exprVal) = newexpr(nil_e);
      (yyval.exprVal)->nextlist = merge((yyvsp[(4) - (4)].exprVal)->breaklist, newlist(nextquad()));

      contextTracker.exitLoop();
    ;}
    break;

  case 82:

/* Line 1455 of yacc.c  */
#line 684 "parser.y"
    {
             // Make sure the condition is a boolean expression
             if ((yyvsp[(6) - (7)].exprVal)->type != boolexpr_e) {
                 (yyvsp[(6) - (7)].exprVal) = make_bool((yyvsp[(6) - (7)].exprVal));
             }
         ;}
    break;

  case 83:

/* Line 1455 of yacc.c  */
#line 692 "parser.y"
    {
            contextTracker.enterLoop();  // Enter loop context BEFORE processing stmt
         ;}
    break;

  case 84:

/* Line 1455 of yacc.c  */
#line 696 "parser.y"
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

  case 85:

/* Line 1455 of yacc.c  */
#line 727 "parser.y"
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

  case 86:

/* Line 1455 of yacc.c  */
#line 739 "parser.y"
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

  case 87:

/* Line 1455 of yacc.c  */
#line 752 "parser.y"
    {
    (yyval.quad) = nextquad();
  ;}
    break;



/* Line 1455 of yacc.c  */
#line 2684 "parser.tab.cpp"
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
#line 758 "parser.y"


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
