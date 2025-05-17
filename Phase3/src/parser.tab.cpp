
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
#define YYFINAL  70
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   556

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  58
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  36
/* YYNRULES -- Number of rules.  */
#define YYNRULES  94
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
      21,    24,    27,    29,    31,    33,    35,    39,    43,    47,
      51,    55,    59,    63,    67,    71,    75,    79,    84,    89,
      92,    95,    98,   101,   104,   107,   109,   111,   115,   117,
     121,   123,   125,   127,   129,   133,   135,   137,   140,   143,
     145,   149,   153,   158,   163,   168,   175,   176,   178,   180,
     184,   187,   191,   195,   197,   201,   203,   207,   213,   214,
     219,   225,   231,   234,   236,   240,   242,   244,   246,   248,
     250,   252,   253,   255,   259,   266,   276,   278,   282,   287,
     288,   289,   304,   308,   311
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      59,     0,    -1,    60,    -1,    61,    93,    60,    -1,    -1,
      62,    50,    -1,    85,    -1,    88,    -1,    89,    -1,    92,
      -1,    21,    50,    -1,    22,    50,    -1,    77,    -1,    79,
      -1,    50,    -1,    65,    -1,    62,    31,    62,    -1,    62,
      32,    62,    -1,    62,    33,    62,    -1,    62,    34,    62,
      -1,    62,    35,    62,    -1,    62,    41,    62,    -1,    62,
      43,    62,    -1,    62,    40,    62,    -1,    62,    42,    62,
      -1,    62,    36,    62,    -1,    62,    37,    62,    -1,    63,
      23,    93,    62,    -1,    63,    25,    93,    62,    -1,    32,
      62,    -1,    24,    62,    -1,    38,    67,    -1,    67,    38,
      -1,    39,    67,    -1,    67,    39,    -1,    64,    -1,    62,
      -1,    48,    62,    49,    -1,    66,    -1,    67,    30,    62,
      -1,    67,    -1,    69,    -1,    70,    -1,    73,    -1,    48,
      79,    49,    -1,    83,    -1,     3,    -1,    26,     3,    -1,
      53,     3,    -1,    68,    -1,    67,    54,     3,    -1,    68,
      54,     3,    -1,    67,    46,    62,    47,    -1,    68,    46,
      62,    47,    -1,    66,    48,    71,    49,    -1,    66,    55,
       3,    48,    71,    49,    -1,    -1,    72,    -1,    62,    -1,
      72,    51,    62,    -1,    46,    47,    -1,    46,    74,    47,
      -1,    46,    75,    47,    -1,    62,    -1,    74,    51,    62,
      -1,    76,    -1,    75,    51,    76,    -1,    44,    62,    52,
      62,    45,    -1,    -1,    44,    78,    60,    45,    -1,    80,
      48,    84,    49,    82,    -1,    81,    48,    84,    49,    82,
      -1,    19,     3,    -1,    19,    -1,    44,    60,    45,    -1,
      13,    -1,    14,    -1,     4,    -1,    29,    -1,    27,    -1,
      28,    -1,    -1,     3,    -1,     3,    51,    84,    -1,    15,
      48,    62,    49,    93,    61,    -1,    15,    48,    62,    49,
      93,    61,    16,    93,    61,    -1,    17,    -1,    48,    62,
      49,    -1,    86,    87,    93,    61,    -1,    -1,    -1,    18,
      48,    71,    50,    93,    62,    50,    90,    93,    71,    49,
      91,    93,    61,    -1,    20,    62,    50,    -1,    20,    50,
      -1,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,    82,    82,    89,    97,   103,   108,   112,   116,   120,
     123,   134,   145,   149,   153,   159,   161,   167,   173,   179,
     185,   191,   192,   193,   194,   195,   196,   197,   241,   271,
     277,   284,   303,   322,   340,   360,   363,   389,   396,   408,
     474,   475,   476,   477,   478,   479,   484,   490,   496,   502,
     508,   516,   522,   528,   539,   568,   602,   605,   609,   616,
     632,   638,   657,   679,   683,   697,   701,   716,   737,   736,
     749,   767,   784,   801,   820,   832,   833,   834,   835,   836,
     837,   841,   843,   852,   867,   878,   943,   946,   962,  1019,
    1027,  1016,  1061,  1073,  1087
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
  "program", "stmt_list", "stmt", "expr", "bool_operand", "factor",
  "assignexpr", "primary", "lvalue", "member", "normal_call",
  "method_call", "elist", "expr_list", "objectdef", "table_initializers",
  "indexed_initializers", "single_indexed_init", "block", "$@1", "funcdef",
  "funcdef_head_named", "funcdef_head_anon", "function_body", "const",
  "idlist", "ifstmt", "whilestart", "whilecond", "whilestmt", "forstmt",
  "$@2", "$@3", "returnstmt", "M", 0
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
      62,    62,    62,    62,    62,    62,    62,    62,    62,    62,
      62,    62,    62,    62,    62,    62,    63,    64,    64,    65,
      66,    66,    66,    66,    66,    66,    67,    67,    67,    67,
      68,    68,    68,    68,    69,    70,    71,    71,    72,    72,
      73,    73,    73,    74,    74,    75,    75,    76,    78,    77,
      79,    79,    80,    81,    82,    83,    83,    83,    83,    83,
      83,    84,    84,    84,    85,    85,    86,    87,    88,    90,
      91,    89,    92,    92,    93
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     3,     0,     2,     1,     1,     1,     1,
       2,     2,     1,     1,     1,     1,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     4,     4,     2,
       2,     2,     2,     2,     2,     1,     1,     3,     1,     3,
       1,     1,     1,     1,     3,     1,     1,     2,     2,     1,
       3,     3,     4,     4,     4,     6,     0,     1,     1,     3,
       2,     3,     3,     1,     3,     1,     3,     5,     0,     4,
       5,     5,     2,     1,     3,     1,     1,     1,     1,     1,
       1,     0,     1,     3,     6,     9,     1,     3,     4,     0,
       0,    14,     3,     2,     0
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       4,    46,    77,    75,    76,     0,    86,     0,    73,     0,
       0,     0,     0,     0,    79,    80,    78,     0,     0,     0,
      68,     0,     0,    14,     0,     0,     2,    94,    36,     0,
      35,    15,    38,    40,    49,    41,    42,    43,    12,    13,
       0,     0,    45,     6,     0,     7,     8,     9,     0,    56,
      72,    93,    36,    10,    11,    30,    47,    29,    31,    33,
       4,     0,    60,    36,     0,     0,    65,    36,     0,    48,
       1,     4,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     5,    94,    94,    56,     0,     0,    32,
      34,     0,     0,     0,     0,    81,    81,     0,    94,    36,
      58,     0,    57,    92,     0,    36,    61,     0,    62,     0,
      37,    44,     3,    16,    17,    18,    19,    20,    25,    26,
      23,    21,    24,    22,     0,     0,     0,     0,    39,    36,
      50,    36,    51,    82,     0,     0,    36,     0,    94,    94,
       0,    69,     0,    36,    66,    27,    28,    54,    56,    52,
      53,    81,     0,     0,    87,    88,     0,     0,    59,    36,
       0,    83,     4,    70,    71,    84,    36,    67,    55,     0,
      94,    89,    74,     0,    94,    85,    56,     0,    90,    94,
       0,    91
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,   101,   102,    37,    64,    65,    66,    38,
      60,    39,    40,    41,   163,    42,   134,    43,    44,    98,
      45,    46,   174,   179,    47,    71
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -136
static const yytype_int16 yypact[] =
{
     108,  -136,  -136,  -136,  -136,   -17,  -136,   -13,    34,   183,
      -6,    -4,   243,    44,  -136,  -136,  -136,   243,     4,     4,
    -136,   146,   213,  -136,    45,    49,  -136,  -136,   334,     9,
    -136,  -136,   -19,   -21,   -30,  -136,  -136,  -136,  -136,  -136,
       2,     3,  -136,  -136,     5,  -136,  -136,  -136,   243,   243,
    -136,  -136,   354,  -136,  -136,  -136,  -136,  -136,   -26,   -26,
     108,   243,  -136,   279,   -25,   -24,  -136,   394,     6,  -136,
    -136,   108,   243,   243,   243,   243,   243,   243,   243,   243,
     243,   243,   243,  -136,  -136,  -136,   243,    51,   243,  -136,
    -136,   243,    55,   243,    58,    59,    59,   243,  -136,   413,
     300,    24,    27,  -136,    30,   266,  -136,   243,  -136,    36,
    -136,  -136,  -136,     8,     8,  -136,  -136,  -136,   500,   500,
     245,   245,   245,   245,   243,   243,    32,    35,   300,   451,
    -136,   468,  -136,    38,    37,    41,   432,   108,  -136,  -136,
     243,  -136,   243,   313,  -136,   513,   513,  -136,   243,  -136,
    -136,    59,    43,    43,  -136,  -136,   108,   243,   300,   485,
      47,  -136,   108,  -136,  -136,    69,   374,  -136,  -136,    48,
    -136,  -136,  -136,   108,  -136,  -136,   243,    50,  -136,  -136,
     108,  -136
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -136,  -136,   -56,  -135,    -9,  -136,  -136,  -136,  -136,    -8,
    -136,  -136,  -136,   -72,  -136,  -136,  -136,  -136,   -15,  -136,
    -136,    70,  -136,  -136,   -52,  -136,   -95,  -136,  -136,  -136,
    -136,  -136,  -136,  -136,  -136,   -79
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -65
static const yytype_int16 yytable[] =
{
      52,   135,   155,    55,   104,   124,   125,     1,    57,    88,
      58,    59,    63,    67,   126,   112,    93,    89,    90,   137,
      91,   165,   106,   108,    94,    91,   107,   109,    92,    86,
      13,    48,    84,    92,    85,    49,    87,    50,   175,    99,
     100,    74,    75,    76,    53,   181,    54,    56,    69,    70,
      95,    96,   105,    97,   127,   111,   161,    24,   130,   156,
     157,   132,   133,   113,   114,   115,   116,   117,   118,   119,
     120,   121,   122,   123,   139,   141,   160,   100,   140,   128,
      61,   147,   129,   148,   131,   170,   152,   162,   136,   151,
     153,   173,    68,   172,   144,   176,   168,     0,   143,   178,
     180,   164,     0,     0,   177,     0,   169,     0,     0,     0,
       0,     1,     2,     0,     0,   145,   146,     0,     0,     0,
       0,     3,     4,     5,     0,     6,     7,     8,     9,    10,
      11,   158,    12,   159,    13,    14,    15,    16,     0,   100,
      17,     0,     0,     0,     0,     0,    18,    19,   166,     1,
       2,     0,    20,     0,    21,     0,    22,     0,    23,     3,
       4,    24,     0,     0,     0,     0,     0,   100,     0,     0,
      12,     0,    13,    14,    15,    16,     0,     0,    17,     0,
       0,     0,     0,     0,    18,    19,     1,     2,     0,     0,
      61,     0,    21,    62,    22,     0,     3,     4,     0,    24,
       0,     0,     0,     0,     0,     0,     0,    12,     0,    13,
      14,    15,    16,     0,     0,    17,     1,     2,     0,     0,
       0,    18,    19,     0,     0,     0,     3,     4,     0,    21,
       0,    22,     8,    51,     0,     0,    24,    12,     0,    13,
      14,    15,    16,     0,     0,    17,     1,     2,     0,     0,
       0,    18,    19,     0,     0,     0,     3,     4,     0,    21,
       0,    22,     0,     0,     0,     0,    24,    12,     0,    13,
      14,    15,    16,     0,     0,    17,    72,    73,    74,    75,
      76,    18,    19,     0,     0,   -65,   -65,   -65,   -65,    21,
       0,    22,     0,     0,     0,     0,    24,    72,    73,    74,
      75,    76,    77,    78,     0,     0,    79,    80,    81,    82,
      72,    73,    74,    75,    76,    77,    78,     0,   142,    79,
      80,    81,    82,   -36,     0,   -36,   -63,     0,     0,     0,
     -63,    72,    73,    74,    75,    76,    77,    78,     0,     0,
      79,    80,    81,    82,    72,    73,    74,    75,    76,    77,
      78,     0,     0,    79,    80,    81,    82,     0,     0,     0,
     -64,     0,     0,     0,   -64,    72,    73,    74,    75,    76,
      77,    78,     0,     0,    79,    80,    81,    82,     0,     0,
       0,     0,     0,     0,    83,    72,    73,    74,    75,    76,
      77,    78,     0,     0,    79,    80,    81,    82,     0,     0,
       0,     0,     0,     0,   103,    72,    73,    74,    75,    76,
      77,    78,     0,     0,    79,    80,    81,    82,     0,     0,
       0,     0,     0,     0,   171,    72,    73,    74,    75,    76,
      77,    78,     0,     0,    79,    80,    81,    82,     0,     0,
       0,     0,     0,   110,    72,    73,    74,    75,    76,    77,
      78,     0,     0,    79,    80,    81,    82,     0,     0,     0,
       0,     0,   138,    72,    73,    74,    75,    76,    77,    78,
       0,     0,    79,    80,    81,    82,     0,     0,     0,     0,
       0,   154,    72,    73,    74,    75,    76,    77,    78,     0,
       0,    79,    80,    81,    82,     0,     0,     0,   149,    72,
      73,    74,    75,    76,    77,    78,     0,     0,    79,    80,
      81,    82,     0,     0,     0,   150,    72,    73,    74,    75,
      76,    77,    78,     0,     0,    79,    80,    81,    82,     0,
     167,    72,    73,    74,    75,    76,   -65,   -65,     0,     0,
      79,    80,    81,    82,    72,    73,    74,    75,    76,    77,
      78,     0,     0,    79,    80,    81,    82
};

static const yytype_int16 yycheck[] =
{
       9,    96,   137,    12,    60,    84,    85,     3,    17,    30,
      18,    19,    21,    22,    86,    71,    46,    38,    39,    98,
      46,   156,    47,    47,    54,    46,    51,    51,    54,    48,
      26,    48,    23,    54,    25,    48,    55,     3,   173,    48,
      49,    33,    34,    35,    50,   180,    50,     3,     3,     0,
      48,    48,    61,    48,     3,    49,   151,    53,     3,   138,
     139,     3,     3,    72,    73,    74,    75,    76,    77,    78,
      79,    80,    81,    82,    50,    45,   148,    86,    51,    88,
      44,    49,    91,    48,    93,    16,    49,    44,    97,    51,
      49,   170,    22,    45,   109,   174,    49,    -1,   107,    49,
     179,   153,    -1,    -1,   176,    -1,   162,    -1,    -1,    -1,
      -1,     3,     4,    -1,    -1,   124,   125,    -1,    -1,    -1,
      -1,    13,    14,    15,    -1,    17,    18,    19,    20,    21,
      22,   140,    24,   142,    26,    27,    28,    29,    -1,   148,
      32,    -1,    -1,    -1,    -1,    -1,    38,    39,   157,     3,
       4,    -1,    44,    -1,    46,    -1,    48,    -1,    50,    13,
      14,    53,    -1,    -1,    -1,    -1,    -1,   176,    -1,    -1,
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
      27,    28,    29,    -1,    -1,    32,    31,    32,    33,    34,
      35,    38,    39,    -1,    -1,    40,    41,    42,    43,    46,
      -1,    48,    -1,    -1,    -1,    -1,    53,    31,    32,    33,
      34,    35,    36,    37,    -1,    -1,    40,    41,    42,    43,
      31,    32,    33,    34,    35,    36,    37,    -1,    52,    40,
      41,    42,    43,    23,    -1,    25,    47,    -1,    -1,    -1,
      51,    31,    32,    33,    34,    35,    36,    37,    -1,    -1,
      40,    41,    42,    43,    31,    32,    33,    34,    35,    36,
      37,    -1,    -1,    40,    41,    42,    43,    -1,    -1,    -1,
      47,    -1,    -1,    -1,    51,    31,    32,    33,    34,    35,
      36,    37,    -1,    -1,    40,    41,    42,    43,    -1,    -1,
      -1,    -1,    -1,    -1,    50,    31,    32,    33,    34,    35,
      36,    37,    -1,    -1,    40,    41,    42,    43,    -1,    -1,
      -1,    -1,    -1,    -1,    50,    31,    32,    33,    34,    35,
      36,    37,    -1,    -1,    40,    41,    42,    43,    -1,    -1,
      -1,    -1,    -1,    -1,    50,    31,    32,    33,    34,    35,
      36,    37,    -1,    -1,    40,    41,    42,    43,    -1,    -1,
      -1,    -1,    -1,    49,    31,    32,    33,    34,    35,    36,
      37,    -1,    -1,    40,    41,    42,    43,    -1,    -1,    -1,
      -1,    -1,    49,    31,    32,    33,    34,    35,    36,    37,
      -1,    -1,    40,    41,    42,    43,    -1,    -1,    -1,    -1,
      -1,    49,    31,    32,    33,    34,    35,    36,    37,    -1,
      -1,    40,    41,    42,    43,    -1,    -1,    -1,    47,    31,
      32,    33,    34,    35,    36,    37,    -1,    -1,    40,    41,
      42,    43,    -1,    -1,    -1,    47,    31,    32,    33,    34,
      35,    36,    37,    -1,    -1,    40,    41,    42,    43,    -1,
      45,    31,    32,    33,    34,    35,    36,    37,    -1,    -1,
      40,    41,    42,    43,    31,    32,    33,    34,    35,    36,
      37,    -1,    -1,    40,    41,    42,    43
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     3,     4,    13,    14,    15,    17,    18,    19,    20,
      21,    22,    24,    26,    27,    28,    29,    32,    38,    39,
      44,    46,    48,    50,    53,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    73,    77,    79,
      80,    81,    83,    85,    86,    88,    89,    92,    48,    48,
       3,    50,    62,    50,    50,    62,     3,    62,    67,    67,
      78,    44,    47,    62,    74,    75,    76,    62,    79,     3,
       0,    93,    31,    32,    33,    34,    35,    36,    37,    40,
      41,    42,    43,    50,    23,    25,    48,    55,    30,    38,
      39,    46,    54,    46,    54,    48,    48,    48,    87,    62,
      62,    71,    72,    50,    60,    62,    47,    51,    47,    51,
      49,    49,    60,    62,    62,    62,    62,    62,    62,    62,
      62,    62,    62,    62,    93,    93,    71,     3,    62,    62,
       3,    62,     3,     3,    84,    84,    62,    93,    49,    50,
      51,    45,    52,    62,    76,    62,    62,    49,    48,    47,
      47,    51,    49,    49,    49,    61,    93,    93,    62,    62,
      71,    84,    44,    82,    82,    61,    62,    45,    49,    60,
      16,    50,    45,    93,    90,    61,    93,    71,    49,    91,
      93,    61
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
#line 83 "parser.y"
    {
                 //symbolTable.print();
              ;}
    break;

  case 3:

/* Line 1455 of yacc.c  */
#line 90 "parser.y"
    {
                if ((yyvsp[(1) - (3)].exprVal)) backpatch((yyvsp[(1) - (3)].exprVal)->nextlist, (yyvsp[(2) - (3)].quad)); // Patch prev_stmt's fall-through/exits to start of next
                (yyval.exprVal) = newexpr(nil_e);
                if ((yyvsp[(3) - (3)].exprVal)) (yyval.exprVal)->nextlist = (yyvsp[(3) - (3)].exprVal)->nextlist; // Overall nextlist is from the tail
                else (yyval.exprVal)->nextlist = nullptr;
              ;}
    break;

  case 4:

/* Line 1455 of yacc.c  */
#line 97 "parser.y"
    {
                 (yyval.exprVal) = newexpr(nil_e);
                 (yyval.exprVal)->nextlist = nullptr;
              ;}
    break;

  case 5:

/* Line 1455 of yacc.c  */
#line 103 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = newexpr(nil_e);
                  // No nextlist needs to be added here
                ;}
    break;

  case 6:

/* Line 1455 of yacc.c  */
#line 108 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from ifstmt
                ;}
    break;

  case 7:

