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
#line 7 "src/parser/parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "expression.h"
#include "declaration.h"
#include "assignment.h"
#include "condition.h"
#include "semantic.h"
#include "errors.h"

extern int lex_errors;
extern int check_only;

int yylex(void);
void yyerror(const char *s);

static char *current_type = NULL;

/* AST node for a numeric constant ("12" or "3.5") with an optional sign */
static ASTNode *constant_node(char sign, const char *digits)
{
    Value v = operand_from_const(digits, sign == '-');

    return (v.type == VT_FLOAT) ? create_float(v.f) : create_number(v.i);
}

/* every AST node remembers where it starts, for semantic error messages */
static ASTNode *at(ASTNode *node, int line, int col)
{
    return set_pos(node, line, col);
}

/* condition node: checked once, right here, with line and column */
static ASTNode *make_cond(CondOp op, ASTNode *l, ASTNode *r, int line, int col)
{
    ASTNode *c = at(create_condition(op, l, r), line, col);

    check_condition_node(c);
    return c;
}

#line 116 "build/parser.tab.c"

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

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_TYPE = 3,                       /* TYPE  */
  YYSYMBOL_IDF = 4,                        /* IDF  */
  YYSYMBOL_CST = 5,                        /* CST  */
  YYSYMBOL_STR = 6,                        /* STR  */
  YYSYMBOL_IMPORT = 7,                     /* IMPORT  */
  YYSYMBOL_LIBRARY = 8,                    /* LIBRARY  */
  YYSYMBOL_WRITE = 9,                      /* WRITE  */
  YYSYMBOL_PLUS = 10,                      /* PLUS  */
  YYSYMBOL_MINUS = 11,                     /* MINUS  */
  YYSYMBOL_MUL = 12,                       /* MUL  */
  YYSYMBOL_DIV = 13,                       /* DIV  */
  YYSYMBOL_BOOL_TRUE = 14,                 /* BOOL_TRUE  */
  YYSYMBOL_BOOL_FALSE = 15,                /* BOOL_FALSE  */
  YYSYMBOL_CONSTENT = 16,                  /* CONSTENT  */
  YYSYMBOL_EQUAL = 17,                     /* EQUAL  */
  YYSYMBOL_PVG = 18,                       /* PVG  */
  YYSYMBOL_COMMA = 19,                     /* COMMA  */
  YYSYMBOL_BEGIN_PROG = 20,                /* BEGIN_PROG  */
  YYSYMBOL_END_PROG = 21,                  /* END_PROG  */
  YYSYMBOL_IF = 22,                        /* IF  */
  YYSYMBOL_ELSE = 23,                      /* ELSE  */
  YYSYMBOL_WHILE = 24,                     /* WHILE  */
  YYSYMBOL_EQ = 25,                        /* EQ  */
  YYSYMBOL_NE = 26,                        /* NE  */
  YYSYMBOL_GE = 27,                        /* GE  */
  YYSYMBOL_LE = 28,                        /* LE  */
  YYSYMBOL_GT = 29,                        /* GT  */
  YYSYMBOL_LT = 30,                        /* LT  */
  YYSYMBOL_AND = 31,                       /* AND  */
  YYSYMBOL_OR = 32,                        /* OR  */
  YYSYMBOL_NOT = 33,                       /* NOT  */
  YYSYMBOL_LPAREN = 34,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 35,                    /* RPAREN  */
  YYSYMBOL_LBRACE = 36,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 37,                    /* RBRACE  */
  YYSYMBOL_LBRACKET = 38,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 39,                  /* RBRACKET  */
  YYSYMBOL_YYACCEPT = 40,                  /* $accept  */
  YYSYMBOL_program = 41,                   /* program  */
  YYSYMBOL_42_1 = 42,                      /* $@1  */
  YYSYMBOL_begin_part = 43,                /* begin_part  */
  YYSYMBOL_imports = 44,                   /* imports  */
  YYSYMBOL_import_decl = 45,               /* import_decl  */
  YYSYMBOL_declarations = 46,              /* declarations  */
  YYSYMBOL_declaration = 47,               /* declaration  */
  YYSYMBOL_48_2 = 48,                      /* $@2  */
  YYSYMBOL_decl_list = 49,                 /* decl_list  */
  YYSYMBOL_decl_item = 50,                 /* decl_item  */
  YYSYMBOL_stmt_list = 51,                 /* stmt_list  */
  YYSYMBOL_stmt = 52,                      /* stmt  */
  YYSYMBOL_block = 53,                     /* block  */
  YYSYMBOL_else_part = 54,                 /* else_part  */
  YYSYMBOL_afactor = 55,                   /* afactor  */
  YYSYMBOL_aterm = 56,                     /* aterm  */
  YYSYMBOL_aexpr = 57,                     /* aexpr  */
  YYSYMBOL_acond = 58                      /* acond  */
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
# elif defined _MSC_VER
   /* MSVC defines neither __PTRDIFF_MAX__ nor PTRDIFF_MAX -- the latter lives
      in <stdint.h>, which is included above only for C99 and later, and MSVC
      reports __STDC_VERSION__ only under /std:c11 or later.  ptrdiff_t is 64
      bits on 64-bit Windows, so the 'long' fallback below would truncate it
      and every x64 build would warn C4244.  <stddef.h> is enough here;
      reaching for <stdint.h> instead would redefine the integer limits a
      generated flex scanner declares when both files meet in one translation
      unit.  */
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  ifdef _WIN64
#   define YYPTRDIFF_MAXIMUM LLONG_MAX
#  else
#   define YYPTRDIFF_MAXIMUM INT_MAX
#  endif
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
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   104

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  40
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  19
/* YYNRULES -- Number of rules.  */
#define YYNRULES  49
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  106

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   294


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
      35,    36,    37,    38,    39
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    85,    85,    84,   100,   101,   113,   118,   125,   136,
     137,   141,   141,   147,   157,   158,   162,   168,   175,   189,
     194,   201,   208,   215,   225,   230,   237,   244,   249,   261,
     267,   273,   279,   285,   290,   295,   301,   307,   314,   319,
     324,   331,   336,   341,   348,   349,   350,   351,   352,   353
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
  "\"end of file\"", "error", "\"invalid token\"", "TYPE", "IDF", "CST",
  "STR", "IMPORT", "LIBRARY", "WRITE", "PLUS", "MINUS", "MUL", "DIV",
  "BOOL_TRUE", "BOOL_FALSE", "CONSTENT", "EQUAL", "PVG", "COMMA",
  "BEGIN_PROG", "END_PROG", "IF", "ELSE", "WHILE", "EQ", "NE", "GE", "LE",
  "GT", "LT", "AND", "OR", "NOT", "LPAREN", "RPAREN", "LBRACE", "RBRACE",
  "LBRACKET", "RBRACKET", "$accept", "program", "$@1", "begin_part",
  "imports", "import_decl", "declarations", "declaration", "$@2",
  "decl_list", "decl_item", "stmt_list", "stmt", "block", "else_part",
  "afactor", "aterm", "aexpr", "acond", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-52)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
     -52,     3,    -6,   -52,    25,   -52,   -52,    23,    39,   -52,
     -52,    48,   -52,   -52,   -52,    17,    58,    54,    -4,    42,
     -52,    60,    -1,    22,   -52,    49,    53,   -52,     4,    81,
     -52,    17,     4,     4,     4,    82,     4,     4,    51,   -52,
     -52,    85,    86,   -52,   -52,     4,   -52,    52,    69,    55,
     -52,    18,    21,     1,    73,    43,    61,    62,     4,   -52,
     -52,    15,     4,     4,     4,     4,   -52,   -52,   -52,    76,
      91,     4,     4,     4,     4,     4,     4,    63,    63,    13,
     -52,   -52,   -52,    52,    52,     4,    65,    69,    69,    69,
      69,    69,    69,   -52,    75,   -52,   -52,    56,    83,    -2,
      63,   -52,   -52,   -52,   -52,   -52
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       6,     0,     2,     1,     0,     9,     7,     0,     5,     8,
      11,     0,     4,    19,    10,     0,     0,     0,    16,     0,
      14,     0,     0,     0,     3,     0,     0,    20,     0,     0,
      12,     0,     0,     0,     0,     0,     0,     0,    35,    29,
      32,     0,     0,    33,    34,     0,    38,    41,    17,     0,
      15,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,     0,     0,     0,     0,     0,    18,    13,    21,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,    39,    40,    42,    43,     0,     0,    48,    49,    46,
      47,    44,    45,    19,    27,    24,    36,     0,     0,     0,
       0,    25,    22,    23,    26,    28
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -52,   -52,   -52,   -52,   -52,   -52,   -52,   -52,   -52,   -52,
      71,    10,   -52,   -51,   -52,    19,    20,   -28,    67
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     1,     5,    13,     2,     6,     8,    14,    15,    19,
      20,    17,    27,    94,   101,    46,    47,    55,    56
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      48,     4,    22,     3,    51,    52,    53,    23,    38,    39,
      40,    64,    65,    28,    41,    42,    33,    61,    43,    44,
      25,    18,    26,    64,    65,    64,    65,    95,    64,    65,
      79,    64,    65,     7,    29,   104,    67,    34,    45,    68,
      69,     9,    10,    87,    88,    89,    90,    91,    92,   105,
      80,    16,    96,    64,    65,    11,    35,    97,    22,    12,
      30,    31,    21,    23,    62,    63,    64,    65,    71,    72,
      73,    74,    75,    76,   102,    24,    25,    32,    26,    64,
      65,    81,    82,    36,    83,    84,    49,    37,    54,    58,
      59,    60,    70,    85,    66,    86,    77,    78,   100,    93,
      98,   103,    50,    99,    57
};

