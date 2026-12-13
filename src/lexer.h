#ifndef _LEXER_H_
#define _LEXER_H_

#include <arena.h>
#include <stringslice.h>
#include <chelpers.h>
#include <ctype.h>

#define T_ERROR_NAME "\033[31mTOKENIZATION-ERROR\033[0m"
#define T_ERROR_GIVEN_TOKENIZER_INVALID() \
  fprintf(stderr, T_ERROR_NAME ": Can't print the tokenizer because an error happend!\n")
#define T_ERROR_NO_INPUT_GIVEN() \
  fprintf(stderr, T_ERROR_NAME ": No input given!\n")
#define T_ERROR_INVALID_CHARACTER(linePos, c)               \
  do                                                        \
  {                                                         \
    PRINT_LINE_POS_ERROR(stderr, linePos, T_ERROR_NAME);    \
    fprintf(stderr, "Invalid character found: '%c'!\n", c); \
  } while (0)

#define L_ERROR_NAME "\033[31mLEXING-ERROR\033[0m"
#define L_ERROR_GIVEN_LEXER_INVALID() \
  fprintf(stderr, L_ERROR_NAME ": Can't print the lexer because an error happend!\n")
#define L_ERROR_INVALID_LITERAL(linePos, tok)                                            \
  do                                                                                     \
  {                                                                                      \
    PRINT_LINE_POS_ERROR(stderr, linePos, L_ERROR_NAME);                                 \
    fprintf(stderr, "'" SS_FMT "' is an invalid literal value!\n", SS_ARG(&tok->value)); \
  } while (0)
#define L_ERROR_INVALID_AMOUNT_OF_COMMAS_IN_NUMBER(linePos, tok)                                         \
  do                                                                                                     \
  {                                                                                                      \
    PRINT_LINE_POS_ERROR(stderr, linePos, L_ERROR_NAME);                                                 \
    fprintf(stderr, "A number can only contain 1 decimal point ('" SS_FMT "')!\n", SS_ARG(&tok->value)); \
  } while (0)
#define L_ERROR_COMMA_AT_END(linePos, tok)                                                             \
  do                                                                                                   \
  {                                                                                                    \
    PRINT_LINE_POS_ERROR(stderr, linePos, L_ERROR_NAME);                                               \
    fprintf(stderr, "The comma in the number was at the end! ('" SS_FMT "')!\n", SS_ARG(&tok->value)); \
  } while (0)

#define COMMENT_LITERAL '#'

typedef enum
{
  OP_ADD,
  OP_SUB,
  OP_MUL,
  OP_DIV,
  OP_POW,

  OP_COUNT,
  OP_INVALID
} e_operator_type;

static_assert(OP_COUNT == 5, "Amount of operator-types have changed");

const char operatorTypeIdentifiers[OP_COUNT] = {
    [OP_ADD] = '+',
    [OP_SUB] = '-',
    [OP_MUL] = '*',
    [OP_DIV] = '/',
    [OP_POW] = '^',
};

// Exponents -> Mult / Divide -> Plus / Minus
typedef enum
{
  // If equality checks should be implemented.
  // BP_EQUALITY_CHECK, // E.g. -> '==', '!='
  BP_LINE,
  BP_POINT,
  BP_EXPONENT,

  BP_COUNT,
} e_precedence;

const e_precedence operatorPrecedence[OP_COUNT] = {
    // If equality checks should be implemented.
    // [OP_IS_EQUAL_TO] = BP_EQUALITY_CHECK,
    // [OP_NOT_EQUAL_TO] = BP_EQUALITY_CHECK,
    [OP_ADD] = BP_LINE,
    [OP_SUB] = BP_LINE,
    [OP_MUL] = BP_POINT,
    [OP_DIV] = BP_POINT,
    [OP_POW] = BP_EXPONENT,
};

const bool operatorRightAssociative[OP_COUNT] = {
    [OP_ADD] = false,
    [OP_SUB] = false,
    [OP_MUL] = false,
    [OP_DIV] = false,
    [OP_POW] = true,
};

typedef struct
{
  e_precedence prec;
  bool rightAssoc;
} operator_info_t;

operator_info_t op_info_by_type(e_operator_type type)
{
  assert(type < OP_COUNT);
  return (operator_info_t){
      .prec = operatorPrecedence[type],
      .rightAssoc = operatorRightAssociative[type],
  };
}

e_precedence next_op_prec_by_type(e_operator_type type)
{
  assert(type < OP_COUNT);
  operator_info_t info = op_info_by_type(type);
  e_precedence prec = info.prec;
  e_precedence nextMinPrec = prec;
  if (!info.rightAssoc)
    nextMinPrec++;
  return nextMinPrec;
}

const char *operatorTypeNames[OP_COUNT] = {
    [OP_ADD] = "plus",
    [OP_SUB] = "minus",
    [OP_MUL] = "multiply",
    [OP_DIV] = "divide",
    [OP_POW] = "power",
};

e_operator_type char_to_operator_type(const char c)
{
  for (size_t i = 0; i < OP_COUNT; ++i)
  {
    if (operatorTypeIdentifiers[i] == c)
      return (e_operator_type)i;
  }

  return OP_INVALID;
}

e_operator_type cstr_to_operator_type(const char *cstr)
{
  if (!cstr || strlen(cstr) != 1)
    return OP_INVALID;

  return char_to_operator_type(cstr[0]);
}

e_operator_type cstr_to_operator_type_ex(const char *cstr, size_t len)
{
  if (!cstr || len != 1)
    return OP_INVALID;

  return char_to_operator_type(cstr[0]);
}

e_operator_type ss_to_operator_type(string_slice_t *name)
{
  if (!name || name->len != 1)
    return OP_INVALID;

  return char_to_operator_type(*name->src);
}

bool c_is_operator(char c)
{
  return char_to_operator_type(c) != OP_INVALID;
}

bool cstr_is_operator(const char *cstr)
{
  return cstr_to_operator_type(cstr) != OP_INVALID;
}

bool cstr_is_operator_ex(const char *cstr, size_t len)
{
  return cstr_to_operator_type_ex(cstr, len) != OP_INVALID;
}

bool ss_is_operator(string_slice_t *ss)
{
  return ss_to_operator_type(ss) != OP_INVALID;
}

