/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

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



#line 96 "parser.tab.cpp"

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

#include "parser.tab.hpp"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IDENTIFIER = 3,                 /* IDENTIFIER  */
  YYSYMBOL_STRING = 4,                     /* STRING  */
  YYSYMBOL_COMMENT = 5,                    /* COMMENT  */
  YYSYMBOL_BLOCK_COMMENT = 6,              /* BLOCK_COMMENT  */
  YYSYMBOL_SINGLE_LINE_COMMENT = 7,        /* SINGLE_LINE_COMMENT  */
  YYSYMBOL_KEYWORD = 8,                    /* KEYWORD  */
  YYSYMBOL_OPERATOR = 9,                   /* OPERATOR  */
  YYSYMBOL_PUNCT_MARK = 10,                /* PUNCT_MARK  */
  YYSYMBOL_NESTED_COMMENT = 11,            /* NESTED_COMMENT  */
  YYSYMBOL_UNKNOWN = 12,                   /* UNKNOWN  */
  YYSYMBOL_INTEGER = 13,                   /* INTEGER  */
  YYSYMBOL_FLOAT = 14,                     /* FLOAT  */
  YYSYMBOL_IF = 15,                        /* IF  */
  YYSYMBOL_ELSE = 16,                      /* ELSE  */
  YYSYMBOL_WHILE = 17,                     /* WHILE  */
  YYSYMBOL_FOR = 18,                       /* FOR  */
  YYSYMBOL_FUNCTION = 19,                  /* FUNCTION  */
  YYSYMBOL_RETURN = 20,                    /* RETURN  */
  YYSYMBOL_BREAK = 21,                     /* BREAK  */
  YYSYMBOL_CONTINUE = 22,                  /* CONTINUE  */
  YYSYMBOL_AND = 23,                       /* AND  */
  YYSYMBOL_NOT = 24,                       /* NOT  */
  YYSYMBOL_OR = 25,                        /* OR  */
  YYSYMBOL_LOCAL = 26,                     /* LOCAL  */
  YYSYMBOL_TRUE = 27,                      /* TRUE  */
  YYSYMBOL_FALSE = 28,                     /* FALSE  */
  YYSYMBOL_NIL = 29,                       /* NIL  */
  YYSYMBOL_ASSIGN = 30,                    /* ASSIGN  */
  YYSYMBOL_PLUS = 31,                      /* PLUS  */
  YYSYMBOL_MINUS = 32,                     /* MINUS  */
  YYSYMBOL_MULTI = 33,                     /* MULTI  */
  YYSYMBOL_DIV = 34,                       /* DIV  */
  YYSYMBOL_MOD = 35,                       /* MOD  */
  YYSYMBOL_EQUAL = 36,                     /* EQUAL  */
  YYSYMBOL_NEQUAL = 37,                    /* NEQUAL  */
  YYSYMBOL_INC = 38,                       /* INC  */
  YYSYMBOL_DEC = 39,                       /* DEC  */
  YYSYMBOL_GT = 40,                        /* GT  */
  YYSYMBOL_LT = 41,                        /* LT  */
  YYSYMBOL_GTE = 42,                       /* GTE  */
  YYSYMBOL_LTE = 43,                       /* LTE  */
  YYSYMBOL_LAB = 44,                       /* LAB  */
  YYSYMBOL_RAB = 45,                       /* RAB  */
  YYSYMBOL_LB = 46,                        /* LB  */
  YYSYMBOL_RB = 47,                        /* RB  */
  YYSYMBOL_LP = 48,                        /* LP  */
  YYSYMBOL_RP = 49,                        /* RP  */
  YYSYMBOL_SEMI = 50,                      /* SEMI  */
  YYSYMBOL_COMMA = 51,                     /* COMMA  */
  YYSYMBOL_COLON = 52,                     /* COLON  */
  YYSYMBOL_NS = 53,                        /* NS  */
  YYSYMBOL_DOT = 54,                       /* DOT  */
  YYSYMBOL_DD = 55,                        /* DD  */
  YYSYMBOL_LOWER_THAN_ELSE = 56,           /* LOWER_THAN_ELSE  */
  YYSYMBOL_UMINUS = 57,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 58,                  /* $accept  */
  YYSYMBOL_program = 59,                   /* program  */
  YYSYMBOL_stmt_list = 60,                 /* stmt_list  */
  YYSYMBOL_stmt = 61,                      /* stmt  */
  YYSYMBOL_expr = 62,                      /* expr  */
  YYSYMBOL_factor = 63,                    /* factor  */
  YYSYMBOL_assignexpr = 64,                /* assignexpr  */
  YYSYMBOL_primary = 65,                   /* primary  */
  YYSYMBOL_lvalue = 66,                    /* lvalue  */
  YYSYMBOL_member = 67,                    /* member  */
  YYSYMBOL_normal_call = 68,               /* normal_call  */
  YYSYMBOL_method_call = 69,               /* method_call  */
  YYSYMBOL_elist = 70,                     /* elist  */
  YYSYMBOL_expr_list = 71,                 /* expr_list  */
  YYSYMBOL_block = 72,                     /* block  */
  YYSYMBOL_73_1 = 73,                      /* $@1  */
  YYSYMBOL_funcdef = 74,                   /* funcdef  */
  YYSYMBOL_75_2 = 75,                      /* $@2  */
  YYSYMBOL_76_3 = 76,                      /* $@3  */
  YYSYMBOL_function_body = 77,             /* function_body  */
  YYSYMBOL_idlist = 78,                    /* idlist  */
  YYSYMBOL_ifstmt = 79,                    /* ifstmt  */
  YYSYMBOL_whilestmt = 80,                 /* whilestmt  */
  YYSYMBOL_81_4 = 81,                      /* $@4  */
  YYSYMBOL_forstmt = 82,                   /* forstmt  */
  YYSYMBOL_83_5 = 83,                      /* $@5  */
  YYSYMBOL_returnstmt = 84                 /* returnstmt  */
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

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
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
typedef yytype_uint8 yy_state_t;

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
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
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
#define YYFINAL  59
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   583

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  58
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  27
/* YYNRULES -- Number of rules.  */
#define YYNRULES  81
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  151

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   312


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
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    66,    66,    73,    77,    81,    82,    83,    84,    85,
      86,    93,   100,   101,   102,   105,   107,   120,   133,   146,
     159,   172,   178,   184,   190,   196,   202,   208,   214,   221,
     227,   234,   242,   250,   258,   267,   270,   277,   289,   302,
     303,   304,   305,   306,   307,   310,   313,   316,   319,   322,
     329,   335,   341,   347,   353,   358,   363,   368,   379,   394,
     417,   420,   425,   430,   458,   457,   470,   469,   492,   491,
     514,   539,   541,   550,   560,   561,   565,   564,   577,   576,
     588,   597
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
  "\"end of file\"", "error", "\"invalid token\"", "IDENTIFIER", "STRING",
  "COMMENT", "BLOCK_COMMENT", "SINGLE_LINE_COMMENT", "KEYWORD", "OPERATOR",
  "PUNCT_MARK", "NESTED_COMMENT", "UNKNOWN", "INTEGER", "FLOAT", "IF",
  "ELSE", "WHILE", "FOR", "FUNCTION", "RETURN", "BREAK", "CONTINUE", "AND",
  "NOT", "OR", "LOCAL", "TRUE", "FALSE", "NIL", "ASSIGN", "PLUS", "MINUS",
  "MULTI", "DIV", "MOD", "EQUAL", "NEQUAL", "INC", "DEC", "GT", "LT",
  "GTE", "LTE", "LAB", "RAB", "LB", "RB", "LP", "RP", "SEMI", "COMMA",
  "COLON", "NS", "DOT", "DD", "LOWER_THAN_ELSE", "UMINUS", "$accept",
  "program", "stmt_list", "stmt", "expr", "factor", "assignexpr",
  "primary", "lvalue", "member", "normal_call", "method_call", "elist",
  "expr_list", "block", "$@1", "funcdef", "$@2", "$@3", "function_body",
  "idlist", "ifstmt", "whilestmt", "$@4", "forstmt", "$@5", "returnstmt", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-116)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-5)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     160,  -116,  -116,  -116,  -116,   -38,   -35,   -22,     6,   277,
     -21,   -20,   307,    37,  -116,  -116,  -116,   307,    -2,    -2,
    -116,    66,  -116,    38,    42,  -116,   117,   331,  -116,  -116,
     -27,   -19,   -40,  -116,  -116,  -116,  -116,  -116,  -116,  -116,
    -116,   307,   307,   307,  -116,    -5,  -116,   352,  -116,  -116,
    -116,  -116,  -116,   -39,   -39,   202,   394,    -4,  -116,  -116,
    -116,   307,   307,   307,   307,   307,   307,   307,   307,   307,
     307,   307,   307,   307,  -116,   307,    41,   307,  -116,  -116,
     307,    43,   307,    44,   415,   436,   499,    -1,    -3,     2,
      64,  -116,    27,  -116,  -116,   527,   514,     3,     3,  -116,
    -116,  -116,   540,   540,   309,   309,   309,   309,    25,    28,
     499,   457,  -116,   478,  -116,   245,  -116,   307,   307,    64,
      24,    32,  -116,  -116,   307,  -116,  -116,    61,   245,   373,
     499,    33,    64,    39,    35,   245,  -116,   307,    39,  -116,
     202,  -116,  -116,  -116,    40,  -116,    46,  -116,  -116,   245,
    -116
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
      42,    50,    46,    44,    45,     0,     0,     0,    68,    42,
       0,     0,    42,     0,    47,    48,    49,    42,     0,     0,
      64,    42,    14,     0,     0,     2,    42,     0,    35,    15,
      37,    39,    53,    40,    41,    12,    13,     6,     7,     8,
       9,    42,    42,    42,    66,     0,    81,     0,    10,    11,
      30,    51,    29,    31,    33,    42,     0,     0,    52,     1,
       3,    42,    42,    42,    42,    42,    42,    42,    42,    42,
      42,    42,    42,    42,     5,    42,     0,    42,    32,    34,
      42,     0,    42,     0,     0,     0,    62,     0,    61,     0,
      71,    80,     0,    36,    43,    27,    28,    16,    17,    18,
      19,    20,    25,    26,    21,    23,    22,    24,     0,     0,
      38,     0,    54,     0,    55,    42,    76,    42,    42,    71,
      72,     0,    65,    58,    42,    56,    57,    75,    42,     0,
      63,     0,    71,     0,     0,    42,    77,    42,     0,    73,
      42,    69,    59,    74,     0,    67,     0,    78,    70,    42,
      79
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
    -116,  -116,   -24,  -110,    -9,  -116,  -116,  -116,     4,  -116,
    -116,  -116,   -59,  -116,  -116,  -116,    65,  -116,  -116,   -51,
    -115,  -116,  -116,  -116,  -116,  -116,  -116
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    87,    88,    35,    55,    36,    89,    45,   141,
     121,    37,    38,   128,    39,   149,    40
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      47,     1,    60,    50,   131,   127,    82,    80,    52,    44,
      41,    77,    56,    42,    83,    81,   108,   139,   136,    78,
      79,    75,    53,    54,    13,   143,    43,    80,    76,    48,
      49,    92,    84,    85,    86,    81,    65,    66,    67,   150,
      51,    58,    59,    90,   109,    94,   112,   114,   118,   117,
     119,    23,    95,    96,    97,    98,    99,   100,   101,   102,
     103,   104,   105,   106,   107,   134,    86,   120,   110,     1,
       2,   111,   122,   113,   123,   132,   124,   135,   144,     3,
       4,   133,   138,   140,   142,     8,    57,   145,     0,   147,
      12,   148,    13,    14,    15,    16,     0,     0,    17,     0,
       0,     0,     0,     0,    18,    19,     0,     0,   129,   130,
       0,     0,     0,     0,    21,    86,   146,    -4,     0,    23,
       1,     2,     0,     0,     0,     0,     0,     0,    86,     0,
       3,     4,     5,     0,     6,     7,     8,     9,    10,    11,
       0,    12,     0,    13,    14,    15,    16,     0,     0,    17,
       0,     0,     0,     0,     0,    18,    19,     0,     0,     0,
      -4,    20,    -4,     1,     2,    21,     0,    22,     0,     0,
      23,     0,     0,     3,     4,     5,     0,     6,     7,     8,
       9,    10,    11,     0,    12,     0,    13,    14,    15,    16,
       0,     0,    17,     0,     0,     0,     0,     0,    18,    19,
       0,     0,     0,     0,    20,     1,     2,     0,    21,     0,
      22,     0,     0,    23,     0,     3,     4,     5,     0,     6,
       7,     8,     9,    10,    11,     0,    12,     0,    13,    14,
      15,    16,     0,     0,    17,     0,     0,     0,     0,     0,
      18,    19,     0,     0,     0,     0,    20,    -4,     1,     2,
      21,     0,    22,     0,     0,    23,     0,     0,     3,     4,
       5,     0,     6,     7,     8,     9,    10,    11,     0,    12,
       0,    13,    14,    15,    16,     0,     0,    17,     0,     0,
       1,     2,     0,    18,    19,     0,     0,     0,     0,    20,
       3,     4,     0,    21,     0,    22,     0,     0,    23,     0,
       0,    12,     0,    13,    14,    15,    16,     0,     0,    17,
       1,     2,     0,     0,     0,    18,    19,     0,     0,     0,
       3,     4,     0,     0,     0,    21,     0,    46,     0,     0,
      23,    12,     0,    13,    14,    15,    16,     0,     0,    17,
      63,    64,    65,    66,    67,    18,    19,     0,     0,    -5,
      -5,    -5,    -5,     0,    61,    21,    62,     0,     0,     0,
      23,     0,    63,    64,    65,    66,    67,    68,    69,     0,
       0,    70,    71,    72,    73,    61,     0,    62,     0,     0,
       0,    74,     0,    63,    64,    65,    66,    67,    68,    69,
       0,     0,    70,    71,    72,    73,    61,     0,    62,     0,
       0,     0,    91,     0,    63,    64,    65,    66,    67,    68,
      69,     0,     0,    70,    71,    72,    73,    61,     0,    62,
       0,     0,     0,   137,     0,    63,    64,    65,    66,    67,
      68,    69,     0,     0,    70,    71,    72,    73,    61,     0,
      62,     0,     0,    93,     0,     0,    63,    64,    65,    66,
      67,    68,    69,     0,     0,    70,    71,    72,    73,    61,
       0,    62,     0,     0,   115,     0,     0,    63,    64,    65,
      66,    67,    68,    69,     0,     0,    70,    71,    72,    73,
      61,     0,    62,     0,     0,   116,     0,     0,    63,    64,
      65,    66,    67,    68,    69,     0,     0,    70,    71,    72,
      73,    61,     0,    62,   125,     0,     0,     0,     0,    63,
      64,    65,    66,    67,    68,    69,     0,     0,    70,    71,
      72,    73,    61,     0,    62,   126,     0,     0,     0,     0,
      63,    64,    65,    66,    67,    68,    69,    61,     0,    70,
      71,    72,    73,     0,     0,    63,    64,    65,    66,    67,
      68,    69,     0,     0,    70,    71,    72,    73,    63,    64,
      65,    66,    67,    68,    69,     0,     0,    70,    71,    72,
      73,    63,    64,    65,    66,    67,    -5,    -5,     0,     0,
      70,    71,    72,    73
};