static const yytype_int8 yycheck[] =
{
      28,     7,     4,     0,    32,    33,    34,     9,     4,     5,
       6,    10,    11,    17,    10,    11,    17,    45,    14,    15,
      22,     4,    24,    10,    11,    10,    11,    78,    10,    11,
      58,    10,    11,     8,    38,    37,    18,    38,    34,    18,
      39,    18,     3,    71,    72,    73,    74,    75,    76,   100,
      35,     3,    39,    10,    11,    16,    34,    85,     4,    20,
      18,    19,     4,     9,    12,    13,    10,    11,    25,    26,
      27,    28,    29,    30,    18,    21,    22,    17,    24,    10,
      11,    62,    63,    34,    64,    65,     5,    34,     6,    38,
       5,     5,    19,    17,    39,     4,    35,    35,    23,    36,
      35,    18,    31,    93,    37
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    41,    44,     0,     7,    42,    45,     8,    46,    18,
       3,    16,    20,    43,    47,    48,     3,    51,     4,    49,
      50,     4,     4,     9,    21,    22,    24,    52,    17,    38,
      18,    19,    17,    17,    38,    34,    34,    34,     4,     5,
       6,    10,    11,    14,    15,    34,    55,    56,    57,     5,
      50,    57,    57,    57,     6,    57,    58,    58,    38,     5,
       5,    57,    12,    13,    10,    11,    39,    18,    18,    39,
      19,    25,    26,    27,    28,    29,    30,    35,    35,    57,
      35,    55,    55,    56,    56,    17,     4,    57,    57,    57,
      57,    57,    57,    36,    53,    53,    39,    57,    35,    51,
      23,    54,    18,    18,    37,    53
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    40,    42,    41,    43,    43,    44,    44,    45,    46,
      46,    48,    47,    47,    49,    49,    50,    50,    50,    51,
      51,    52,    52,    52,    52,    52,    53,    54,    54,    55,
      55,    55,    55,    55,    55,    55,    55,    55,    56,    56,
      56,    57,    57,    57,    58,    58,    58,    58,    58,    58
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     6,     1,     0,     0,     2,     3,     0,
       2,     0,     4,     6,     1,     3,     1,     3,     4,     0,
       2,     4,     7,     7,     5,     6,     3,     0,     2,     1,
       2,     2,     1,     1,     1,     1,     4,     3,     1,     3,
       3,     1,     3,     3,     3,     3,     3,     3,     3,     3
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

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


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


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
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
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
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
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  switch (yykind)
    {
    case YYSYMBOL_TYPE: /* TYPE  */
#line 74 "src/parser/parser.y"
            { free(((*yyvaluep).str)); }
#line 1071 "build/parser.tab.c"
        break;

    case YYSYMBOL_IDF: /* IDF  */
#line 74 "src/parser/parser.y"
            { free(((*yyvaluep).str)); }
#line 1077 "build/parser.tab.c"
        break;

    case YYSYMBOL_CST: /* CST  */
#line 74 "src/parser/parser.y"
            { free(((*yyvaluep).str)); }
#line 1083 "build/parser.tab.c"
        break;

    case YYSYMBOL_STR: /* STR  */
#line 74 "src/parser/parser.y"
            { free(((*yyvaluep).str)); }
#line 1089 "build/parser.tab.c"
        break;

    case YYSYMBOL_stmt_list: /* stmt_list  */
#line 75 "src/parser/parser.y"
            { free_ast(((*yyvaluep).node)); }
#line 1095 "build/parser.tab.c"
        break;

    case YYSYMBOL_stmt: /* stmt  */
#line 75 "src/parser/parser.y"
            { free_ast(((*yyvaluep).node)); }
#line 1101 "build/parser.tab.c"
        break;

    case YYSYMBOL_block: /* block  */
#line 75 "src/parser/parser.y"
            { free_ast(((*yyvaluep).node)); }
#line 1107 "build/parser.tab.c"
        break;

    case YYSYMBOL_else_part: /* else_part  */
#line 75 "src/parser/parser.y"
            { free_ast(((*yyvaluep).node)); }
#line 1113 "build/parser.tab.c"
        break;

    case YYSYMBOL_afactor: /* afactor  */
#line 75 "src/parser/parser.y"
            { free_ast(((*yyvaluep).node)); }
#line 1119 "build/parser.tab.c"
        break;

    case YYSYMBOL_aterm: /* aterm  */
#line 75 "src/parser/parser.y"
            { free_ast(((*yyvaluep).node)); }
#line 1125 "build/parser.tab.c"
        break;

    case YYSYMBOL_aexpr: /* aexpr  */
#line 75 "src/parser/parser.y"
            { free_ast(((*yyvaluep).node)); }
#line 1131 "build/parser.tab.c"
        break;

    case YYSYMBOL_acond: /* acond  */
#line 75 "src/parser/parser.y"
            { free_ast(((*yyvaluep).node)); }
#line 1137 "build/parser.tab.c"
        break;

      default:
        break;
    }
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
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

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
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
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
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
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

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
      yyerror_range[1] = yylloc;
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
  *++yylsp = yylloc;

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

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* $@1: %empty  */
#line 85 "src/parser/parser.y"
      {
          /* yylloc = first token after the imports */
          if ((yyvsp[0].num) == 0)
              struct_error(yylloc.first_line, yylloc.first_column,
                           "there is no library BIBSI.io");
      }
#line 1437 "build/parser.tab.c"
    break;

  case 3: /* program: imports $@1 declarations begin_part stmt_list END_PROG  */
#line 92 "src/parser/parser.y"
      {
          if (lex_errors == 0 && sem_errors == 0 && struct_errors == 0 && !check_only)
              exec_ast((yyvsp[-1].node));
          free_ast((yyvsp[-1].node));
      }
#line 1447 "build/parser.tab.c"
    break;

  case 5: /* begin_part: %empty  */
#line 102 "src/parser/parser.y"
      {
          struct_error(yylloc.first_line, yylloc.first_column,
                       "there is no Begin");
      }
#line 1456 "build/parser.tab.c"
    break;

  case 6: /* imports: %empty  */
#line 114 "src/parser/parser.y"
      {
          (yyval.num) = 0;
      }
#line 1464 "build/parser.tab.c"
    break;

  case 7: /* imports: imports import_decl  */
#line 119 "src/parser/parser.y"
      {
          (yyval.num) = (yyvsp[-1].num) + 1;
      }
#line 1472 "build/parser.tab.c"
    break;

  case 8: /* import_decl: IMPORT LIBRARY PVG  */
#line 126 "src/parser/parser.y"
      {
          printf("Import BIBSI.io correct!\n");
      }
#line 1480 "build/parser.tab.c"
    break;

  case 11: /* $@2: %empty  */
#line 141 "src/parser/parser.y"
           { current_type = (yyvsp[0].str); }
#line 1486 "build/parser.tab.c"
    break;

  case 12: /* declaration: TYPE $@2 decl_list PVG  */
#line 142 "src/parser/parser.y"
      {
          free(current_type);
          current_type = NULL;
      }
#line 1495 "build/parser.tab.c"
    break;

  case 13: /* declaration: CONSTENT TYPE IDF EQUAL aexpr PVG  */
#line 148 "src/parser/parser.y"
      {
          declare_from_expr((yyvsp[-4].str), (yyvsp[-3].str), (yyvsp[-1].node), 1, (yylsp[-3]).first_line, (yylsp[-3]).first_column);
          free_ast((yyvsp[-1].node));
          free((yyvsp[-4].str));
          free((yyvsp[-3].str));
      }
#line 1506 "build/parser.tab.c"
    break;

  case 16: /* decl_item: IDF  */
#line 163 "src/parser/parser.y"
      {
          declare_variable(current_type, (yyvsp[0].str), NULL, (yylsp[0]).first_line, (yylsp[0]).first_column);
          free((yyvsp[0].str));
      }
#line 1515 "build/parser.tab.c"
    break;

  case 17: /* decl_item: IDF EQUAL aexpr  */
#line 169 "src/parser/parser.y"
      {
          declare_from_expr(current_type, (yyvsp[-2].str), (yyvsp[0].node), 0, (yylsp[-2]).first_line, (yylsp[-2]).first_column);
          free_ast((yyvsp[0].node));
          free((yyvsp[-2].str));
      }
#line 1525 "build/parser.tab.c"
    break;

  case 18: /* decl_item: IDF LBRACKET CST RBRACKET  */
#line 176 "src/parser/parser.y"
      {
          declare_array(current_type, (yyvsp[-3].str), (yyvsp[-1].str), (yylsp[-3]).first_line, (yylsp[-3]).first_column,
                        (yylsp[-1]).first_line, (yylsp[-1]).first_column);
          free((yyvsp[-3].str));
          free((yyvsp[-1].str));
      }
#line 1536 "build/parser.tab.c"
    break;

  case 19: /* stmt_list: %empty  */
#line 190 "src/parser/parser.y"
      {
          (yyval.node) = NULL;
      }
#line 1544 "build/parser.tab.c"
    break;

  case 20: /* stmt_list: stmt_list stmt  */
#line 195 "src/parser/parser.y"
      {
          (yyval.node) = append_statement((yyvsp[-1].node), (yyvsp[0].node));
      }
#line 1552 "build/parser.tab.c"
    break;

  case 21: /* stmt: IDF EQUAL aexpr PVG  */
#line 202 "src/parser/parser.y"
      {
          (yyval.node) = at(create_assignment((yyvsp[-3].str), (yyvsp[-1].node)), (yylsp[-3]).first_line, (yylsp[-3]).first_column);
          check_assignment((yyval.node));
          free((yyvsp[-3].str));
      }
#line 1562 "build/parser.tab.c"
    break;

  case 22: /* stmt: IDF LBRACKET aexpr RBRACKET EQUAL aexpr PVG  */
#line 209 "src/parser/parser.y"
      {
          (yyval.node) = at(create_array_assignment((yyvsp[-6].str), (yyvsp[-4].node), (yyvsp[-1].node)), (yylsp[-6]).first_line, (yylsp[-6]).first_column);
          check_array_assignment((yyval.node));
          free((yyvsp[-6].str));
      }
#line 1572 "build/parser.tab.c"
    break;

  case 23: /* stmt: WRITE LPAREN STR COMMA IDF RPAREN PVG  */
#line 216 "src/parser/parser.y"
      {
          (yyval.node) = at(create_write((yyvsp[-4].str), (yyvsp[-2].str)), (yylsp[-4]).first_line, (yylsp[-4]).first_column);
          (yyval.node)->line2 = (yylsp[-2]).first_line;
          (yyval.node)->col2  = (yylsp[-2]).first_column;
          check_write((yyval.node));
          free((yyvsp[-4].str));
          free((yyvsp[-2].str));
      }
#line 1585 "build/parser.tab.c"
    break;

  case 24: /* stmt: WHILE LPAREN acond RPAREN block  */
#line 226 "src/parser/parser.y"
      {
          (yyval.node) = at(create_while((yyvsp[-2].node), (yyvsp[0].node)), (yylsp[-4]).first_line, (yylsp[-4]).first_column);
      }
#line 1593 "build/parser.tab.c"
    break;

  case 25: /* stmt: IF LPAREN acond RPAREN block else_part  */
#line 231 "src/parser/parser.y"
      {
          (yyval.node) = at(create_if((yyvsp[-3].node), (yyvsp[-1].node), (yyvsp[0].node)), (yylsp[-5]).first_line, (yylsp[-5]).first_column);
      }
#line 1601 "build/parser.tab.c"
    break;

  case 26: /* block: LBRACE stmt_list RBRACE  */
#line 238 "src/parser/parser.y"
      {
          (yyval.node) = (yyvsp[-1].node);
      }
#line 1609 "build/parser.tab.c"
    break;

  case 27: /* else_part: %empty  */
#line 245 "src/parser/parser.y"
      {
          (yyval.node) = NULL;
      }
#line 1617 "build/parser.tab.c"
    break;

  case 28: /* else_part: ELSE block  */
#line 250 "src/parser/parser.y"
      {
          (yyval.node) = (yyvsp[0].node);
      }
#line 1625 "build/parser.tab.c"
    break;

  case 29: /* afactor: CST  */
#line 262 "src/parser/parser.y"
      {
          (yyval.node) = at(constant_node('+', (yyvsp[0].str)), (yylsp[0]).first_line, (yylsp[0]).first_column);
          free((yyvsp[0].str));
      }
#line 1634 "build/parser.tab.c"
    break;

  case 30: /* afactor: PLUS CST  */
#line 268 "src/parser/parser.y"
      {
          (yyval.node) = at(constant_node('+', (yyvsp[0].str)), (yylsp[-1]).first_line, (yylsp[-1]).first_column);
          free((yyvsp[0].str));
      }
#line 1643 "build/parser.tab.c"
    break;

  case 31: /* afactor: MINUS CST  */
#line 274 "src/parser/parser.y"
      {
          (yyval.node) = at(constant_node('-', (yyvsp[0].str)), (yylsp[-1]).first_line, (yylsp[-1]).first_column);
          free((yyvsp[0].str));
      }
#line 1652 "build/parser.tab.c"
    break;

  case 32: /* afactor: STR  */
#line 280 "src/parser/parser.y"
      {
          (yyval.node) = at(create_string((yyvsp[0].str)), (yylsp[0]).first_line, (yylsp[0]).first_column);
          free((yyvsp[0].str));
      }
#line 1661 "build/parser.tab.c"
    break;

  case 33: /* afactor: BOOL_TRUE  */
#line 286 "src/parser/parser.y"
      {
          (yyval.node) = at(create_bool(1), (yylsp[0]).first_line, (yylsp[0]).first_column);
      }
#line 1669 "build/parser.tab.c"
    break;

  case 34: /* afactor: BOOL_FALSE  */
#line 291 "src/parser/parser.y"
      {
          (yyval.node) = at(create_bool(0), (yylsp[0]).first_line, (yylsp[0]).first_column);
      }
#line 1677 "build/parser.tab.c"
    break;

  case 35: /* afactor: IDF  */
#line 296 "src/parser/parser.y"
      {
          (yyval.node) = at(create_variable((yyvsp[0].str)), (yylsp[0]).first_line, (yylsp[0]).first_column);
          free((yyvsp[0].str));
      }
#line 1686 "build/parser.tab.c"
    break;

  case 36: /* afactor: IDF LBRACKET aexpr RBRACKET  */
#line 302 "src/parser/parser.y"
      {
          (yyval.node) = at(create_array_access((yyvsp[-3].str), (yyvsp[-1].node)), (yylsp[-3]).first_line, (yylsp[-3]).first_column);
          free((yyvsp[-3].str));
      }
#line 1695 "build/parser.tab.c"
    break;

  case 37: /* afactor: LPAREN aexpr RPAREN  */
#line 308 "src/parser/parser.y"
      {
          (yyval.node) = (yyvsp[-1].node);
      }
#line 1703 "build/parser.tab.c"
    break;

  case 38: /* aterm: afactor  */
#line 315 "src/parser/parser.y"
      {
          (yyval.node) = (yyvsp[0].node);
      }
#line 1711 "build/parser.tab.c"
    break;

  case 39: /* aterm: aterm MUL afactor  */
#line 320 "src/parser/parser.y"
      {
          (yyval.node) = at(create_operation('*', (yyvsp[-2].node), (yyvsp[0].node)), (yylsp[-1]).first_line, (yylsp[-1]).first_column);
      }
#line 1719 "build/parser.tab.c"
    break;

  case 40: /* aterm: aterm DIV afactor  */
#line 325 "src/parser/parser.y"
      {
          (yyval.node) = at(create_operation('/', (yyvsp[-2].node), (yyvsp[0].node)), (yylsp[-1]).first_line, (yylsp[-1]).first_column);
      }
#line 1727 "build/parser.tab.c"
    break;

  case 41: /* aexpr: aterm  */
#line 332 "src/parser/parser.y"
      {
          (yyval.node) = (yyvsp[0].node);
      }
#line 1735 "build/parser.tab.c"
    break;

  case 42: /* aexpr: aexpr PLUS aterm  */
#line 337 "src/parser/parser.y"
      {
          (yyval.node) = at(create_operation('+', (yyvsp[-2].node), (yyvsp[0].node)), (yylsp[-1]).first_line, (yylsp[-1]).first_column);
      }
#line 1743 "build/parser.tab.c"
    break;

  case 43: /* aexpr: aexpr MINUS aterm  */
#line 342 "src/parser/parser.y"
      {
          (yyval.node) = at(create_operation('-', (yyvsp[-2].node), (yyvsp[0].node)), (yylsp[-1]).first_line, (yylsp[-1]).first_column);
      }
#line 1751 "build/parser.tab.c"
    break;

  case 44: /* acond: aexpr GT aexpr  */
#line 348 "src/parser/parser.y"
                     { (yyval.node) = make_cond(COND_GT, (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-1]).first_line, (yylsp[-1]).first_column); }