// Reference: https://en.wikipedia.org/wiki/List_of_mathematical_constants
typedef enum
{
  MC_PI,
  MC_TAU,
  MC_PHI,
  MC_EULERS_NUMBER,
  MC_EULERS_CONSTANT,
  MC_OMEGA_CONSTANT,
  MC_GAUSS_CONSTANT,

  MC_COUNT,
  MC_INVALID
} e_math_constant_type;

static_assert(MC_COUNT == 7, "Amount of math-constant-types have changed");

const char *mathConstantTypeIdentifiers[MC_COUNT] = {
    [MC_PI] = "PI",              // Pi
    [MC_TAU] = "TAU",            // Tau
    [MC_PHI] = "PHI",            // Phi
    [MC_EULERS_NUMBER] = "EN",   // Euler's number
    [MC_EULERS_CONSTANT] = "EC", // Euler's constant
    [MC_OMEGA_CONSTANT] = "OC",  // Omega constant
    [MC_GAUSS_CONSTANT] = "GC",  // Gauss's constant
};

// A double can store 15 decimal digits.
const double mathConstantTypeValues[MC_COUNT] = {
    [MC_PI] = 3.141592653589793,  // Ratio of a circle's circumference to its diameter.
    [MC_TAU] = 6.283185307179586, // Ratio of a circle's circumference to its radius. Equivalent to 2 PI.
    [MC_PHI] = 1.618033988749894, // The golden ration "(1 + sqrt(5)) / 2"
    [MC_EULERS_NUMBER] = 2.718281828459045,
    [MC_EULERS_CONSTANT] = 0.577215664901532,
    [MC_OMEGA_CONSTANT] = 0.567143290409783,
    [MC_GAUSS_CONSTANT] = 0.834626841674073,
};

const char *mathConstantTypeNames[MC_COUNT] = {
    [MC_PI] = "Pi",
    [MC_TAU] = "Tau",
    [MC_PHI] = "Phi",
    [MC_EULERS_NUMBER] = "Euler's number",
    [MC_EULERS_CONSTANT] = "Euler's constant",
    [MC_OMEGA_CONSTANT] = "Omega constant",
    [MC_GAUSS_CONSTANT] = "Gauss's constant",
};

e_math_constant_type cstr_to_math_constant_ex(const char *cstr, size_t len)
{
  if (!cstr || len == 0)
    return MC_INVALID;

  for (size_t i = 0; i < MC_COUNT; ++i)
    if (strlen(mathConstantTypeIdentifiers[i]) == len &&
        strncmp(cstr, mathConstantTypeIdentifiers[i], len) == 0)
      return (e_math_constant_type)i;

  return MC_INVALID;
}

e_math_constant_type cstr_to_math_constant(const char *cstr)
{
  if (!cstr)
    return MC_INVALID;

  for (size_t i = 0; i < MC_COUNT; ++i)
    if (strlen(cstr) == strlen(mathConstantTypeIdentifiers[i]) &&
        strcmp(cstr, mathConstantTypeIdentifiers[i]) == 0)
      return (e_math_constant_type)i;

  return MC_INVALID;
}

e_math_constant_type ss_to_math_constant(string_slice_t *name)
{
  if (!name || name->len == 0)
    return MC_INVALID;

  for (size_t i = 0; i < MC_COUNT; ++i)
    if (name->len == strlen(mathConstantTypeIdentifiers[i]) &&
        strncmp(name->src, mathConstantTypeIdentifiers[i], name->len) == 0)
      return (e_math_constant_type)i;

  return MC_INVALID;
}

bool cstr_is_math_constant_ex(const char *cstr, size_t len)
{
  return cstr_to_math_constant_ex(cstr, len) != MC_INVALID;
}

bool cstr_is_math_constant(const char *cstr)
{
  return cstr_to_math_constant(cstr) != MC_INVALID;
}

bool ss_is_math_constant(string_slice_t *ss)
{
  return ss_to_math_constant(ss) != MC_INVALID;
}

// TODO:
// - Maybe "ldexp(x, exponent: int)": Returns x multiplied by 2 raised to the power of exponent.
// - Maybe "fmod(a, b)"
// - Maybe "fabs(a)"
// - Maybe implement a ranged integral calculation.
// - Maybe implement a ranged sum function.
// - Maybe implement other ranged functions like min, max and inflection-point
typedef enum
{
  FT_SQRT,
  FT_CBRT,
  FT_HYPOT,
  FT_EXP,
  FT_EXP2,
  FT_EXPM1,
  FT_MIN,
  FT_MAX,
  FT_ROUND,
  FT_FLOOR,
  FT_CEIL,
  FT_LDEXP,

  FT_SIN,
  FT_ASIN,
  FT_SINH,

  FT_COS,
  FT_ACOS,
  FT_COSH,

  FT_TAN,
  FT_ATAN,
  FT_TANH,
  FT_ATAN2,

  FT_LN,
  FT_LOG10,

  FT_COUNT,
  FT_INVALID
} e_function_type;

static_assert(FT_COUNT == 24, "Amount of function-types have changed");

const char *functionTypeIdentifiers[FT_COUNT] = {
    // Other
    [FT_SQRT] = "sqrt",
    [FT_CBRT] = "cbrt",
    [FT_HYPOT] = "hypot",
    [FT_EXP] = "exp",
    [FT_EXP2] = "exp2",
    [FT_EXPM1] = "expm1",
    [FT_MIN] = "min",
    [FT_MAX] = "max",
    [FT_ROUND] = "round",
    [FT_FLOOR] = "floor",
    [FT_CEIL] = "ceil",
    [FT_LDEXP] = "ldexp",
    // Sin
    [FT_SIN] = "sin",
    [FT_ASIN] = "asin",
    [FT_SINH] = "sinh",
    // Cos
    [FT_COS] = "cos",
    [FT_ACOS] = "acos",
    [FT_COSH] = "cosh",
    // Tan
    [FT_TAN] = "tan",
    [FT_ATAN] = "atan",
    [FT_TANH] = "tanh",
    [FT_ATAN2] = "atan2",
    // Log
    [FT_LN] = "ln",
    [FT_LOG10] = "log10",
};