/* Line 1455 of yacc.c  */
#line 112 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from whilestmt
                ;}
    break;

  case 8:

/* Line 1455 of yacc.c  */
#line 116 "parser.y"
    {
                  resettemp();
                  (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from forstmt
                ;}
    break;

  case 9:

/* Line 1455 of yacc.c  */
#line 120 "parser.y"
    {
                  (yyval.exprVal) = newexpr(nil_e);  // No nextlist needed for return
                ;}
    break;

  case 10:

/* Line 1455 of yacc.c  */
#line 124 "parser.y"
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
#line 135 "parser.y"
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
#line 145 "parser.y"
    {
                resettemp();
                (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);  // Pass through the nextlist from block
              ;}
    break;

  case 13:

/* Line 1455 of yacc.c  */
#line 149 "parser.y"
    {
                resettemp();
                (yyval.exprVal) = newexpr(nil_e);  // Function definitions don't need a nextlist
              ;}
    break;

  case 14:

/* Line 1455 of yacc.c  */
#line 153 "parser.y"
    {
                resettemp();
                (yyval.exprVal) = newexpr(nil_e);  // Empty statements don't need a nextlist
              ;}
    break;

  case 15:

/* Line 1455 of yacc.c  */
#line 159 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 16:

/* Line 1455 of yacc.c  */
#line 161 "parser.y"
    {
    expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
    emit(add,  (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = res->sym;
;}
    break;

  case 17:

/* Line 1455 of yacc.c  */
#line 167 "parser.y"
    {
    expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
    emit(sub,  (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = res->sym;
;}
    break;

  case 18:

/* Line 1455 of yacc.c  */
#line 173 "parser.y"
    {
    expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
    emit(mul,  (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = res->sym;
;}
    break;

  case 19:

/* Line 1455 of yacc.c  */
#line 179 "parser.y"
    {
    expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
    emit(divi, (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = res->sym;
;}
    break;

  case 20:

/* Line 1455 of yacc.c  */
#line 185 "parser.y"
    {
    expr* res = isTemp((yyvsp[(1) - (3)].exprVal)) ? (yyvsp[(1) - (3)].exprVal) : newtemp();
    emit(mod,  (yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), res);
    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = res->sym;
;}
    break;

  case 21:

/* Line 1455 of yacc.c  */
#line 191 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_less); ;}
    break;

  case 22:

/* Line 1455 of yacc.c  */
#line 192 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_lesseq); ;}
    break;

  case 23:

/* Line 1455 of yacc.c  */
#line 193 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_greater); ;}
    break;

  case 24:

/* Line 1455 of yacc.c  */
#line 194 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_greatereq); ;}
    break;

  case 25:

/* Line 1455 of yacc.c  */
#line 195 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_eq); ;}
    break;

  case 26:

/* Line 1455 of yacc.c  */
#line 196 "parser.y"
    { (yyval.exprVal) = emit_relop((yyvsp[(1) - (3)].exprVal), (yyvsp[(3) - (3)].exprVal), if_noteq); ;}
    break;

  case 27:

/* Line 1455 of yacc.c  */
#line 198 "parser.y"
    {
      expr* lhs_bexpr = (yyvsp[(1) - (4)].exprVal);
      expr* rhs_raw_expr = (yyvsp[(4) - (4)].exprVal);

      std::cout << "\n--- AND RULE ACTION ---" << std::endl;
      std::cout << "  LHS ($1 from bool_operand):" << std::endl;
      if (lhs_bexpr) {
          print_quad_list_for_debug("    lhs_bexpr->truelist: ", lhs_bexpr->truelist);
          print_quad_list_for_debug("    lhs_bexpr->falselist: ", lhs_bexpr->falselist);
      } else {
          std::cout << "    lhs_bexpr is NULL" << std::endl;
      }
      std::cout << "  M_quad ($3): " << (yyvsp[(3) - (4)].quad) << std::endl;
      std::cout << "  RHS_raw ($4 from expr): type=" << (rhs_raw_expr ? std::to_string(rhs_raw_expr->type) : "null") << std::endl;
      if (rhs_raw_expr && rhs_raw_expr->sym) std::cout << "    RHS_raw->sym->name: " << rhs_raw_expr->sym->name << std::endl;


      expr* rhs_bexpr = (rhs_raw_expr && rhs_raw_expr->type == boolexpr_e ? rhs_raw_expr : make_bool(rhs_raw_expr));

      std::cout << "  RHS_bexpr (after make_bool if needed):" << std::endl;
      if (rhs_bexpr) {
          print_quad_list_for_debug("    rhs_bexpr->truelist: ", rhs_bexpr->truelist);
          print_quad_list_for_debug("    rhs_bexpr->falselist: ", rhs_bexpr->falselist);
      } else {
          std::cout << "    rhs_bexpr is NULL" << std::endl;
      }

      backpatch(lhs_bexpr->truelist, (yyvsp[(3) - (4)].quad));
      std::cout << "  After backpatch(lhs_bexpr->truelist, M_quad=" << (yyvsp[(3) - (4)].quad) << ")" << std::endl;


      (yyval.exprVal) = newexpr(boolexpr_e);
      (yyval.exprVal)->truelist  = rhs_bexpr ? rhs_bexpr->truelist : new quad_list(); // Handle null rhs_bexpr
      if (rhs_bexpr) rhs_bexpr->truelist = nullptr; // Take ownership

      (yyval.exprVal)->falselist = merge(lhs_bexpr ? lhs_bexpr->falselist : new quad_list(),
                            rhs_bexpr ? rhs_bexpr->falselist : new quad_list());

      print_quad_list_for_debug("  Result ($$)->truelist: ", (yyval.exprVal)->truelist);
      print_quad_list_for_debug("  Result ($$)->falselist: ", (yyval.exprVal)->falselist);
      std::cout << "--- END AND RULE ---" << std::endl;
    ;}
    break;

  case 28:

/* Line 1455 of yacc.c  */
#line 242 "parser.y"
    {
      expr* lhs_bexpr = (yyvsp[(1) - (4)].exprVal);
      expr* rhs_raw_expr = (yyvsp[(4) - (4)].exprVal);
      expr* rhs_bexpr = (rhs_raw_expr && rhs_raw_expr->type == boolexpr_e
                         ? rhs_raw_expr
                         : make_bool(rhs_raw_expr));

      backpatch(lhs_bexpr ? lhs_bexpr->falselist : nullptr, (yyvsp[(3) - (4)].quad));

      (yyval.exprVal) = newexpr(boolexpr_e); // $$ is the expr node for the OR result
      std::cout << "OR Rule: $$ (OR result expr node) created at address: " << static_cast<void*>((yyval.exprVal)) << std::endl;

      quad_list* list1_for_merge = lhs_bexpr ? lhs_bexpr->truelist : nullptr;
      quad_list* list2_for_merge = rhs_bexpr ? rhs_bexpr->truelist : nullptr;

      std::cout << "OR Rule: Merging for truelist:" << std::endl;
      print_quad_list_with_addr_for_debug("  lhs_bexpr->truelist (list1_for_merge): ", list1_for_merge);
      print_quad_list_with_addr_for_debug("  rhs_bexpr->truelist (list2_for_merge): ", list2_for_merge);

      (yyval.exprVal)->truelist  = merge(list1_for_merge, list2_for_merge);
      print_quad_list_with_addr_for_debug("  $$->truelist (OR result) AFTER merge: ", (yyval.exprVal)->truelist);

      (yyval.exprVal)->falselist = rhs_bexpr ? rhs_bexpr->falselist : new quad_list();
      if (rhs_bexpr) rhs_bexpr->falselist = nullptr;

      // DO NOT free/delete lhs_bexpr or rhs_bexpr here if they might be $1 or $4 from the rule,
      // as Bison needs them. Only delete if they were uniquely created by make_bool AND $1/$4 were different.
      // This memory management is tricky; for now, focus on the list values.
    ;}
    break;

  case 29:

/* Line 1455 of yacc.c  */
#line 271 "parser.y"
    {
    expr* res = isTemp((yyvsp[(2) - (2)].exprVal)) ? (yyvsp[(2) - (2)].exprVal) : newtemp();
    emit(uminus, (yyvsp[(2) - (2)].exprVal), nullptr, res);
    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = res->sym;
;}
    break;

  case 30:

/* Line 1455 of yacc.c  */
#line 277 "parser.y"
    {
      expr* operand = ((yyvsp[(2) - (2)].exprVal)->type==boolexpr_e ? (yyvsp[(2) - (2)].exprVal) : make_bool((yyvsp[(2) - (2)].exprVal)));
      (yyval.exprVal) = newexpr(boolexpr_e);
      (yyval.exprVal)->truelist  = operand->falselist;
      (yyval.exprVal)->falselist = operand->truelist;
  ;}
    break;

  case 31:

/* Line 1455 of yacc.c  */
#line 284 "parser.y"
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

  case 32:

/* Line 1455 of yacc.c  */
#line 303 "parser.y"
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

  case 33:

/* Line 1455 of yacc.c  */
#line 322 "parser.y"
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

  case 34:

/* Line 1455 of yacc.c  */
#line 340 "parser.y"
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

  case 35:

/* Line 1455 of yacc.c  */
#line 360 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 36:

/* Line 1455 of yacc.c  */
#line 364 "parser.y"
    {
        std::cout << "\n--- BOOL_OPERAND RULE ---" << std::endl;
        std::cout << "  Input expr ($1): type=" << ((yyvsp[(1) - (1)].exprVal) ? std::to_string((yyvsp[(1) - (1)].exprVal)->type) : "null") << std::endl;
        if ((yyvsp[(1) - (1)].exprVal) && (yyvsp[(1) - (1)].exprVal)->sym) std::cout << "    $1->sym->name: " << (yyvsp[(1) - (1)].exprVal)->sym->name << std::endl;
        print_quad_list_for_debug("    $1->truelist (before make_bool): ", (yyvsp[(1) - (1)].exprVal) ? (yyvsp[(1) - (1)].exprVal)->truelist : nullptr);
        print_quad_list_for_debug("    $1->falselist (before make_bool): ", (yyvsp[(1) - (1)].exprVal) ? (yyvsp[(1) - (1)].exprVal)->falselist : nullptr);

        if ((yyvsp[(1) - (1)].exprVal) && (yyvsp[(1) - (1)].exprVal)->type == boolexpr_e) {
            (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
            std::cout << "  Used $1 directly as it's already boolexpr_e." << std::endl;
        } else {
            (yyval.exprVal) = make_bool((yyvsp[(1) - (1)].exprVal));
            std::cout << "  Called make_bool($1)." << std::endl;
        }

        if ((yyval.exprVal)) {
            print_quad_list_for_debug("  Result ($$)->truelist: ", (yyval.exprVal)->truelist);
            print_quad_list_for_debug("  Result ($$)->falselist: ", (yyval.exprVal)->falselist);
        } else {
            std::cout << "  Result ($$) is NULL" << std::endl;
        }
        std::cout << "--- END BOOL_OPERAND RULE ---" << std::endl;
    ;}
    break;

  case 37:

/* Line 1455 of yacc.c  */
#line 390 "parser.y"
    {
                /* just unwrap the expr inside the () */
                (yyval.exprVal) = (yyvsp[(2) - (3)].exprVal);
                ;}
    break;

  case 38:

/* Line 1455 of yacc.c  */
#line 397 "parser.y"
    {
                if ((yyvsp[(1) - (1)].exprVal)->type == tableitem_e) {
                    (yyval.exprVal) = emit_iftableitem((yyvsp[(1) - (1)].exprVal));
                } else {
                    (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
                }
                ;}
    break;

  case 39:

/* Line 1455 of yacc.c  */
#line 408 "parser.y"
    {
      // 1) Sanity‐check
      if (!checkAssignable(symbolTable, (yyvsp[(1) - (3)].exprVal)->sym, yylineno)) YYERROR;

      // 2) Evaluate and flatten the Right-Hand Side (RHS)
      expr* rhs_evaluated = (yyvsp[(3) - (3)].exprVal); // $3 is the original RHS expression
      if (rhs_evaluated && rhs_evaluated->type == boolexpr_e) {
          rhs_evaluated = emit_bool(rhs_evaluated); // Now rhs_evaluated is a simple value (const or temp var)
      }
      // Ensure rhs_evaluated is not null if $3 was, for safety in emit
      if (!rhs_evaluated) {
          // Handle error or assign a default like nil_e if appropriate for your language
          // For now, let's assume $3 always yields a valid expr* or YYERROR occurs earlier
          // If $3 can be an empty production that results in $$=nullptr, this needs handling.
          // For now, we'll proceed assuming rhs_evaluated is valid after this.
      }


      if ((yyvsp[(1) - (3)].exprVal) && (yyvsp[(1) - (3)].exprVal)->type == tableitem_e) { // Check $1 for null
        // Table item assignment: table[index] = rhs_evaluated
        if ((yyvsp[(1) - (3)].exprVal)->index && rhs_evaluated) { // Check components for null
            emit(tablesetelem,
                 (yyvsp[(1) - (3)].exprVal)->index,       // ARG1 = index expr
                 rhs_evaluated,   // ARG2 = value expr to assign
                 (yyvsp[(1) - (3)].exprVal));             // RESULT = table lvalue expr (its sym is the table symbol)
        }
        // The value of a table assignment expression is the value assigned.
        // For chaining: $$ should represent rhs_evaluated.
        // Create a new temporary to hold this value for chaining, to avoid issues if rhs_evaluated is a const.
        expr* chain_temp_for_table_assign = newtemp();
        if (rhs_evaluated && chain_temp_for_table_assign) {
            emit(assign, rhs_evaluated, nullptr, chain_temp_for_table_assign);
        }
        (yyval.exprVal) = chain_temp_for_table_assign;

      } else if ((yyvsp[(1) - (3)].exprVal)) { // Simple variable assignment: lvalue = rhs_evaluated
                       // (and $1 is not null)

        // QUAD 1: The actual assignment (e.g., four = 4)
        // Result is $1 (the lvalue symbol), Arg1 is rhs_evaluated
        if (rhs_evaluated) { // Ensure rhs_evaluated is not null
            emit(assign, rhs_evaluated, nullptr, (yyvsp[(1) - (3)].exprVal));
        }

        // QUAD 2: For chaining, the result of this assignment expression
        // is the value that was assigned. Store this in a new temporary.
        // The PDF example "assign ^0 four" means: temp_for_chaining = value_of_four_after_assign
        expr* chain_temp = newtemp();
        if (chain_temp) { // Ensure newtemp() didn't fail
            // Source is $1 (the lvalue, which now holds the new value)
            // Destination is chain_temp
            emit(assign, (yyvsp[(1) - (3)].exprVal), nullptr, chain_temp);
        }
        (yyval.exprVal) = chain_temp; // This temp becomes the value of the assignexpr for further chaining

      } else { // $1 (lvalue) was null
          yyerror("Lvalue of assignment is invalid/null");
          (yyval.exprVal) = nullptr; // Or some error expr
      }
  ;}
    break;

  case 40:

/* Line 1455 of yacc.c  */
#line 474 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 41:

/* Line 1455 of yacc.c  */
#line 475 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 42:

/* Line 1455 of yacc.c  */
#line 476 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 43:

/* Line 1455 of yacc.c  */
#line 477 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 44:

/* Line 1455 of yacc.c  */
#line 478 "parser.y"
    { (yyval.exprVal) = (yyvsp[(2) - (3)].exprVal); ;}
    break;

  case 45:

/* Line 1455 of yacc.c  */
#line 479 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 46:

/* Line 1455 of yacc.c  */
#line 484 "parser.y"
    {
      Symbol* sym = handlePlainIdentifier(symbolTable, *(yyvsp[(1) - (1)].str), yylineno);
      if (!sym) YYERROR;
      (yyval.exprVal) = newexpr(var_e);
      (yyval.exprVal)->sym = sym;
    ;}
    break;

  case 47:

/* Line 1455 of yacc.c  */
#line 490 "parser.y"
    {
      Symbol* sym = handleLocalIdentifier(symbolTable, *(yyvsp[(2) - (2)].str), yylineno);
      if (!sym) YYERROR;
      (yyval.exprVal) = newexpr(var_e);
      (yyval.exprVal)->sym = sym;
    ;}
    break;

  case 48:

/* Line 1455 of yacc.c  */
#line 496 "parser.y"
    {
      Symbol* sym = handleGlobalIdentifier(symbolTable, *(yyvsp[(2) - (2)].str), yylineno);
      if (!sym) YYERROR;
      (yyval.exprVal) = newexpr(var_e);
      (yyval.exprVal)->sym = sym;
    ;}
    break;

  case 49:

/* Line 1455 of yacc.c  */
#line 502 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 50:

/* Line 1455 of yacc.c  */
#line 508 "parser.y"
    {
     // flatten any prior table‐lookup
     expr* obj = flattenTableChain((yyvsp[(1) - (3)].exprVal));
     // now build the “.IDENTIFIER” lookup
     (yyval.exprVal) = newexpr(tableitem_e);
     (yyval.exprVal)->sym   = obj->sym;
     (yyval.exprVal)->index = newexpr_conststring(*(yyvsp[(3) - (3)].str));
   ;}
    break;

  case 51:

/* Line 1455 of yacc.c  */
#line 516 "parser.y"
    {
     expr* obj = flattenTableChain((yyvsp[(1) - (3)].exprVal));
     (yyval.exprVal) = newexpr(tableitem_e);
     (yyval.exprVal)->sym   = obj->sym;
     (yyval.exprVal)->index = newexpr_conststring(*(yyvsp[(3) - (3)].str));
   ;}
    break;

  case 52:

/* Line 1455 of yacc.c  */
#line 522 "parser.y"
    {
     expr* obj = flattenTableChain((yyvsp[(1) - (4)].exprVal));
     (yyval.exprVal) = newexpr(tableitem_e);
     (yyval.exprVal)->sym   = obj->sym;
     (yyval.exprVal)->index = (yyvsp[(3) - (4)].exprVal);
   ;}
    break;

  case 53:

/* Line 1455 of yacc.c  */
#line 528 "parser.y"
    {
     expr* obj = flattenTableChain((yyvsp[(1) - (4)].exprVal));
     (yyval.exprVal) = newexpr(tableitem_e);
     (yyval.exprVal)->sym   = obj->sym;
     (yyval.exprVal)->index = (yyvsp[(3) - (4)].exprVal);
   ;}
    break;

  case 54:

/* Line 1455 of yacc.c  */
#line 540 "parser.y"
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

  case 55:

/* Line 1455 of yacc.c  */
#line 569 "parser.y"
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

  case 56:

/* Line 1455 of yacc.c  */
#line 602 "parser.y"
    {
      (yyval.exprVal) = nullptr;
    ;}
    break;

  case 57:

/* Line 1455 of yacc.c  */
#line 606 "parser.y"
    { (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal); ;}
    break;

  case 58:

/* Line 1455 of yacc.c  */
#line 610 "parser.y"
    {
                    // This expr is the first (and only, for now) in the argument list.
                    // Its 'nextlist' field (interpreted as expr* next_in_arg_list) points to null.
                    (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
                    if ((yyval.exprVal)) ((expr*)(yyval.exprVal)) ->nextlist = nullptr; // Cast nextlist to expr* for linking
                ;}
    break;

  case 59:

/* Line 1455 of yacc.c  */
#line 617 "parser.y"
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

  case 60:

/* Line 1455 of yacc.c  */
#line 632 "parser.y"
    { // Empty table: []
                    expr* t = newexpr(newtable_e);
                    t->sym = newtemp()->sym;
                    emit(tablecreate, nullptr, nullptr, t);
                    (yyval.exprVal) = t;
                ;}
    break;

  case 61:

/* Line 1455 of yacc.c  */
#line 638 "parser.y"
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

  case 62:

/* Line 1455 of yacc.c  */
#line 657 "parser.y"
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

  case 63:

/* Line 1455 of yacc.c  */
#line 679 "parser.y"
    {
                    (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
                    if ((yyval.exprVal)) ((expr*)(yyval.exprVal)) ->nextlist = nullptr; // Cast to expr* to access nextlist as expr* link
                ;}
    break;

  case 64:

/* Line 1455 of yacc.c  */
#line 683 "parser.y"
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

  case 65:

/* Line 1455 of yacc.c  */
#line 697 "parser.y"
    {
                    (yyval.exprVal) = (yyvsp[(1) - (1)].exprVal);
                    if ((yyval.exprVal)) ((expr*)(yyval.exprVal)) ->nextlist = nullptr; // Cast
                ;}
    break;

  case 66:

/* Line 1455 of yacc.c  */
#line 701 "parser.y"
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

  case 67:

/* Line 1455 of yacc.c  */
#line 716 "parser.y"
    {
                    (yyval.exprVal) = (yyvsp[(4) - (5)].exprVal);
                    if ((yyval.exprVal)) {
                        (yyval.exprVal)->index = (yyvsp[(2) - (5)].exprVal);
                    }
                ;}
    break;

  case 68:

/* Line 1455 of yacc.c  */
#line 737 "parser.y"
    {
                  // Enter a new non-function scope
                  symbolTable.enterScope(false);
              ;}
    break;

  case 69:

/* Line 1455 of yacc.c  */
#line 742 "parser.y"
    {
                  // Exit the scope when leaving the block
                  symbolTable.exitScope();
                   (yyval.exprVal) = (yyvsp[(3) - (4)].exprVal); 
              ;}
    break;

  case 70:

/* Line 1455 of yacc.c  */
#line 750 "parser.y"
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

  case 71:

/* Line 1455 of yacc.c  */
#line 768 "parser.y"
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

  case 72:

/* Line 1455 of yacc.c  */
#line 785 "parser.y"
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

  case 73:

/* Line 1455 of yacc.c  */
#line 802 "parser.y"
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

  case 74:

/* Line 1455 of yacc.c  */
#line 821 "parser.y"
    {
                    // $$ for function_body might be $2 (stmt_list's value) if needed,
                    // but funcdef doesn't use function_body's value directly here.
                    // For simplicity, if function_body doesn't need to return a value
                    // that funcdef uses, you can omit $$ = ... or assign a dummy exprVal.
                    // If stmt_list has type exprVal:
                    (yyval.exprVal) = (yyvsp[(2) - (3)].exprVal);
                ;}
    break;

  case 75:

/* Line 1455 of yacc.c  */
#line 832 "parser.y"
    { (yyval.exprVal) = newexpr_constnum((yyvsp[(1) - (1)].intval)); ;}
    break;

  case 76:

/* Line 1455 of yacc.c  */
#line 833 "parser.y"
    { (yyval.exprVal) = newexpr_constnum((yyvsp[(1) - (1)].floatval)); ;}
    break;

  case 77:

/* Line 1455 of yacc.c  */
#line 834 "parser.y"
    { (yyval.exprVal) = newexpr_conststring(*(yyvsp[(1) - (1)].str)); ;}
    break;

  case 78:

/* Line 1455 of yacc.c  */
#line 835 "parser.y"
    { (yyval.exprVal) = newexpr(nil_e); ;}
    break;

  case 79:

/* Line 1455 of yacc.c  */
#line 836 "parser.y"
    { (yyval.exprVal) = newexpr_constbool(true); ;}
    break;

  case 80:

/* Line 1455 of yacc.c  */
#line 837 "parser.y"
    { (yyval.exprVal) = newexpr_constbool(false); ;}
    break;

  case 81:

/* Line 1455 of yacc.c  */
#line 841 "parser.y"
    {
              ;}
    break;

  case 82:

/* Line 1455 of yacc.c  */
#line 844 "parser.y"
    {
                  // First formal parameter - use the handler function
                  Symbol* sym = handleFormalParameter(symbolTable, *(yyvsp[(1) - (1)].str), yylineno);
                  if (!sym) {
                      // Error already reported by the handler function
                      YYERROR;
                  }
              ;}
    break;

  case 83:

/* Line 1455 of yacc.c  */
#line 853 "parser.y"
    {
                  // Formal parameter followed by more parameters - use the handler function
                  Symbol* sym = handleFormalParameter(symbolTable, *(yyvsp[(1) - (3)].str), yylineno);
                  if (!sym) {
                      // Error already reported by the handler function
                      YYERROR;
                  }
              ;}
    break;

  case 84:

/* Line 1455 of yacc.c  */
#line 867 "parser.y"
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

  case 85:

/* Line 1455 of yacc.c  */
#line 878 "parser.y"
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
            quad_list* jump_past_else = newlist(nextquad());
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

  case 86:

/* Line 1455 of yacc.c  */
#line 943 "parser.y"
    { contextTracker.enterLoop(); (yyvsp[(1) - (1)].quad) = nextquad(); /* This is loop_condition_start_label */ ;}
    break;

  case 87:

/* Line 1455 of yacc.c  */
#line 947 "parser.y"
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

  case 88:

/* Line 1455 of yacc.c  */
#line 962 "parser.y"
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

  case 89:

/* Line 1455 of yacc.c  */
#line 1019 "parser.y"
    {
             // Make sure the condition is a boolean expression
             if ((yyvsp[(6) - (7)].exprVal)->type != boolexpr_e) {
                 (yyvsp[(6) - (7)].exprVal) = make_bool((yyvsp[(6) - (7)].exprVal));
             }
         ;}
    break;

  case 90:

/* Line 1455 of yacc.c  */
#line 1027 "parser.y"
    {
            contextTracker.enterLoop();  // Enter loop context BEFORE processing stmt
         ;}
    break;

  case 91:

/* Line 1455 of yacc.c  */
#line 1031 "parser.y"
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

  case 92:

/* Line 1455 of yacc.c  */
#line 1062 "parser.y"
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

  case 93:

/* Line 1455 of yacc.c  */
#line 1074 "parser.y"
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

  case 94:

/* Line 1455 of yacc.c  */
#line 1087 "parser.y"
    {
    (yyval.quad) = nextquad();
  ;}
    break;



/* Line 1455 of yacc.c  */
#line 3078 "parser.tab.cpp"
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
#line 1093 "parser.y"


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