static const yytype_int16 yycheck[] =
{
       9,     3,    26,    12,   119,   115,    46,    46,    17,     3,
      48,    30,    21,    48,    54,    54,    75,   132,   128,    38,
      39,    48,    18,    19,    26,   135,    48,    46,    55,    50,
      50,    55,    41,    42,    43,    54,    33,    34,    35,   149,
       3,     3,     0,    48,     3,    49,     3,     3,    51,    50,
      48,    53,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    70,    71,    72,    73,   124,    75,     3,    77,     3,
       4,    80,    45,    82,    49,    51,    48,    16,   137,    13,
      14,    49,    49,    44,    49,    19,    21,   138,    -1,    49,
      24,    45,    26,    27,    28,    29,    -1,    -1,    32,    -1,
      -1,    -1,    -1,    -1,    38,    39,    -1,    -1,   117,   118,
      -1,    -1,    -1,    -1,    48,   124,   140,     0,    -1,    53,
       3,     4,    -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,
      13,    14,    15,    -1,    17,    18,    19,    20,    21,    22,
      -1,    24,    -1,    26,    27,    28,    29,    -1,    -1,    32,
      -1,    -1,    -1,    -1,    -1,    38,    39,    -1,    -1,    -1,
       0,    44,    45,     3,     4,    48,    -1,    50,    -1,    -1,
      53,    -1,    -1,    13,    14,    15,    -1,    17,    18,    19,
      20,    21,    22,    -1,    24,    -1,    26,    27,    28,    29,
      -1,    -1,    32,    -1,    -1,    -1,    -1,    -1,    38,    39,
      -1,    -1,    -1,    -1,    44,     3,     4,    -1,    48,    -1,
      50,    -1,    -1,    53,    -1,    13,    14,    15,    -1,    17,
      18,    19,    20,    21,    22,    -1,    24,    -1,    26,    27,
      28,    29,    -1,    -1,    32,    -1,    -1,    -1,    -1,    -1,
      38,    39,    -1,    -1,    -1,    -1,    44,    45,     3,     4,
      48,    -1,    50,    -1,    -1,    53,    -1,    -1,    13,    14,
      15,    -1,    17,    18,    19,    20,    21,    22,    -1,    24,
      -1,    26,    27,    28,    29,    -1,    -1,    32,    -1,    -1,
       3,     4,    -1,    38,    39,    -1,    -1,    -1,    -1,    44,
      13,    14,    -1,    48,    -1,    50,    -1,    -1,    53,    -1,
      -1,    24,    -1,    26,    27,    28,    29,    -1,    -1,    32,
       3,     4,    -1,    -1,    -1,    38,    39,    -1,    -1,    -1,
      13,    14,    -1,    -1,    -1,    48,    -1,    50,    -1,    -1,
      53,    24,    -1,    26,    27,    28,    29,    -1,    -1,    32,
      31,    32,    33,    34,    35,    38,    39,    -1,    -1,    40,
      41,    42,    43,    -1,    23,    48,    25,    -1,    -1,    -1,
      53,    -1,    31,    32,    33,    34,    35,    36,    37,    -1,
      -1,    40,    41,    42,    43,    23,    -1,    25,    -1,    -1,
      -1,    50,    -1,    31,    32,    33,    34,    35,    36,    37,
      -1,    -1,    40,    41,    42,    43,    23,    -1,    25,    -1,
      -1,    -1,    50,    -1,    31,    32,    33,    34,    35,    36,
      37,    -1,    -1,    40,    41,    42,    43,    23,    -1,    25,
      -1,    -1,    -1,    50,    -1,    31,    32,    33,    34,    35,
      36,    37,    -1,    -1,    40,    41,    42,    43,    23,    -1,
      25,    -1,    -1,    49,    -1,    -1,    31,    32,    33,    34,
      35,    36,    37,    -1,    -1,    40,    41,    42,    43,    23,
      -1,    25,    -1,    -1,    49,    -1,    -1,    31,    32,    33,
      34,    35,    36,    37,    -1,    -1,    40,    41,    42,    43,
      23,    -1,    25,    -1,    -1,    49,    -1,    -1,    31,    32,
      33,    34,    35,    36,    37,    -1,    -1,    40,    41,    42,
      43,    23,    -1,    25,    47,    -1,    -1,    -1,    -1,    31,
      32,    33,    34,    35,    36,    37,    -1,    -1,    40,    41,
      42,    43,    23,    -1,    25,    47,    -1,    -1,    -1,    -1,
      31,    32,    33,    34,    35,    36,    37,    23,    -1,    40,
      41,    42,    43,    -1,    -1,    31,    32,    33,    34,    35,
      36,    37,    -1,    -1,    40,    41,    42,    43,    31,    32,
      33,    34,    35,    36,    37,    -1,    -1,    40,    41,    42,
      43,    31,    32,    33,    34,    35,    36,    37,    -1,    -1,
      40,    41,    42,    43
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     4,    13,    14,    15,    17,    18,    19,    20,
      21,    22,    24,    26,    27,    28,    29,    32,    38,    39,
      44,    48,    50,    53,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    72,    74,    79,    80,    82,
      84,    48,    48,    48,     3,    76,    50,    62,    50,    50,
      62,     3,    62,    66,    66,    73,    62,    74,     3,     0,
      60,    23,    25,    31,    32,    33,    34,    35,    36,    37,
      40,    41,    42,    43,    50,    48,    55,    30,    38,    39,
      46,    54,    46,    54,    62,    62,    62,    70,    71,    75,
      48,    50,    60,    49,    49,    62,    62,    62,    62,    62,
      62,    62,    62,    62,    62,    62,    62,    62,    70,     3,
      62,    62,     3,    62,     3,    49,    49,    50,    51,    48,
       3,    78,    45,    49,    48,    47,    47,    61,    81,    62,
      62,    78,    51,    49,    70,    16,    61,    50,    49,    78,
      44,    77,    49,    61,    70,    77,    60,    49,    45,    83,
      61
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    58,    59,    60,    60,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    62,    62,    62,    62,    62,
      62,    62,    62,    62,    62,    62,    62,    62,    62,    62,
      62,    62,    62,    62,    62,    62,    63,    63,    64,    65,
      65,    65,    65,    65,    65,    65,    65,    65,    65,    65,
      66,    66,    66,    66,    67,    67,    67,    67,    68,    69,
      70,    70,    71,    71,    73,    72,    75,    74,    76,    74,
      77,    78,    78,    78,    79,    79,    81,    80,    83,    82,
      84,    84
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     0,     2,     1,     1,     1,     1,
       2,     2,     1,     1,     1,     1,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     2,
       2,     2,     2,     2,     2,     1,     3,     1,     3,     1,
       1,     1,     0,     3,     1,     1,     1,     1,     1,     1,
       1,     2,     2,     1,     3,     3,     4,     4,     4,     6,
       0,     1,     1,     3,     0,     4,     0,     7,     0,     6,
       3,     0,     1,     3,     7,     5,     0,     6,     0,    10,
       3,     2
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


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
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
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
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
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
    YYNOMEM;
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
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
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
  case 2: /* program: stmt_list  */
#line 67 "parser.y"
              {
                 //symbolTable.print();
              }
#line 1360 "parser.tab.cpp"
    break;

  case 3: /* stmt_list: stmt stmt_list  */
#line 74 "parser.y"
              {
              }
#line 1367 "parser.tab.cpp"
    break;

  case 4: /* stmt_list: %empty  */
#line 77 "parser.y"
              {
              }
#line 1374 "parser.tab.cpp"
    break;

  case 10: /* stmt: BREAK SEMI  */
#line 87 "parser.y"
              {
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno << ": 'break' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
              }
#line 1385 "parser.tab.cpp"
    break;

  case 11: /* stmt: CONTINUE SEMI  */
#line 94 "parser.y"
              {
                  if (!contextTracker.isInLoop()) {
                      std::cerr << "Error at line " << yylineno << ": 'continue' statement must be inside a loop" << std::endl;
                      YYERROR;
                  }
              }
#line 1396 "parser.tab.cpp"
    break;

  case 15: /* expr: assignexpr  */
#line 105 "parser.y"
                         { (yyval.exprVal) = (yyvsp[0].exprVal); }
#line 1402 "parser.tab.cpp"
    break;

  case 16: /* expr: expr PLUS expr  */
#line 107 "parser.y"
                   {
    expr* tempLeft = newtemp();
    emit(assign, (yyvsp[-2].exprVal), nullptr, tempLeft);

    expr* tempRight = newtemp();
    emit(assign, (yyvsp[0].exprVal), nullptr, tempRight);

    expr* resultTemp = newtemp();
    emit(add, tempLeft, tempRight, resultTemp);

    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = resultTemp->sym;
    }
#line 1420 "parser.tab.cpp"
    break;

  case 17: /* expr: expr MINUS expr  */
#line 120 "parser.y"
                    {
    expr* tempLeft = newtemp();
    emit(assign, (yyvsp[-2].exprVal), nullptr, tempLeft);

    expr* tempRight = newtemp();
    emit(assign, (yyvsp[0].exprVal), nullptr, tempRight);

    expr* resultTemp = newtemp();
    emit(sub, tempLeft, tempRight, resultTemp);

    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = resultTemp->sym;
  }
#line 1438 "parser.tab.cpp"
    break;

  case 18: /* expr: expr MULTI expr  */
#line 133 "parser.y"
                    {
    expr* tempLeft = newtemp();
    emit(assign, (yyvsp[-2].exprVal), nullptr, tempLeft);

    expr* tempRight = newtemp();
    emit(assign, (yyvsp[0].exprVal), nullptr, tempRight);

    expr* resultTemp = newtemp();
    emit(mul, tempLeft, tempRight, resultTemp);

    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = resultTemp->sym;
  }
#line 1456 "parser.tab.cpp"
    break;

  case 19: /* expr: expr DIV expr  */
#line 146 "parser.y"
                  {
    expr* tempLeft = newtemp();
    emit(assign, (yyvsp[-2].exprVal), nullptr, tempLeft);

    expr* tempRight = newtemp();
    emit(assign, (yyvsp[0].exprVal), nullptr, tempRight);

    expr* resultTemp = newtemp();
    emit(divi, tempLeft, tempRight, resultTemp);

    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = resultTemp->sym;
  }
#line 1474 "parser.tab.cpp"
    break;

  case 20: /* expr: expr MOD expr  */
#line 159 "parser.y"
                  {
    expr* tempLeft = newtemp();
    emit(assign, (yyvsp[-2].exprVal), nullptr, tempLeft);

    expr* tempRight = newtemp();
    emit(assign, (yyvsp[0].exprVal), nullptr, tempRight);

    expr* resultTemp = newtemp();
    emit(mod, tempLeft, tempRight, resultTemp);

    (yyval.exprVal) = newexpr(arithexpr_e);
    (yyval.exprVal)->sym = resultTemp->sym;
  }
#line 1492 "parser.tab.cpp"
    break;

  case 21: /* expr: expr GT expr  */
#line 172 "parser.y"
                         {
      (yyval.exprVal) = newexpr(boolexpr_e);
      expr* tmp = newtemp();
      (yyval.exprVal)->sym = tmp->sym;
      emit(if_greater, (yyvsp[-2].exprVal), (yyvsp[0].exprVal), (yyval.exprVal));
    }
#line 1503 "parser.tab.cpp"
    break;

  case 22: /* expr: expr GTE expr  */
#line 178 "parser.y"
                         {
      (yyval.exprVal) = newexpr(boolexpr_e);
      expr* tmp = newtemp();
      (yyval.exprVal)->sym = tmp->sym;
      emit(if_greatereq, (yyvsp[-2].exprVal), (yyvsp[0].exprVal), (yyval.exprVal));
    }
#line 1514 "parser.tab.cpp"
    break;

  case 23: /* expr: expr LT expr  */
#line 184 "parser.y"
                         {
      (yyval.exprVal) = newexpr(boolexpr_e);
      expr* tmp = newtemp();
      (yyval.exprVal)->sym = tmp->sym;
      emit(if_less, (yyvsp[-2].exprVal), (yyvsp[0].exprVal), (yyval.exprVal));
    }
#line 1525 "parser.tab.cpp"
    break;

  case 24: /* expr: expr LTE expr  */
#line 190 "parser.y"
                         {
      (yyval.exprVal) = newexpr(boolexpr_e);
      expr* tmp = newtemp();
      (yyval.exprVal)->sym = tmp->sym;
      emit(if_lesseq, (yyvsp[-2].exprVal), (yyvsp[0].exprVal), (yyval.exprVal));
    }
#line 1536 "parser.tab.cpp"
    break;

  case 25: /* expr: expr EQUAL expr  */
#line 196 "parser.y"
                         {
      (yyval.exprVal) = newexpr(boolexpr_e);
      expr* tmp = newtemp();
      (yyval.exprVal)->sym = tmp->sym;
      emit(if_eq, (yyvsp[-2].exprVal), (yyvsp[0].exprVal), (yyval.exprVal));
    }
#line 1547 "parser.tab.cpp"
    break;

  case 26: /* expr: expr NEQUAL expr  */
#line 202 "parser.y"
                         {
      (yyval.exprVal) = newexpr(boolexpr_e);
      expr* tmp = newtemp();
      (yyval.exprVal)->sym = tmp->sym;
      emit(if_noteq, (yyvsp[-2].exprVal), (yyvsp[0].exprVal), (yyval.exprVal));
    }
#line 1558 "parser.tab.cpp"
    break;

  case 27: /* expr: expr AND expr  */
#line 208 "parser.y"
                         {
      (yyval.exprVal) = newexpr(boolexpr_e);
      expr* tmp = newtemp();
      (yyval.exprVal)->sym = tmp->sym;
      emit(and_, (yyvsp[-2].exprVal), (yyvsp[0].exprVal), (yyval.exprVal));
    }
#line 1569 "parser.tab.cpp"
    break;

  case 28: /* expr: expr OR expr  */
#line 214 "parser.y"
                         {
      (yyval.exprVal) = newexpr(boolexpr_e);
      expr* tmp = newtemp();
      (yyval.exprVal)->sym = tmp->sym;
      emit(or_, (yyvsp[-2].exprVal), (yyvsp[0].exprVal), (yyval.exprVal));
    }
#line 1580 "parser.tab.cpp"
    break;

  case 29: /* expr: MINUS expr  */
#line 221 "parser.y"
                            {
      (yyval.exprVal) = newexpr(arithexpr_e);
      expr* tmp = newtemp();
      (yyval.exprVal)->sym = tmp->sym;
      emit(uminus, (yyvsp[0].exprVal), nullptr, (yyval.exprVal));
    }
#line 1591 "parser.tab.cpp"
    break;

  case 30: /* expr: NOT expr  */
#line 227 "parser.y"
                         {
      (yyval.exprVal) = newexpr(boolexpr_e);
      expr* tmp = newtemp();
      (yyval.exprVal)->sym = tmp->sym;
      emit(not_, (yyvsp[0].exprVal), nullptr, (yyval.exprVal));
    }
#line 1602 "parser.tab.cpp"
    break;

  case 31: /* expr: INC lvalue  */
#line 234 "parser.y"
                         {
      if (!checkAssignable(symbolTable, (yyvsp[0].exprVal)->sym, yylineno)) YYERROR;
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(add, (yyvsp[0].exprVal), one, tmp);
      emit(assign, tmp, nullptr, (yyvsp[0].exprVal));
      (yyval.exprVal) = (yyvsp[0].exprVal);
    }
#line 1615 "parser.tab.cpp"
    break;

  case 32: /* expr: lvalue INC  */
#line 242 "parser.y"
                         {
      if (!checkAssignable(symbolTable, (yyvsp[-1].exprVal)->sym, yylineno)) YYERROR;
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(add, (yyvsp[-1].exprVal), one, tmp);
      emit(assign, tmp, nullptr, (yyvsp[-1].exprVal));
      (yyval.exprVal) = (yyvsp[-1].exprVal);
    }
#line 1628 "parser.tab.cpp"
    break;

  case 33: /* expr: DEC lvalue  */
#line 250 "parser.y"
                         {
      if (!checkAssignable(symbolTable, (yyvsp[0].exprVal)->sym, yylineno)) YYERROR;
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(sub, (yyvsp[0].exprVal), one, tmp);
      emit(assign, tmp, nullptr, (yyvsp[0].exprVal));
      (yyval.exprVal) = (yyvsp[0].exprVal);
    }
#line 1641 "parser.tab.cpp"
    break;

  case 34: /* expr: lvalue DEC  */
#line 258 "parser.y"
                         {
      if (!checkAssignable(symbolTable, (yyvsp[-1].exprVal)->sym, yylineno)) YYERROR;
      expr* one = newexpr_constnum(1);
      expr* tmp = newtemp();
      emit(sub, (yyvsp[-1].exprVal), one, tmp);
      emit(assign, tmp, nullptr, (yyvsp[-1].exprVal));
      (yyval.exprVal) = (yyvsp[-1].exprVal);
    }
#line 1654 "parser.tab.cpp"
    break;

  case 35: /* expr: factor  */
#line 267 "parser.y"
                         { (yyval.exprVal) = (yyvsp[0].exprVal); }
#line 1660 "parser.tab.cpp"
    break;

  case 36: /* factor: LP expr RP  */
#line 271 "parser.y"
            {
                /* just unwrap the expr inside the () */
                (yyval.exprVal) = (yyvsp[-1].exprVal);
                }
#line 1669 "parser.tab.cpp"
    break;

  case 37: /* factor: primary  */
#line 278 "parser.y"
                {
                if ((yyvsp[0].exprVal)->type == tableitem_e) {
                    (yyval.exprVal) = emit_iftableitem((yyvsp[0].exprVal));
                } else {
                    (yyval.exprVal) = (yyvsp[0].exprVal);
                }
                }
#line 1681 "parser.tab.cpp"
    break;

  case 38: /* assignexpr: lvalue ASSIGN expr  */
#line 289 "parser.y"
                       {
      if (!checkAssignable(symbolTable, (yyvsp[-2].exprVal)->sym, yylineno)) YYERROR;

      if ((yyvsp[-2].exprVal)->type == tableitem_e) {
        emit(tablesetelem, (yyvsp[-2].exprVal), (yyvsp[-2].exprVal)->index, (yyvsp[0].exprVal));
      } else {
        emit(assign, (yyvsp[0].exprVal), nullptr, (yyvsp[-2].exprVal));
      }
      (yyval.exprVal) = (yyvsp[-2].exprVal);
    }
#line 1696 "parser.tab.cpp"
    break;

  case 39: /* primary: lvalue  */
#line 302 "parser.y"
                          { (yyval.exprVal) = (yyvsp[0].exprVal); }
#line 1702 "parser.tab.cpp"
    break;

  case 40: /* primary: normal_call  */
#line 303 "parser.y"
                          { (yyval.exprVal) = (yyvsp[0].exprVal); }
#line 1708 "parser.tab.cpp"
    break;

  case 41: /* primary: method_call  */
#line 304 "parser.y"
                          { (yyval.exprVal) = (yyvsp[0].exprVal); }
#line 1714 "parser.tab.cpp"
    break;

  case 42: /* primary: %empty  */
#line 305 "parser.y"
                          { /* table literals TBD */ }
#line 1720 "parser.tab.cpp"
    break;

  case 43: /* primary: LP funcdef RP  */
#line 306 "parser.y"
                          { (yyval.exprVal) = (yyvsp[-1].exprVal); }
#line 1726 "parser.tab.cpp"
    break;

  case 44: /* primary: INTEGER  */
#line 307 "parser.y"
                          {
      (yyval.exprVal) = newexpr(constnum_e);  (yyval.exprVal)->numConst  = (yyvsp[0].intval);
    }
#line 1734 "parser.tab.cpp"
    break;

  case 45: /* primary: FLOAT  */
#line 310 "parser.y"
                          {
      (yyval.exprVal) = newexpr(constnum_e);  (yyval.exprVal)->numConst  = (yyvsp[0].floatval);
    }
#line 1742 "parser.tab.cpp"
    break;

  case 46: /* primary: STRING  */
#line 313 "parser.y"
                          {
      (yyval.exprVal) = newexpr(conststring_e); (yyval.exprVal)->strConst = *(yyvsp[0].str);
    }
#line 1750 "parser.tab.cpp"
    break;

  case 47: /* primary: TRUE  */
#line 316 "parser.y"
                          {
      (yyval.exprVal) = newexpr(constbool_e);  (yyval.exprVal)->boolConst = true;
    }
#line 1758 "parser.tab.cpp"
    break;

  case 48: /* primary: FALSE  */
#line 319 "parser.y"
                          {
      (yyval.exprVal) = newexpr(constbool_e);  (yyval.exprVal)->boolConst = false;
    }
#line 1766 "parser.tab.cpp"
    break;

  case 49: /* primary: NIL  */
#line 322 "parser.y"
                          {
      (yyval.exprVal) = newexpr(nil_e);
    }
#line 1774 "parser.tab.cpp"
    break;

  case 50: /* lvalue: IDENTIFIER  */
#line 329 "parser.y"
               {
      Symbol* sym = handlePlainIdentifier(symbolTable, *(yyvsp[0].str), yylineno);
      if (!sym) YYERROR;
      (yyval.exprVal) = newexpr(var_e);
      (yyval.exprVal)->sym = sym;
    }
#line 1785 "parser.tab.cpp"
    break;

  case 51: /* lvalue: LOCAL IDENTIFIER  */
#line 335 "parser.y"
                     {
      Symbol* sym = handleLocalIdentifier(symbolTable, *(yyvsp[0].str), yylineno);
      if (!sym) YYERROR;
      (yyval.exprVal) = newexpr(var_e);
      (yyval.exprVal)->sym = sym;
    }
#line 1796 "parser.tab.cpp"
    break;

  case 52: /* lvalue: NS IDENTIFIER  */
#line 341 "parser.y"
                  {
      Symbol* sym = handleGlobalIdentifier(symbolTable, *(yyvsp[0].str), yylineno);
      if (!sym) YYERROR;
      (yyval.exprVal) = newexpr(var_e);
      (yyval.exprVal)->sym = sym;
    }
#line 1807 "parser.tab.cpp"
    break;

  case 53: /* lvalue: member  */
#line 347 "parser.y"
                       { (yyval.exprVal) = (yyvsp[0].exprVal); }
#line 1813 "parser.tab.cpp"
    break;

  case 54: /* member: lvalue DOT IDENTIFIER  */
#line 353 "parser.y"
                          {
      (yyval.exprVal) = newexpr(tableitem_e);
      (yyval.exprVal)->sym   = (yyvsp[-2].exprVal)->sym;
      (yyval.exprVal)->index = newexpr_conststring(*(yyvsp[0].str));
    }
#line 1823 "parser.tab.cpp"
    break;

  case 55: /* member: member DOT IDENTIFIER  */
#line 358 "parser.y"
                          {
      (yyval.exprVal) = newexpr(tableitem_e);
      (yyval.exprVal)->sym   = (yyvsp[-2].exprVal)->sym;
      (yyval.exprVal)->index = newexpr_conststring(*(yyvsp[0].str));
    }
#line 1833 "parser.tab.cpp"
    break;

  case 56: /* member: lvalue LB expr RB  */
#line 363 "parser.y"
                      {
      (yyval.exprVal) = newexpr(tableitem_e);
      (yyval.exprVal)->sym   = (yyvsp[-3].exprVal)->sym;
      (yyval.exprVal)->index = (yyvsp[-1].exprVal);
    }
#line 1843 "parser.tab.cpp"
    break;

  case 57: /* member: member LB expr RB  */
#line 368 "parser.y"
                      {
      (yyval.exprVal) = newexpr(tableitem_e);
      (yyval.exprVal)->sym   = (yyvsp[-3].exprVal)->sym;
      (yyval.exprVal)->index = (yyvsp[-1].exprVal);
    }
#line 1853 "parser.tab.cpp"
    break;

  case 58: /* normal_call: primary LP elist RP  */
#line 380 "parser.y"
    {
      /* primary→function address */
      if (!checkCallable(symbolTable, (yyvsp[-3].exprVal)->sym, yylineno)) YYERROR;
      emit(call, (yyvsp[-3].exprVal), nullptr, nullptr);
      expr* result = newtemp();
      emit(getretval, nullptr, nullptr, result);
      (yyval.exprVal) = result;
    }
#line 1866 "parser.tab.cpp"
    break;

  case 59: /* method_call: primary DD IDENTIFIER LP elist RP  */
#line 395 "parser.y"
    {
      /* build tableitem_e for obj.method */
      expr* meth = newexpr(tableitem_e);
      meth->sym   = (yyvsp[-5].exprVal)->sym;
      meth->index = newexpr_conststring(*(yyvsp[-3].str));

      /* fetch the function address */
      expr* funcAddr = emit_iftableitem(meth);

      /* first arg = the object itself */
      emit(param, (yyvsp[-5].exprVal), nullptr, nullptr);
      /* elist has done the rest */

      /* call + getretval */
      emit(call, funcAddr, nullptr, nullptr);
      expr* result = newtemp();
      emit(getretval, nullptr, nullptr, result);
      (yyval.exprVal) = result;
    }
#line 1890 "parser.tab.cpp"
    break;

  case 60: /* elist: %empty  */
#line 417 "parser.y"
    {
      /* no args → nothing to emit */
    }
#line 1898 "parser.tab.cpp"
    break;

  case 61: /* elist: expr_list  */
#line 421 "parser.y"
    { /* expr_list has already emitted all `param` quads */ }
#line 1904 "parser.tab.cpp"
    break;

  case 62: /* expr_list: expr  */
#line 426 "parser.y"
    {
      /* push one arg */
      emit(param, (yyvsp[0].exprVal), nullptr, nullptr);
    }
#line 1913 "parser.tab.cpp"
    break;

  case 63: /* expr_list: expr_list COMMA expr  */
#line 431 "parser.y"
    {
      /* push next arg */
      emit(param, (yyvsp[0].exprVal), nullptr, nullptr);
    }
#line 1922 "parser.tab.cpp"
    break;

  case 64: /* $@1: %empty  */
#line 458 "parser.y"
              {
                  // Enter a new non-function scope
                  symbolTable.enterScope(false);
              }
#line 1931 "parser.tab.cpp"
    break;

  case 65: /* block: LAB $@1 stmt_list RAB  */
#line 463 "parser.y"
              {
                  // Exit the scope when leaving the block
                  symbolTable.exitScope();
              }
#line 1940 "parser.tab.cpp"
    break;

  case 66: /* $@2: %empty  */
#line 470 "parser.y"
                {
                /* create and enter the new function symbol */
                Symbol* sym = handleFunctionDefinition(symbolTable, *(yyvsp[0].str), yylineno);
                if (!sym) YYERROR;
                contextTracker.enterFunction();
                /* stash the Symbol* in the <sym> field of this production */
                (yyvsp[-1].sym) = sym;
                }
#line 1953 "parser.tab.cpp"
    break;

  case 67: /* funcdef: FUNCTION IDENTIFIER $@2 LP idlist RP function_body  */
#line 479 "parser.y"
                {
                /* exit function scope */
                contextTracker.exitFunction();
                symbolTable.exitScope(true);

                /* now wrap that Symbol* into an expr* */
                expr* fe = newexpr(programfunc_e);
                fe->sym = (yyvsp[-6].sym);
                (yyval.exprVal) = fe;
                }
#line 1968 "parser.tab.cpp"
    break;

  case 68: /* $@3: %empty  */
#line 492 "parser.y"
                {
                /* generate a unique name */
                static int anonCount = 0;
                char tmpname[32];
                sprintf(tmpname, "$anon%d", anonCount++);
                Symbol* sym = handleFunctionDefinition(symbolTable, tmpname, yylineno);
                if (!sym) YYERROR;
                contextTracker.enterFunction();
                (yyvsp[0].sym) = sym;
                }
#line 1983 "parser.tab.cpp"
    break;

  case 69: /* funcdef: FUNCTION $@3 LP idlist RP function_body  */
#line 503 "parser.y"
                {
                symbolTable.exitScope(true);
                contextTracker.exitFunction();

                expr* fe = newexpr(programfunc_e);
                fe->sym = (yyvsp[-5].sym);
                (yyval.exprVal) = fe;
                }
#line 1996 "parser.tab.cpp"
    break;

  case 71: /* idlist: %empty  */
#line 539 "parser.y"
              {
              }
#line 2003 "parser.tab.cpp"
    break;

  case 72: /* idlist: IDENTIFIER  */
#line 542 "parser.y"
              {
                  // First formal parameter - use the handler function
                  Symbol* sym = handleFormalParameter(symbolTable, *(yyvsp[0].str), yylineno);
                  if (!sym) {
                      // Error already reported by the handler function
                      YYERROR;
                  }
              }
#line 2016 "parser.tab.cpp"
    break;

  case 73: /* idlist: IDENTIFIER COMMA idlist  */
#line 551 "parser.y"
              {
                  // Formal parameter followed by more parameters - use the handler function
                  Symbol* sym = handleFormalParameter(symbolTable, *(yyvsp[-2].str), yylineno);
                  if (!sym) {
                      // Error already reported by the handler function
                      YYERROR;
                  }
              }
#line 2029 "parser.tab.cpp"
    break;

  case 76: /* $@4: %empty  */
#line 565 "parser.y"
              {
                  // Enter loop context before processing loop body
                  contextTracker.enterLoop();
              }
#line 2038 "parser.tab.cpp"
    break;

  case 77: /* whilestmt: WHILE LP expr RP $@4 stmt  */
#line 570 "parser.y"
              {
                  // Exit loop context after processing loop body
                  contextTracker.exitLoop();
              }
#line 2047 "parser.tab.cpp"
    break;

  case 78: /* $@5: %empty  */
#line 577 "parser.y"
              {
                  // Enter loop context before processing loop body
                  contextTracker.enterLoop();
              }
#line 2056 "parser.tab.cpp"
    break;

  case 79: /* forstmt: FOR LP elist SEMI expr SEMI elist RP $@5 stmt  */
#line 582 "parser.y"
              {
                  // Exit loop context after processing loop body
                  contextTracker.exitLoop();
              }
#line 2065 "parser.tab.cpp"
    break;

  case 80: /* returnstmt: RETURN expr SEMI  */
#line 589 "parser.y"
              {
                  // Check if return is used inside a function
                  if (!contextTracker.isInFunction()) {
                      std::cerr << "Error at line " << yylineno 
                                << ": 'return' statement must be inside a function" << std::endl;
                      YYERROR;
                  }
              }
#line 2078 "parser.tab.cpp"
    break;

  case 81: /* returnstmt: RETURN SEMI  */
#line 598 "parser.y"
              {
                  // Check if return is used inside a function
                  if (!contextTracker.isInFunction()) {
                      std::cerr << "Error at line " << yylineno 
                                << ": 'return' statement must be inside a function" << std::endl;
                      YYERROR;
                  }
              }
#line 2091 "parser.tab.cpp"
    break;


#line 2095 "parser.tab.cpp"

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
  ++yynerrs;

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
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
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

#line 609 "parser.y"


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