const char *functionTypeNames[FT_COUNT] = {
    // Other
    [FT_SQRT] = "Square-Root",
    [FT_CBRT] = "3rd Square-Root",
    [FT_HYPOT] = "Hypotenuse(x, y)",
    [FT_EXP] = "EN ^ x",
    [FT_EXP2] = "2 ^ x",
    [FT_EXPM1] = "EN ^ x - 1",
    [FT_MIN] = "Minimum",
    [FT_MAX] = "Maximum",
    [FT_ROUND] = "Round",
    [FT_FLOOR] = "Floor",
    [FT_CEIL] = "Ceil",
    [FT_LDEXP] = "x * 2 ^ exponent",
    // Sin
    [FT_SIN] = "Sinus",
    [FT_ASIN] = "Arcus-Sinus",
    [FT_SINH] = "Hyperbolic-Sinus",
    // Cos
    [FT_COS] = "Cosinus",
    [FT_ACOS] = "Arcus-Cosinus",
    [FT_COSH] = "Hyperbolic-Cosinus",
    // Tan
    [FT_TAN] = "Tangents",
    [FT_ATAN] = "Arcus-Tangents",
    [FT_TANH] = "Hyperbolic-Tangents",
    [FT_ATAN2] = "Arcus-Tangent-2",
    // Log
    [FT_LN] = "Natural-Logarithm",
    [FT_LOG10] = "Logarithm",
};

const char *functionTypeDescriptions[FT_COUNT] = {
    // Other
    [FT_SQRT] = "Returns the square root of x.",
    [FT_CBRT] = "Returns the 3rd square root of x.",
    [FT_HYPOT] = "Returns the save hypotenuse of x and y.",
    [FT_EXP] = "Returns the value of EN raised to the x'th power.",
    [FT_EXP2] = "Returns the value of 2 raised to the power of x.",
    [FT_EXPM1] = "Returns EN raised to the power x minus one: EN^x-1. Could have higher accuracy with small values then: exp(x) - 1.",
    [FT_MIN] = "Returns the smallest value of the two.",
    [FT_MAX] = "Returns the highest value of the two.",
    [FT_ROUND] = "Round to nearest, half away from zero.",
    [FT_FLOOR] = "Takes a real number x and returns the greatest integer less than or equal to x.",
    [FT_CEIL] = "Maps a real number x to the smallest integer greater than or equal to x.",
    [FT_LDEXP] = "Returns x multiplied by 2 raised to the power of exponent.",
    // Sin
    [FT_SIN] = "Returns the sine of a radian angle x.",
    [FT_ASIN] = "Returns the arc sine of x in radians.",
    [FT_SINH] = "Returns the hyperbolic sine of x.",
    // Cos
    [FT_COS] = "Returns the cosine of a radian angle x.",
    [FT_ACOS] = "Returns the arc cosine of x in radians.",
    [FT_COSH] = "Returns the hyperbolic cosine of x.",
    // Tan
    [FT_TAN] = "Returns the tangent of a given angle x.",
    [FT_ATAN] = "Returns the arc tangent of x in radians.",
    [FT_TANH] = "Returns the hyperbolic tangent of x.",
    [FT_ATAN2] = "Returns the angle theta from the conversion of rectangular coordinates "
                 "(x, y) to polar coordinates (r, theta).",
    // Log
    [FT_LN] = "Returns the natural logarithm (base-e logarithm) of x.",
    [FT_LOG10] = "Returns the common logarithm (base-10 logarithm) of x.",
};

e_function_type cstr_to_function_type_ex(const char *cstr, size_t len)
{
  if (!cstr || len == 0)
    return FT_INVALID;

  for (size_t i = 0; i < FT_COUNT; ++i)
    if (strlen(functionTypeIdentifiers[i]) == len &&
        strncmp(cstr, functionTypeIdentifiers[i], len) == 0)
      return (e_function_type)i;

  return FT_INVALID;
}

e_function_type cstr_to_function_type(const char *cstr)
{
  if (!cstr)
    return FT_INVALID;

  for (size_t i = 0; i < FT_COUNT; ++i)
    if (strlen(cstr) == strlen(functionTypeIdentifiers[i]) &&
        strcmp(cstr, functionTypeIdentifiers[i]) == 0)
      return (e_function_type)i;

  return FT_INVALID;
}

e_function_type ss_to_function_type(string_slice_t *name)
{
  if (!name || name->len == 0)
    return FT_INVALID;

  for (size_t i = 0; i < FT_COUNT; ++i)
    if (name->len == strlen(functionTypeIdentifiers[i]) &&
        strncmp(name->src, functionTypeIdentifiers[i], name->len) == 0)
      return (e_function_type)i;
  return FT_INVALID;
}

bool cstr_is_function_type_ex(const char *cstr, size_t len)
{
  return cstr_to_function_type_ex(cstr, len) != FT_INVALID;
}

bool cstr_is_function_type(const char *cstr)
{
  return cstr_to_function_type(cstr) != FT_INVALID;
}

bool ss_is_function_type(string_slice_t *ss)
{
  return ss_to_function_type(ss) != FT_INVALID;
}

typedef enum
{
  PT_OPAREN,
  PT_CPAREN,

  PT_COUNT,
  PT_INVALID
} e_paren_type;

static_assert(PT_COUNT == 2, "Amount of paren-types have changed");

const char parenTypeIdentifiers[PT_COUNT] = {
    [PT_OPAREN] = '(',
    [PT_CPAREN] = ')',
};

const char *parenTypeNames[PT_COUNT] = {
    [PT_OPAREN] = "Open",
    [PT_CPAREN] = "Close",
};

e_paren_type char_to_paren_type(const char c)
{
  for (size_t i = 0; i < PT_COUNT; ++i)
  {
    if (parenTypeIdentifiers[i] == c)
      return (e_paren_type)i;
  }

  return PT_INVALID;
}

e_paren_type cstr_to_paren_type_ex(const char *cstr, size_t len)
{
  if (!cstr || len != 1)
    return PT_INVALID;

  return char_to_paren_type(cstr[0]);
}

e_paren_type cstr_to_paren_type(const char *cstr)
{
  if (!cstr || strlen(cstr) != 1)
    return PT_INVALID;

  return char_to_paren_type(cstr[0]);
}

e_paren_type ss_to_paren_type(string_slice_t *name)
{
  if (!name || name->len != 1)
    return PT_INVALID;

  return char_to_paren_type(*name->src);
}

bool c_is_paren(char c)
{
  return char_to_paren_type(c) != PT_INVALID;
}

bool cstr_is_paren_ex(const char *cstr, size_t len)
{
  return cstr_to_paren_type_ex(cstr, len) != PT_INVALID;
}