#line 1757 "build/parser.tab.c"
    break;

  case 45: /* acond: aexpr LT aexpr  */
#line 349 "src/parser/parser.y"
                     { (yyval.node) = make_cond(COND_LT, (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-1]).first_line, (yylsp[-1]).first_column); }
#line 1763 "build/parser.tab.c"
    break;

  case 46: /* acond: aexpr GE aexpr  */
#line 350 "src/parser/parser.y"
                     { (yyval.node) = make_cond(COND_GE, (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-1]).first_line, (yylsp[-1]).first_column); }
#line 1769 "build/parser.tab.c"
    break;

  case 47: /* acond: aexpr LE aexpr  */
#line 351 "src/parser/parser.y"
                     { (yyval.node) = make_cond(COND_LE, (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-1]).first_line, (yylsp[-1]).first_column); }
#line 1775 "build/parser.tab.c"
    break;

  case 48: /* acond: aexpr EQ aexpr  */
#line 352 "src/parser/parser.y"
                     { (yyval.node) = make_cond(COND_EQ, (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-1]).first_line, (yylsp[-1]).first_column); }
#line 1781 "build/parser.tab.c"
    break;

  case 49: /* acond: aexpr NE aexpr  */
#line 353 "src/parser/parser.y"
                     { (yyval.node) = make_cond(COND_NE, (yyvsp[-2].node), (yyvsp[0].node), (yylsp[-1]).first_line, (yylsp[-1]).first_column); }
#line 1787 "build/parser.tab.c"
    break;


#line 1791 "build/parser.tab.c"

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
  *++yylsp = yyloc;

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

  yyerror_range[1] = yylloc;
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
                      yytoken, &yylval, &yylloc);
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

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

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
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 356 "src/parser/parser.y"