bool cstr_is_paren(const char *cstr)
{
  return cstr_to_paren_type(cstr) != PT_INVALID;
}

bool ss_is_paren(string_slice_t *ss)
{
  return ss_to_paren_type(ss) != PT_INVALID;
}

// TODO: Rethink! Maybe add later here also !=, <=, >=, <, > or add it to symbols.
typedef enum
{
  CLT_COMMA,
  CLT_EQUALS,

  CLT_COUNT,
  CLT_INVALID
} e_common_literal_type;

static_assert(CLT_COUNT == 2, "Amount of common-literal-types have changed");

const char commonLiteralTypeIdentifiers[CLT_COUNT] = {
    [CLT_COMMA] = ',',
    [CLT_EQUALS] = '=',
};

const char *commonLiteralTypeNames[CLT_COUNT] = {
    [CLT_COMMA] = "Comma",
    [CLT_EQUALS] = "Equals",
};

e_common_literal_type char_to_common_literal_type(const char c)
{
  for (size_t i = 0; i < CLT_COUNT; ++i)
  {
    if (commonLiteralTypeIdentifiers[i] == c)
      return (e_common_literal_type)i;
  }

  return CLT_INVALID;
}

e_common_literal_type cstr_to_common_literal_type_ex(const char *cstr, size_t len)
{
  if (!cstr || len != 1)
    return CLT_INVALID;

  return char_to_common_literal_type(cstr[0]);
}

e_common_literal_type cstr_to_common_literal_type(const char *cstr)
{
  if (!cstr || strlen(cstr) != 1)
    return CLT_INVALID;

  return char_to_common_literal_type(cstr[0]);
}

e_common_literal_type ss_to_common_literal_type(string_slice_t *ss)
{
  if (!ss || ss->len != 1)
    return CLT_INVALID;

  return char_to_common_literal_type(*ss->src);
}

bool c_is_common_literal(char c)
{
  return char_to_common_literal_type(c) != CLT_INVALID;
}

bool cstr_is_common_literal_ex(const char *cstr, size_t len)
{
  return cstr_to_common_literal_type_ex(cstr, len) != CLT_INVALID;
}

bool cstr_is_common_literal(const char *cstr)
{
  return cstr_to_common_literal_type(cstr) != CLT_INVALID;
}

bool ss_is_common_literal(string_slice_t *ss)
{
  return ss_to_common_literal_type(ss) != CLT_INVALID;
}

// Literals are all single character tokens.
bool c_is_literal(char c)
{
  return c_is_operator(c) || c_is_paren(c) || c_is_common_literal(c);
}

typedef enum
{
  IT_NEW_LINE,
  IT_COMMENT,
  IT_NUMBER,
  IT_ID,
  IT_LITERAL,

  IT_COUNT
} e_in_tok_type;

static_assert(IT_COUNT == 5, "Amount of input token types changed");

const char *inputTokenTypeNames[IT_COUNT] = {
    [IT_NEW_LINE] = "New-Line",
    [IT_COMMENT] = "Comment",
    [IT_NUMBER] = "Number",
    [IT_ID] = "Identifier",
    [IT_LITERAL] = "Literal",
};

typedef struct
{
  e_in_tok_type type;
  string_slice_t value;
  line_pos_t pos;
} input_token_t;

bool in_tok_is(input_token_t *token, e_in_tok_type type)
{
  ASSERT_NULL(token);

  return token->type == type;
}

bool in_tok_not(input_token_t *token, e_in_tok_type type)
{
  ASSERT_NULL(token);

  return token->type != type;
}

typedef struct
{
  input_token_t *items;
  size_t capacity;
  size_t count;

  bool isError;
} tokenizer_t;

bool tokenizer_is_valid(tokenizer_t *tokenizer)
{
  assert(tokenizer);

  return !tokenizer->isError;
}

input_token_t *tokenizer_at(tokenizer_t *tokenizer, size_t index)
{
  ASSERT_NULL(tokenizer);
  assert(index < tokenizer->count);

  return &tokenizer->items[index];
}

void tokenizer_append(arena_t *arena, tokenizer_t *tokenizer, const char *value, size_t length, line_pos_t pos, e_in_tok_type type)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(tokenizer);
  ASSERT_NULL(value);

  string_slice_t ss = {0};
  ss_init_ex(&ss, value, length, NULL);

  input_token_t token = {
      .type = type,
      .pos = pos,
      .value = ss,
  };

  arena_da_append(arena, tokenizer, token);
}

bool next_new_line(arena_t *arena, string_slice_t *ss, tokenizer_t *tokenizer);
bool next_comment(arena_t *arena, string_slice_t *ss, tokenizer_t *tokenizer);
bool next_number(arena_t *arena, string_slice_t *ss, tokenizer_t *tokenizer);
bool next_identifier(arena_t *arena, string_slice_t *ss, tokenizer_t *tokenizer);
bool next_literal(arena_t *arena, string_slice_t *ss, tokenizer_t *tokenizer);

void tokenizer_execute_base(arena_t *arena, tokenizer_t *tokenizer, string_slice_t *ss);
tokenizer_t tokenizer_execute_ss(arena_t *arena, string_slice_t *ss);
tokenizer_t tokenizer_execute_cstr(arena_t *arena, const char *input);
void tokenizer_print(tokenizer_t *tokenizer);

bool next_new_line(arena_t *arena, string_slice_t *ss, tokenizer_t *tokenizer)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(ss);
  ASSERT_NULL(tokenizer);
  assert(ss_in_range(ss));

  bool isNL = ss_is_new_line(ss);

  if (isNL)
  {
    tokenizer_append(arena, tokenizer, ss_get_current_ptr(ss), 1, ss_current_line_pos(ss), IT_NEW_LINE);
    ss_seek(ss);
  }

  return isNL;
}

// Used for skipping comments
bool next_comment(arena_t *arena, string_slice_t *ss, tokenizer_t *tokenizer)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(ss);
  ASSERT_NULL(tokenizer);
  assert(ss_in_range(ss));

  if (!tokenizer_is_valid(tokenizer))
    return false;

  if (ss_current_not(ss, COMMENT_LITERAL))
    return false;

  line_pos_t commendStartPos = ss_current_line_pos(ss);

  ss_seek(ss);

  // Seek spaces at the start. ("        This is a test    " -> "This is a test    ")
  ss_seek_spaces_ex(ss, false);

  // Comment was empty, ignore it. Used to avoid out of bounds assertions.
  if (!ss_in_range(ss))
    return true;

  // First non space character after the comment start literal
  const char *startPtr = ss_get_current_ptr(ss);
  size_t startCursor = ss_current_cursor(ss);

  while (ss_in_range(ss) && !ss_is_new_line(ss) && isascii(ss_get_current(ss)))
    ss_seek(ss);

  // If the comment contains non-ascii characters, we will not tokenize it.
  if (ss_in_range(ss) && !isascii(ss_get_current(ss)))
    return false;

  size_t length = ss_current_cursor(ss) - startCursor;
  if (length == 0) // If the comment was empty, ignore it and skip to the next token.
    return true;

  size_t endPos = ss_peek_back_to_first_non_space_char(ss);
  length = endPos - startCursor + 1;

  tokenizer_append(arena, tokenizer, startPtr, length, commendStartPos, IT_COMMENT);

  return true;
}

bool next_number(arena_t *arena, string_slice_t *ss, tokenizer_t *tokenizer)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(ss);
  ASSERT_NULL(tokenizer);
  assert(ss_in_range(ss));

  if (!tokenizer_is_valid(tokenizer))
    return false;

  line_pos_t numberStartPos = ss_current_line_pos(ss);
  const char *startPtr = ss_get_current_ptr(ss);

  while (ss_in_range(ss))
  {
    char current = ss_get_current(ss);

    if (!isascii(current) || !isgraph(current) || (!isdigit(current) && current != DECIMAL_SEPERATOR_CHARACTER))
      break;

    ss_seek(ss);
  }

  size_t length = ss_current_cursor(ss) - numberStartPos.cursor;
  if (length == 0)
    return false;

  tokenizer_append(arena, tokenizer, startPtr, length, numberStartPos, IT_NUMBER);

  return true;
}

// Tokenizes a collection of characters into an identifier which are not whitespace or literals.
bool next_identifier(arena_t *arena, string_slice_t *ss, tokenizer_t *tokenizer)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(ss);
  ASSERT_NULL(tokenizer);
  assert(ss_in_range(ss));

  if (!tokenizer_is_valid(tokenizer))
    return false;

  line_pos_t idStartPos = ss_current_line_pos(ss);
  const char *currentPtr = ss_get_current_ptr(ss);
  bool seeked = false;

  while (ss_in_range(ss))
  {
    char current = ss_get_current(ss);

    // Identifiers can only start with a letter, but can contain numbers after the first character.
    if (!isascii(current) || !isgraph(current) || !isalpha(current))
    {
      if (seeked && (isdigit(current) || current == '_'))
      {
      }
      else
        break;
    }

    ss_seek(ss);
    seeked = true;
  }

  size_t length = ss_current_cursor(ss) - idStartPos.cursor;
  if (length == 0)
    return false;

  tokenizer_append(arena, tokenizer, currentPtr, length, idStartPos, IT_ID);

  return true;
}

// Tokenizes a single character literal if valid.
bool next_literal(arena_t *arena, string_slice_t *ss, tokenizer_t *tokenizer)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(ss);
  ASSERT_NULL(tokenizer);
  assert(ss_in_range(ss));

  if (!tokenizer_is_valid(tokenizer))
    return false;

  char current = ss_get_current(ss);

  bool isLiteral = isascii(current) && isgraph(current) && ispunct(current) && !isalpha(current) && !isdigit(current);

  if (isLiteral)
  {
    tokenizer_append(arena, tokenizer, ss_get_current_ptr(ss), 1, ss_current_line_pos(ss), IT_LITERAL);
    ss_seek(ss);
  }

  return isLiteral;
}

void tokenizer_execute_base(arena_t *arena, tokenizer_t *tokenizer, string_slice_t *ss)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(tokenizer);
  ASSERT_NULL(ss);

  if (!ss_valid(ss))
  {
    T_ERROR_NO_INPUT_GIVEN();
    tokenizer->isError = true;
    return;
  }

  while (ss_in_range(ss))
  {
    // Filters excessive new-line's (only one new-line in a row)
    ss_seek_extra_new_lines(ss);

    if (!ss_in_range(ss))
      break;

    if (next_comment(arena, ss, tokenizer) ||
        next_new_line(arena, ss, tokenizer) ||
        next_identifier(arena, ss, tokenizer) ||
        next_number(arena, ss, tokenizer) ||
        next_literal(arena, ss, tokenizer))
      continue;

    assert(ss_in_range(ss));

    // Error
    T_ERROR_INVALID_CHARACTER(ss_current_line_pos(ss), ss_get_current(ss));
    tokenizer->isError = true;
    break;
  }
}

tokenizer_t tokenizer_execute_ss(arena_t *arena, string_slice_t *ss)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(ss);

  tokenizer_t tokenizer = {0};

  tokenizer_execute_base(arena, &tokenizer, ss);

  return tokenizer;
}

tokenizer_t tokenizer_execute_cstr(arena_t *arena, const char *input)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(input);

  tokenizer_t tokenizer = {0};

  string_slice_t ss = {0};
  ss_init(&ss, input, NULL);

  tokenizer_execute_base(arena, &tokenizer, &ss);

  return tokenizer;
}

void tokenizer_print(tokenizer_t *tokenizer)
{
  ASSERT_NULL(tokenizer);

  if (!tokenizer_is_valid(tokenizer))
  {
    T_ERROR_GIVEN_TOKENIZER_INVALID();
    return;
  }

  if (tokenizer->count == 0)
  {
    printf("No tokens found!\n");
    return;
  }

  printf("Printing tokenenized input (%zu tokens):\n", tokenizer->count);

  for (size_t i = 0; i < tokenizer->count; ++i)
  {
    input_token_t *currTok = tokenizer_at(tokenizer, i);

    switch (currTok->type)
    {
    case IT_NEW_LINE:
    {
      printf("%s", inputTokenTypeNames[currTok->type]);
    }
    break;
    case IT_COMMENT:
    case IT_NUMBER:
    case IT_ID:
    case IT_LITERAL:
    {
      printf("%s('" SS_FMT "'), len=%zu", inputTokenTypeNames[currTok->type], SS_ARG(&currTok->value), currTok->value.len);
    }
    break;
    case IT_COUNT:
    default:
      UNREACHABLE("Invalid input-token-type!");
    }

    printf("\n");
  }
}

typedef enum
{
  // Only numbers like '109', '53.23531'
  TT_NUMBER,
  // All operators like '+', '-', ...
  TT_OPERATOR,
  // All paren types
  TT_PAREN,
  // Here are all not connected literals like ',' or '='
  TT_LITERAL,
  // All for example variable names.
  TT_SYMBOL,
  // End of current line
  TT_EOL,
  // End of file
  TT_EOF,

  TT_COUNT
} e_token_type;

static_assert(TT_COUNT == 7, "Amount of token-types have changed");

const char *tokenTypeNames[TT_COUNT] = {
    [TT_NUMBER] = "Number",
    [TT_OPERATOR] = "Operator",
    [TT_PAREN] = "Parenthesis",
    [TT_LITERAL] = "Literal",
    [TT_SYMBOL] = "Symbol",
    [TT_EOL] = "EndOfLine",
    [TT_EOF] = "EndOfFile",
};

typedef enum
{
  NVT_LONG,
  NVT_DOUBLE,

  NVT_COUNT
} e_number_value_type;

static_assert(NVT_COUNT == 2, "Amount of number-values-types have changed!");

const char *numberValueTypeNames[NVT_COUNT] = {
    [NVT_LONG] = "LONG",
    [NVT_DOUBLE] = "DOUBLE",
};

// TODO: Maybe change to big number!
typedef union
{
  long longNumber;
  double doubleNumber;
} u_number_value_as;

typedef struct
{
  e_number_value_type type;
  u_number_value_as as;
} number_value_t;

typedef union
{
  // TODO: Maybe change to big number type!
  // double number;
  number_value_t number;
  e_operator_type op;
  e_paren_type paren;
  e_common_literal_type literal;
  string_slice_t symbol;
} u_token_as;

typedef struct
{
  e_token_type type;
  line_pos_t pos;
  u_token_as as;
  string_view_t in;
} token_t;

typedef struct
{
  token_t *items;
  size_t capacity;
  size_t count;
  size_t pos;
  bool isError;
} lexer_t;

typedef bool (*lex_comparator_func)(lexer_t *lexer, token_t *current, size_t pos);

void lexer_append(arena_t *arena, lexer_t *lexer, token_t token)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);

  arena_da_append(arena, lexer, token);
}

token_t base_token(e_token_type type, line_pos_t pos, input_token_t *currTok)
{
  string_view_t view = currTok != NULL ? string_view_new(ss_get_current_ptr(&currTok->value), currTok->value.len) : string_view_new(NULL, 0);

  return (token_t){
      .type = type,
      .pos = pos,
      .in = view,
  };
}

token_t token_number_long(long value, input_token_t *currTok)
{
  ASSERT_NULL(currTok);
  token_t token = base_token(TT_NUMBER, currTok->pos, currTok);
  token.as.number.type = NVT_LONG;
  token.as.number.as.longNumber = value;
  return token;
}

token_t token_number_double(double value, input_token_t *currTok)
{
  ASSERT_NULL(currTok);
  token_t token = base_token(TT_NUMBER, currTok->pos, currTok);
  token.as.number.type = NVT_DOUBLE;
  token.as.number.as.doubleNumber = value;
  return token;
}

token_t token_operator(e_operator_type value, input_token_t *currTok)
{
  ASSERT_NULL(currTok);
  token_t token = base_token(TT_OPERATOR, currTok->pos, currTok);
  token.as.op = value;
  return token;
}

token_t token_paren(e_paren_type value, input_token_t *currTok)
{
  ASSERT_NULL(currTok);
  token_t token = base_token(TT_PAREN, currTok->pos, currTok);
  token.as.paren = value;
  return token;
}

token_t token_literal(e_common_literal_type value, input_token_t *currTok)
{
  ASSERT_NULL(currTok);
  token_t token = base_token(TT_LITERAL, currTok->pos, currTok);
  token.as.literal = value;
  return token;
}

token_t token_symbol(string_slice_t value, input_token_t *currTok)
{
  ASSERT_NULL(currTok);
  token_t token = base_token(TT_SYMBOL, currTok->pos, currTok);
  token.as.symbol = value;
  return token;
}

token_t token_eol(input_token_t *currTok)
{
  ASSERT_NULL(currTok);
  return base_token(TT_EOL, currTok->pos, currTok);
}

token_t token_eof(line_pos_t pos)
{
  return base_token(TT_EOF, pos, NULL);
}

// Token checks

bool tok_is(token_t *token, e_token_type type)
{
  return token->type == type;
}

bool tok_not(token_t *token, e_token_type type)
{
  return token->type != type;
}

bool tok_is_eol(token_t *token)
{
  return tok_is(token, TT_EOL);
}

bool tok_is_eof(token_t *token)
{
  return tok_is(token, TT_EOF);
}

bool tok_is_end(token_t *token)
{
  return tok_is_eol(token) || tok_is_eof(token);
}

bool tok_is_specific_operator(token_t *token, e_operator_type type)
{
  return tok_is(token, TT_OPERATOR) && token->as.op == type;
}

bool tok_not_specific_operator(token_t *token, e_operator_type type)
{
  return tok_not(token, TT_OPERATOR) || token->as.op != type;
}

bool tok_is_number_prefix_operator(token_t *token)
{
  return tok_is(token, TT_OPERATOR) && (token->as.op == OP_ADD || token->as.op == OP_SUB);
}

bool tok_is_specific_paren(token_t *token, e_paren_type type)
{
  return tok_is(token, TT_PAREN) && token->as.paren == type;
}

bool tok_not_specific_paren(token_t *token, e_paren_type type)
{
  return tok_not(token, TT_PAREN) || token->as.paren != type;
}

bool tok_is_specific_literal(token_t *token, e_common_literal_type type)
{
  return tok_is(token, TT_LITERAL) && token->as.literal == type;
}

bool tok_not_specific_literal(token_t *token, e_common_literal_type type)
{
  return tok_not(token, TT_LITERAL) || token->as.literal != type;
}

bool tok_is_math_constant(token_t *token)
{
  return tok_is(token, TT_SYMBOL) && ss_is_math_constant(&token->as.symbol);
}

bool tok_is_function_type(token_t *token)
{
  return tok_is(token, TT_SYMBOL) && ss_is_function_type(&token->as.symbol);
}

// Lexer checks

bool lex_in_range(lexer_t *lexer, size_t pos)
{
  assert(lexer);
  return pos < lexer->count;
}

bool lex_next_in_range(lexer_t *lexer, size_t pos)
{
  assert(lexer);
  return (pos + 1) < lexer->count;
}

bool lex_is_error(lexer_t *lexer)
{
  assert(lexer);
  return lexer->isError || lexer->count == 0;
}

bool lex_is_valid(lexer_t *lexer)
{
  assert(lexer);
  return !lexer->isError && lexer->count > 0 && lex_in_range(lexer, lexer->pos);
}

token_t *lex_at(lexer_t *lexer, size_t pos)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  assert(lex_in_range(lexer, pos));
  return &lexer->items[pos];
}

token_t *lex_current(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return lex_at(lexer, lexer->pos);
}

// Returns the current index in the list.
size_t lex_current_pos(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return lexer->pos;
}

line_pos_t lex_current_line_pos(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return lex_current(lexer)->pos;
}

line_pos_t lex_last_line_pos(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  size_t pos = lex_current_pos(lexer);
  return (pos == 0 ? lex_at(lexer, pos) : lex_at(lexer, pos - 1))->pos;
}

// Returns the cursor of the current token from the input.
size_t lex_current_cursor(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return lex_current(lexer)->pos.cursor;
}

size_t lex_last_cursor(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  size_t pos = lex_current_pos(lexer);
  return pos == 0 ? 0 : lex_at(lexer, pos - 1)->pos.cursor;
}

void lex_pos_to(lexer_t *lexer, size_t pos)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  assert(lex_in_range(lexer, pos));
  lexer->pos = pos;
}

bool lex_at_start(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return lexer->pos == 0;
}

bool lex_at_eol(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_is_eol(lex_current(lexer));
}

bool lex_at_eof(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_is_eof(lex_current(lexer));
}

bool lex_at_end(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_is_end(lex_current(lexer));
}

bool lex_at_start_of_line(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return lex_at_start(lexer) || tok_is_eol(lex_at(lexer, lexer->pos - 1));
}

bool lex_can_peek_ex(lexer_t *lexer, size_t count)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return lex_in_range(lexer, lexer->pos + count);
}

bool lex_can_peek(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return lex_next_in_range(lexer, lexer->pos);
}

token_t *lex_peek_ex(lexer_t *lexer, size_t count)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  assert(lex_in_range(lexer, lexer->pos + count));
  return &lexer->items[lexer->pos + count];
}

token_t *lex_peek(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_next_in_range(lexer, lexer->pos));
  return &lexer->items[lexer->pos + 1];
}

token_t *lex_seek_ex(lexer_t *lexer, size_t count)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  assert(lex_in_range(lexer, lexer->pos + count));
  lexer->pos += count;
  return lex_at(lexer, lexer->pos);
}

token_t *lex_seek(lexer_t *lexer)
{
  assert(lexer);
  assert((lexer->pos + 1) < lexer->count);
  ++lexer->pos;
  return lex_at(lexer, lexer->pos);
}

// Seeks till eof or the comparator with the return value 'true'.
void lex_seek_till_or_eof(lexer_t *lexer, lex_comparator_func comparator)
{
  while (!lex_at_eof(lexer) && !comparator(lexer, lex_current(lexer), lex_current_pos(lexer)))
    lex_seek(lexer);
}

// Seeks till eol or eof or the comparator with the return value 'true'.
void lex_seek_till_or_end(lexer_t *lexer, lex_comparator_func comparator)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  while (!lex_at_end(lexer) && !comparator(lexer, lex_current(lexer), lex_current_pos(lexer)))
    lex_seek(lexer);
}

// Seeks till eol or eof.
void lex_seek_till_end(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  while (!lex_at_end(lexer))
    lex_seek(lexer);
}

token_t *lex_revert_seek(lexer_t *lexer)
{
  assert(lexer);
  assert(lexer->pos > 0);
  --lexer->pos;
  return lex_at(lexer, lexer->pos);
}

void lex_reset_pos(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  lex_pos_to(lexer, 0);
}

void lex_reset_to_start_of_line(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  while (!lex_at_start_of_line(lexer))
    lexer->pos--;
}

bool lex_contains_in_current_line(lexer_t *lexer, lex_comparator_func comparator)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  size_t currPos = lexer->pos;
  lex_reset_to_start_of_line(lexer);
  lex_seek_till_or_end(lexer, comparator);
  bool res = !lex_at_end(lexer);
  lex_pos_to(lexer, currPos);
  return res;
}

bool lex_current_is(lexer_t *lexer, e_token_type tt)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_is(lex_current(lexer), tt);
}

bool lex_current_not(lexer_t *lexer, e_token_type tt)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_not(lex_current(lexer), tt);
}

bool lex_current_is_specific_operator(lexer_t *lexer, e_operator_type ot)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_is_specific_operator(lex_current(lexer), ot);
}

bool lex_current_not_specific_operator(lexer_t *lexer, e_operator_type ot)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_not_specific_operator(lex_current(lexer), ot);
}

bool lex_current_is_number_prefix_operator(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_is_number_prefix_operator(lex_current(lexer));
}

bool lex_current_is_specific_paren(lexer_t *lexer, e_paren_type pt)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_is_specific_paren(lex_current(lexer), pt);
}

bool lex_current_not_specific_paren(lexer_t *lexer, e_paren_type pt)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  token_t *tok = lex_current(lexer);
  return tok_not_specific_paren(tok, pt);
}

bool lex_current_is_specific_literal(lexer_t *lexer, e_common_literal_type lt)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_is_specific_literal(lex_current(lexer), lt);
}

bool lex_current_not_specific_literal(lexer_t *lexer, e_common_literal_type lt)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_not_specific_literal(lex_current(lexer), lt);
}

bool lex_current_is_math_constant(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_is_math_constant(lex_current(lexer));
}

bool lex_current_is_function_type(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_is_function_type(lex_current(lexer));
}

lexer_t lexer_execute(arena_t *arena, tokenizer_t *tokenizer)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(tokenizer);

  lexer_t lexer = {0};

  if (!tokenizer_is_valid(tokenizer))
  {
    lexer.isError = true;
    return lexer;
  }

  input_token_t *currentToken = NULL;
  input_token_t *lastToken = NULL;

  for (size_t i = 0; i < tokenizer->count; ++i)
  {
    currentToken = tokenizer_at(tokenizer, i);

    switch (currentToken->type)
    {
    case IT_NEW_LINE:
    {
      // Filter escessive new-lines out.
      if (i < tokenizer->count - 1 && lastToken && in_tok_not(lastToken, IT_NEW_LINE))
        lexer_append(arena, &lexer, token_eol(currentToken));
    }
    break;
    case IT_COMMENT:
    {
      // Ignore comments for now. This won't set the last token
      continue;
    }
    case IT_LITERAL:
    {
      if (ss_is_operator(&currentToken->value))
      {
        e_operator_type op = ss_to_operator_type(&currentToken->value);
        if (op == OP_INVALID)
          UNREACHABLE("Invalid operator-type!");

        lexer_append(arena, &lexer, token_operator(op, currentToken));
      }
      else if (ss_is_paren(&currentToken->value))
      {
        e_paren_type pt = ss_to_paren_type(&currentToken->value);
        if (pt == PT_INVALID)
          UNREACHABLE("Invalid paren-type!");

        lexer_append(arena, &lexer, token_paren(pt, currentToken));
      }
      else if (ss_is_common_literal(&currentToken->value))
      {
        e_common_literal_type clt = ss_to_common_literal_type(&currentToken->value);
        if (clt == CLT_INVALID)
          UNREACHABLE("Invalid common-literal-type!");

        lexer_append(arena, &lexer, token_literal(clt, currentToken));
      }
      else
      {
        L_ERROR_INVALID_LITERAL(currentToken->pos, currentToken);
        lexer.isError = true;
      }
    }
    break;
    case IT_ID:
    {
      // Just a symbol like variable-names, math-constants, function-names, ...
      lexer_append(arena, &lexer, token_symbol(currentToken->value, currentToken));
    }
    break;
    case IT_NUMBER:
    {
      number_res_t numRes = cstr_to_number_ex(ss_get_current_ptr(&currentToken->value), currentToken->value.len, false);

      line_pos_t errPos = add_cursor_to_line_pos(currentToken->pos, numRes.cursor);

      switch (numRes.errorCode)
      {
      case NCR_VALID:
      {
        // Number found.
        switch (numRes.type)
        {
        case NRT_NOT_DECIMAL:
          lexer_append(arena, &lexer, token_number_long(numRes.as.nonDecimalResult, currentToken));
          break;
        case NRT_DECIMAL:
          lexer_append(arena, &lexer, token_number_double(numRes.as.decimalResult, currentToken));
          break;
        case NRT_COUNT:
        default:
          UNREACHABLE("Invalid number-res-type!");
        }
      }
      break;
      case NCR_TOO_MANY_COMMAS:
      {
        L_ERROR_INVALID_AMOUNT_OF_COMMAS_IN_NUMBER(errPos, currentToken);
        lexer.isError = true;
      }
      break;
      case NCR_COMMA_AT_END:
      {
        L_ERROR_COMMA_AT_END(errPos, currentToken);
        lexer.isError = true;
      }
      break;
      case NCR_NOT_A_NUMBER:
        UNREACHABLE("Invalid number!");
      case NCR_NULL_OR_EMPTY:
        UNREACHABLE("Number-Token was NULL!");
      case NCR_COUNT:
      default:
        UNREACHABLE("Invalid num-res-error-code!");
      }
    }
    break;
    case IT_COUNT:
    default:
      UNREACHABLE("Invalid in-tok-type!");
    }

    lastToken = currentToken;
  }

  // Add the eof token at the end. If the tokenizer is empty, it will be the only token.
  line_pos_t eofPos = {0};
  if (currentToken)
    eofPos = line_pos_next(&currentToken->pos);

  lexer_append(arena, &lexer, token_eof(eofPos));

  return lexer;
}

void lexer_print(lexer_t *lexer)
{
  ASSERT_NULL(lexer);

  if (lex_is_error(lexer))
  {
    L_ERROR_GIVEN_LEXER_INVALID();
    return;
  }

  if (lexer->count == 0)
  {
    printf("No lexed tokens found!\n");
    return;
  }

  printf("Printing lexed tokens (%zu tokens):\n", lexer->count);

  for (size_t i = 0; i < lexer->count; ++i)
  {
    token_t *token = lex_at(lexer, i);

    printf("%s", tokenTypeNames[token->type]);
    switch (token->type)
    {
    case TT_NUMBER:
    {
      switch (token->as.number.type)
      {
      case NVT_LONG:
        printf("(" LONG_PRINT_FORMAT ", %s)", token->as.number.as.longNumber, numberValueTypeNames[token->as.number.type]);
        break;
      case NVT_DOUBLE:
        printf("(" DOUBLE_PRINT_FORMAT ", %s)", token->as.number.as.doubleNumber, numberValueTypeNames[token->as.number.type]);
        break;
      case NVT_COUNT:
      default:
        UNREACHABLE("Invalid number-value-type!");
      }
    }
    break;
    case TT_OPERATOR:
      printf("(%s): precedence: %d, right-associative: %s", operatorTypeNames[token->as.op], operatorPrecedence[token->as.op], bool_cstr(operatorRightAssociative[token->as.op]));
      break;
    case TT_PAREN:
      printf("(%s)", parenTypeNames[token->as.paren]);
      break;
    case TT_LITERAL:
      printf("(%s)", commonLiteralTypeNames[token->as.literal]);
      break;
    case TT_SYMBOL:
      printf("('" SS_FMT "')", SS_ARG(&token->as.symbol));
      if (ss_is_math_constant(&token->as.symbol))
      {
        e_math_constant_type mc = ss_to_math_constant(&token->as.symbol);
        printf(": Math-Constant(" DOUBLE_PRINT_FORMAT ", %s)", mathConstantTypeValues[mc], mathConstantTypeNames[mc]);
      }
      else if (ss_is_function_type(&token->as.symbol))
      {
        e_function_type ft = ss_to_function_type(&token->as.symbol);
        printf(": Function(%s)", functionTypeNames[ft]);
      }
      break;
    case TT_EOL:
    case TT_EOF:
      break;
    case TT_COUNT:
    default:
      UNREACHABLE("Invalid token-type!");
      break;
    }

    printf("\n");
  }
}

#endif // _LEXER_H_
