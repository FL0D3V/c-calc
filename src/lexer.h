#ifndef _LEXER_H_
#define _LEXER_H_

#include <arena_string.h>
#include "tokenizer.h"

#define L_ERROR_NAME "\033[31mLEXING-ERROR\033[0m"
#define L_ERROR(message) PRINT_ERROR(L_ERROR_NAME, message)
#define L_ERROR_SS(linePos, message, ss) PRINT_LINE_ERROR_SS(L_ERROR_NAME, linePos, message, ss)

#define INTEGER_PRINT_FORMAT "%ld"
#define FLOAT_PRINT_FORMAT "%.015Lf"

typedef enum
{
  // NUMBER OPERATORS
  OP_ADD, // +
  OP_SUB, // -
  OP_MUL, // *
  OP_DIV, // /
  OP_MOD, // % -> remainder / modulo
  OP_POW, // ^
  // BOOLEAN NUMBER OPERATORS
  OP_SMALLER_THAN,           // <
  OP_BIGGER_THAN,            // >
  OP_EQUALS_EQUALS,          // ==
  OP_NOT_EQUALS,             // !=
  OP_SMALLER_THAN_OR_EQUALS, // <=
  OP_BIGGER_THAN_OR_EQUALS,  // >=
  // BOOLEAN CHECK OPERATORS
  OP_AND_AND, // &&
  OP_OR_OR,   // ||
  // BITWISE OPERATORS
  OP_BIT_AND,         // &
  OP_BIT_OR,          // |
  OP_BIT_XOR,         // ^^
  OP_BIT_LEFT_SHIFT,  // <<
  OP_BIT_RIGHT_SHIFT, // >>
  // OTHER OPERATORS
  OP_RANGE,   // ..
  OP_TERNARY, // ?

  OP_COUNT,
  OP_INVALID
} e_operator_type;

static_assert(OP_COUNT == 21, "Amount of operator-types have changed");

const char *operatorTypeIdentifiers[OP_COUNT] = {
    // NUMBER OPERATORS
    [OP_ADD] = "+",
    [OP_SUB] = "-",
    [OP_MUL] = "*",
    [OP_DIV] = "/",
    [OP_MOD] = "%",
    [OP_POW] = "^",
    // BOOLEAN NUMBER OPERATORS
    [OP_SMALLER_THAN] = "<",
    [OP_BIGGER_THAN] = ">",
    [OP_EQUALS_EQUALS] = "==",
    [OP_NOT_EQUALS] = "!=",
    [OP_SMALLER_THAN_OR_EQUALS] = "<=",
    [OP_BIGGER_THAN_OR_EQUALS] = ">=",
    // BOOLEAN CHECK OPERATORS
    [OP_AND_AND] = "&&",
    [OP_OR_OR] = "||",
    // BITWISE OPERATORS
    [OP_BIT_AND] = "&",
    [OP_BIT_XOR] = "^^",
    [OP_BIT_OR] = "|",
    [OP_BIT_LEFT_SHIFT] = "<<",
    [OP_BIT_RIGHT_SHIFT] = ">>",
    // OTHER OPERATORS
    [OP_RANGE] = "..",
    [OP_TERNARY] = "?",
};

// Exponents -> Mult / Divide -> Plus / Minus -> Boolean
typedef enum
{
  BP_TERNARY,                     // '?'
  BP_BOOLEAN_OR_OR,               // '||'
  BP_BOOLEAN_AND_AND,             // '&&'
  BP_BIT_OR,                      // '|'
  BP_BIT_XOR,                     // '^^'
  BP_BIT_AND,                     // '&'
  BP_BOOLEAN_IS_EQUALS,           // '==', '!=',
  BP_BOOLEAN_SMALLER_BIGGER_THAN, // '<', '>', '<=', '>='
  BP_SHIFT,                       // <<, >>
  BP_RANGE,                       // ..
  BP_LINE,                        // '+', '-'
  BP_POINT,                       // '*', '/', '%'
  BP_UNARY,                       // '+', '-', '!', "~"
  BP_EXPONENT,                    // '^'

  BP_COUNT,
} e_precedence;

const e_precedence operatorPrecedence[OP_COUNT] = {
    [OP_TERNARY] = BP_TERNARY,
    [OP_OR_OR] = BP_BOOLEAN_OR_OR,
    [OP_AND_AND] = BP_BOOLEAN_AND_AND,
    [OP_BIT_OR] = BP_BIT_OR,
    [OP_BIT_XOR] = BP_BIT_XOR,
    [OP_BIT_AND] = BP_BIT_AND,
    [OP_EQUALS_EQUALS] = BP_BOOLEAN_IS_EQUALS,
    [OP_NOT_EQUALS] = BP_BOOLEAN_IS_EQUALS,
    [OP_SMALLER_THAN] = BP_BOOLEAN_SMALLER_BIGGER_THAN,
    [OP_BIGGER_THAN] = BP_BOOLEAN_SMALLER_BIGGER_THAN,
    [OP_SMALLER_THAN_OR_EQUALS] = BP_BOOLEAN_SMALLER_BIGGER_THAN,
    [OP_BIGGER_THAN_OR_EQUALS] = BP_BOOLEAN_SMALLER_BIGGER_THAN,
    [OP_BIT_LEFT_SHIFT] = BP_SHIFT,
    [OP_BIT_RIGHT_SHIFT] = BP_SHIFT,
    [OP_RANGE] = BP_RANGE,
    [OP_ADD] = BP_LINE,
    [OP_SUB] = BP_LINE,
    [OP_MUL] = BP_POINT,
    [OP_DIV] = BP_POINT,
    [OP_MOD] = BP_POINT,
    [OP_POW] = BP_EXPONENT,
};

const bool operatorRightAssociative[OP_COUNT] = {
    // NUMBER OPERATORS
    [OP_ADD] = false,
    [OP_SUB] = false,
    [OP_MUL] = false,
    [OP_DIV] = false,
    [OP_MOD] = false,
    [OP_POW] = true,
    // BOOLEAN NUMBER OPERATORS
    [OP_SMALLER_THAN] = false,
    [OP_BIGGER_THAN] = false,
    [OP_EQUALS_EQUALS] = false,
    [OP_NOT_EQUALS] = false,
    [OP_SMALLER_THAN_OR_EQUALS] = false,
    [OP_BIGGER_THAN_OR_EQUALS] = false,
    // BOOLEAN CHECK OPERATORS
    [OP_AND_AND] = false,
    [OP_OR_OR] = false,
    // BITWISE OPERATORS
    [OP_BIT_AND] = false,
    [OP_BIT_XOR] = false,
    [OP_BIT_OR] = false,
    [OP_BIT_LEFT_SHIFT] = false,
    [OP_BIT_RIGHT_SHIFT] = false,
    // OTHER OPERATORS
    [OP_RANGE] = false,
    [OP_TERNARY] = true,
};

const char *operatorTypeNames[OP_COUNT] = {
    // NUMBER OPERATORS
    [OP_ADD] = "plus",
    [OP_SUB] = "minus",
    [OP_MUL] = "multiply",
    [OP_DIV] = "divide",
    [OP_MOD] = "modulo",
    [OP_POW] = "power",
    // BOOLEAN NUMBER OPERATORS
    [OP_SMALLER_THAN] = "smaller-than",
    [OP_BIGGER_THAN] = "bigger-than",
    [OP_EQUALS_EQUALS] = "equals-equals",
    [OP_NOT_EQUALS] = "not-equals",
    [OP_SMALLER_THAN_OR_EQUALS] = "smaller-than-or-equals",
    [OP_BIGGER_THAN_OR_EQUALS] = "bigger-than-or-equals",
    // BOOLEAN CHECK OPERATORS
    [OP_AND_AND] = "and-and",
    [OP_OR_OR] = "or-or",
    // BITWISE OPERATORS
    [OP_BIT_AND] = "bit-and",
    [OP_BIT_XOR] = "bit-xor",
    [OP_BIT_OR] = "bit-or",
    [OP_BIT_LEFT_SHIFT] = "bit-left-shift",
    [OP_BIT_RIGHT_SHIFT] = "bit-right-shift",
    // OTHER OPERATORS
    [OP_RANGE] = "list-range",
    [OP_TERNARY] = "ternary-statement",
};

e_operator_type cstr_to_operator_type_ex(const char *cstr, size_t len)
{
  if (!cstr || len == 0)
    return OP_INVALID;

  for (size_t i = 0; i < OP_COUNT; ++i)
    if (strlen(operatorTypeIdentifiers[i]) == len &&
        strncmp(cstr, operatorTypeIdentifiers[i], len) == 0)
      return (e_operator_type)i;

  return OP_INVALID;
}

e_operator_type cstr_to_operator_type(const char *cstr)
{
  if (!cstr)
    return OP_INVALID;

  for (size_t i = 0; i < OP_COUNT; ++i)
    if (strlen(cstr) == strlen(operatorTypeIdentifiers[i]) &&
        strcmp(cstr, operatorTypeIdentifiers[i]) == 0)
      return (e_operator_type)i;

  return OP_INVALID;
}

e_operator_type ss_to_operator_type(string_slice_t *name)
{
  if (!name || name->len == 0)
    return OP_INVALID;

  for (size_t i = 0; i < OP_COUNT; ++i)
    if (name->len == strlen(operatorTypeIdentifiers[i]) &&
        strncmp(name->src, operatorTypeIdentifiers[i], name->len) == 0)
      return (e_operator_type)i;

  return OP_INVALID;
}

bool cstr_is_operator_type_ex(const char *cstr, size_t len)
{
  return cstr_to_operator_type_ex(cstr, len) != OP_INVALID;
}

bool cstr_is_operator_type(const char *cstr)
{
  return cstr_to_operator_type(cstr) != OP_INVALID;
}

bool ss_is_operator(string_slice_t *ss)
{
  return ss_to_operator_type(ss) != OP_INVALID;
}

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

typedef enum
{
  SVO_EXCLAMATION_MARK, // !
  SVO_BIT_NOT,          // ~

  SVO_COUNT,
  SVO_INVALID
} e_single_value_operator_type;

static_assert(SVO_COUNT == 2, "Amount of single-value-operator-types has changed!");

const char *singleValueOperatorTypeIdentifiers[SVO_COUNT] = {
    [SVO_EXCLAMATION_MARK] = "!",
    [SVO_BIT_NOT] = "~",
};

const char *singleValueOperatorTypeNames[SVO_COUNT] = {
    [SVO_EXCLAMATION_MARK] = "exclamation-mark",
    [SVO_BIT_NOT] = "bit-not",
};

e_single_value_operator_type cstr_to_single_value_operator_type_ex(const char *cstr, size_t len)
{
  if (!cstr || len == 0)
    return SVO_INVALID;

  for (size_t i = 0; i < SVO_COUNT; ++i)
    if (strlen(singleValueOperatorTypeIdentifiers[i]) == len &&
        strncmp(cstr, singleValueOperatorTypeIdentifiers[i], len) == 0)
      return (e_single_value_operator_type)i;

  return SVO_INVALID;
}

e_single_value_operator_type cstr_to_single_value_operator_type(const char *cstr)
{
  if (!cstr)
    return SVO_INVALID;

  for (size_t i = 0; i < SVO_COUNT; ++i)
    if (strlen(cstr) == strlen(singleValueOperatorTypeIdentifiers[i]) &&
        strcmp(cstr, singleValueOperatorTypeIdentifiers[i]) == 0)
      return (e_single_value_operator_type)i;

  return SVO_INVALID;
}

e_single_value_operator_type ss_to_single_value_operator_type(string_slice_t *name)
{
  if (!name || name->len == 0)
    return SVO_INVALID;

  for (size_t i = 0; i < SVO_COUNT; ++i)
    if (name->len == strlen(singleValueOperatorTypeIdentifiers[i]) &&
        strncmp(name->src, singleValueOperatorTypeIdentifiers[i], name->len) == 0)
      return (e_single_value_operator_type)i;

  return SVO_INVALID;
}

bool cstr_is_single_value_operator_type_ex(const char *cstr, size_t len)
{
  return cstr_to_single_value_operator_type_ex(cstr, len) != SVO_INVALID;
}

bool cstr_is_single_value_operator_type(const char *cstr)
{
  return cstr_to_single_value_operator_type(cstr) != SVO_INVALID;
}

bool ss_is_single_value_operator(string_slice_t *ss)
{
  return ss_to_single_value_operator_type(ss) != SVO_INVALID;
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
// TODO: Change values to long double max decimal digits!
const double64_t mathConstantTypeValues[MC_COUNT] = {
    [MC_PI] = 3.141592653589793L,  // Ratio of a circle's circumference to its diameter.
    [MC_TAU] = 6.283185307179586L, // Ratio of a circle's circumference to its radius. Equivalent to 2 PI.
    [MC_PHI] = 1.618033988749894L, // The golden ration "(1 + sqrt(5)) / 2"
    [MC_EULERS_NUMBER] = 2.718281828459045L,
    [MC_EULERS_CONSTANT] = 0.577215664901532L,
    [MC_OMEGA_CONSTANT] = 0.567143290409783L,
    [MC_GAUSS_CONSTANT] = 0.834626841674073L,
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
// - Maybe "fmod(a, b)"
// - Maybe "fabs(a)"
// - Maybe implement a ranged integral function like "int(LOWER, UPPER, x => f(x))".
// - Maybe implement a ranged min, max & inflection-point function.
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
  FT_ABS,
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

  FT_LENL,
  FT_RANGEL,
  FT_LINESPACEL,
  FT_STEPL,
  FT_SUML,
  FT_PRODL,
  FT_MINL,
  FT_MAXL,
  FT_DOTL,

  FT_COUNT,
  FT_INVALID
} e_function_type;

static_assert(FT_COUNT == 34, "Amount of function-types has changed!");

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
    [FT_ABS] = "abs",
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
    // List
    [FT_LENL] = "lenl",
    [FT_RANGEL] = "rangel",
    [FT_LINESPACEL] = "linespacel",
    [FT_STEPL] = "stepl",
    [FT_SUML] = "suml",
    [FT_PRODL] = "prodl",
    [FT_MINL] = "minl",
    [FT_MAXL] = "maxl",
    [FT_DOTL] = "dotl",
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
    [FT_ABS] = "Absolute",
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
    // List
    [FT_LENL] = "List-Item-Count",
    [FT_RANGEL] = "List-Range",
    [FT_LINESPACEL] = "List-Linespace-Range",
    [FT_STEPL] = "List-Step-Range",
    [FT_SUML] = "List-Summation",
    [FT_PRODL] = "List-Product",
    [FT_MINL] = "List-Min",
    [FT_MAXL] = "List-Max",
    [FT_DOTL] = "Vector-Dot-Product",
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
    [FT_ABS] = "Returns the absolute of x.",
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
    // List
    [FT_LENL] = "Returns the number of items in the given list x.",
    [FT_RANGEL] = "Returns a list with n values, where every value is set to x.",
    [FT_LINESPACEL] = "Returns a list with n values, interpolated from start to including end.",
    [FT_STEPL] = "Returns a list with interpolated values from start to end with the given step-size.",
    [FT_SUML] = "Returns the summation of all items inside the given list x.",
    [FT_PRODL] = "Returns the product of all items inside the given list x.",
    [FT_MINL] = "Returns the smallest value inside the given list x.",
    [FT_MAXL] = "Returns the biggest value inside the given list x.",
    [FT_DOTL] = "Returns the dot product of the two given vectors.",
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
  // (x+1): For precedence handling inside an expression.
  PT_OPAREN,
  PT_CPAREN,
  // [x+1]: For lists
  PT_OBRACKET,
  PT_CBRACKET,
  // TODO: '{x+1}': Future feature
  // TODO: '<x+1>': Future feature

  PT_COUNT,
  PT_INVALID
} e_paren_type;

static_assert(PT_COUNT == 4, "Amount of paren-types has changed!");

const char *parenTypeIdentifiers[PT_COUNT] = {
    [PT_OPAREN] = "(",
    [PT_CPAREN] = ")",
    [PT_OBRACKET] = "[",
    [PT_CBRACKET] = "]",
};

const char *parenTypeNames[PT_COUNT] = {
    [PT_OPAREN] = "Open-Paren",
    [PT_CPAREN] = "Close-Paren",
    [PT_OBRACKET] = "Open-Bracket",
    [PT_CBRACKET] = "Close-Bracket",
};

e_paren_type cstr_to_paren_type_ex(const char *cstr, size_t len)
{
  if (!cstr || len == 0)
    return PT_INVALID;

  for (size_t i = 0; i < PT_COUNT; ++i)
    if (strlen(parenTypeIdentifiers[i]) == len &&
        strncmp(cstr, parenTypeIdentifiers[i], len) == 0)
      return (e_paren_type)i;

  return PT_INVALID;
}

e_paren_type cstr_to_paren_type(const char *cstr)
{
  if (!cstr)
    return PT_INVALID;

  for (size_t i = 0; i < PT_COUNT; ++i)
    if (strlen(cstr) == strlen(parenTypeIdentifiers[i]) &&
        strcmp(cstr, parenTypeIdentifiers[i]) == 0)
      return (e_paren_type)i;

  return PT_INVALID;
}

e_paren_type ss_to_paren_type(string_slice_t *name)
{
  if (!name || name->len == 0)
    return PT_INVALID;

  for (size_t i = 0; i < PT_COUNT; ++i)
    if (name->len == strlen(parenTypeIdentifiers[i]) &&
        strncmp(name->src, parenTypeIdentifiers[i], name->len) == 0)
      return (e_paren_type)i;

  return PT_INVALID;
}

bool cstr_is_paren_type_ex(const char *cstr, size_t len)
{
  return cstr_to_paren_type_ex(cstr, len) != PT_INVALID;
}

bool cstr_is_paren_type(const char *cstr)
{
  return cstr_to_paren_type(cstr) != PT_INVALID;
}

bool ss_is_paren(string_slice_t *ss)
{
  return ss_to_paren_type(ss) != PT_INVALID;
}

typedef enum
{
  CLT_COMMA,  // ,
  CLT_EQUALS, // =
  CLT_ARROW,  // => (TODO: Rethink! Maybe "->") -> Change in the tokenizer
  CLT_POINT,  // .
  CLT_COLON,  // :

  CLT_COUNT,
  CLT_INVALID
} e_common_literal_type;

static_assert(CLT_COUNT == 5, "Amount of common-literal-types has changed!");

const char *commonLiteralTypeIdentifiers[CLT_COUNT] = {
    [CLT_EQUALS] = "=",
    [CLT_ARROW] = "=>",
    [CLT_COMMA] = ",",
    [CLT_POINT] = ".",
    [CLT_COLON] = ":",
};

const char *commonLiteralTypeNames[CLT_COUNT] = {
    [CLT_COMMA] = "Comma",
    [CLT_EQUALS] = "Equals",
    [CLT_ARROW] = "Arrow",
    [CLT_POINT] = "Point",
    [CLT_COLON] = "Colon",
};

e_common_literal_type cstr_to_common_literal_type_ex(const char *cstr, size_t len)
{
  if (!cstr || len == 0)
    return CLT_INVALID;

  for (size_t i = 0; i < CLT_COUNT; ++i)
    if (strlen(commonLiteralTypeIdentifiers[i]) == len &&
        strncmp(cstr, commonLiteralTypeIdentifiers[i], len) == 0)
      return (e_common_literal_type)i;

  return CLT_INVALID;
}

e_common_literal_type cstr_to_common_literal_type(const char *cstr)
{
  if (!cstr)
    return CLT_INVALID;

  for (size_t i = 0; i < CLT_COUNT; ++i)
    if (strlen(cstr) == strlen(commonLiteralTypeIdentifiers[i]) &&
        strcmp(cstr, commonLiteralTypeIdentifiers[i]) == 0)
      return (e_common_literal_type)i;

  return CLT_INVALID;
}

e_common_literal_type ss_to_common_literal_type(string_slice_t *name)
{
  if (!name || name->len == 0)
    return CLT_INVALID;

  for (size_t i = 0; i < CLT_COUNT; ++i)
    if (name->len == strlen(commonLiteralTypeIdentifiers[i]) &&
        strncmp(name->src, commonLiteralTypeIdentifiers[i], name->len) == 0)
      return (e_common_literal_type)i;

  return CLT_INVALID;
}

bool cstr_is_common_literal_type_ex(const char *cstr, size_t len)
{
  return cstr_to_common_literal_type_ex(cstr, len) != CLT_INVALID;
}

bool cstr_is_common_literal_type(const char *cstr)
{
  return cstr_to_common_literal_type(cstr) != CLT_INVALID;
}

bool ss_is_common_literal(string_slice_t *ss)
{
  return ss_to_common_literal_type(ss) != CLT_INVALID;
}

// TODO: Rethink!
typedef enum
{
  KW_TRUE,
  KW_FALSE,

  KW_COUNT,
  KW_INVALID
} e_keyword_type;

static_assert(KW_COUNT == 2, "Amount of keyword-types has changed!");

const char *keywordTypeIdentifiers[KW_COUNT] = {
    [KW_TRUE] = "true",
    [KW_FALSE] = "false",
};

const char *keywordTypeNames[KW_COUNT] = {
    [KW_TRUE] = "Bool-True",
    [KW_FALSE] = "Bool-False",
};

e_keyword_type cstr_to_keyword_type_ex(const char *cstr, size_t len)
{
  if (!cstr || len == 0)
    return KW_INVALID;

  for (size_t i = 0; i < KW_COUNT; ++i)
    if (strlen(keywordTypeIdentifiers[i]) == len &&
        strncmp(cstr, keywordTypeIdentifiers[i], len) == 0)
      return (e_keyword_type)i;

  return KW_INVALID;
}

e_keyword_type cstr_to_keyword_type(const char *cstr)
{
  if (!cstr)
    return KW_INVALID;

  for (size_t i = 0; i < KW_COUNT; ++i)
    if (strlen(cstr) == strlen(keywordTypeIdentifiers[i]) &&
        strcmp(cstr, keywordTypeIdentifiers[i]) == 0)
      return (e_keyword_type)i;

  return KW_INVALID;
}

e_keyword_type ss_to_keyword_type(string_slice_t *name)
{
  if (!name || name->len == 0)
    return KW_INVALID;

  for (size_t i = 0; i < KW_COUNT; ++i)
    if (name->len == strlen(keywordTypeIdentifiers[i]) &&
        strncmp(name->src, keywordTypeIdentifiers[i], name->len) == 0)
      return (e_keyword_type)i;

  return KW_INVALID;
}

bool cstr_is_keyword_type_ex(const char *cstr, size_t len)
{
  return cstr_to_keyword_type_ex(cstr, len) != KW_INVALID;
}

bool cstr_is_keyword_type(const char *cstr)
{
  return cstr_to_keyword_type(cstr) != KW_INVALID;
}

bool ss_is_keyword(string_slice_t *ss)
{
  return ss_to_keyword_type(ss) != KW_INVALID;
}

typedef enum
{
  // Only numbers like '109', '53.23531'
  TT_VALUE,
  // All single value operators like '!', '~'
  TT_SINGLE_VALUE_OPERATOR,
  // All operators like '!', '~', ...
  TT_OPERATOR,
  // All paren types
  TT_PAREN,
  // Here are all not connected literals like ',' or '='
  TT_LITERAL,
  // TODO: Rethink!
  // All keywords like  'true', 'false', ...
  // TT_KEYWORD,
  // Variable-, function- and constant-names, ...
  TT_SYMBOL,
  // End of current line
  TT_EOL,
  // End of file
  TT_EOF,

  TT_COUNT
} e_token_type;

static_assert(TT_COUNT == 8, "Amount of token-types has changed");

const char *tokenTypeNames[TT_COUNT] = {
    [TT_VALUE] = "Value",
    [TT_SINGLE_VALUE_OPERATOR] = "Single-Value-Operator",
    [TT_OPERATOR] = "Operator",
    [TT_PAREN] = "Parenthesis",
    [TT_LITERAL] = "Literal",
    // [TT_KEYWORD] = "Keyword",
    [TT_SYMBOL] = "Symbol",
    [TT_EOL] = "EndOfLine",
    [TT_EOF] = "EndOfFile",
};

typedef enum
{
  VT_INTEGER,
  VT_FLOAT,
  VT_BOOLEAN,

  VT_COUNT
} e_value_type;

static_assert(VT_COUNT == 3, "Amount of number-values-types has changed!");

const char *valueTypeNames[VT_COUNT] = {
    [VT_INTEGER] = "INTEGER",
    [VT_FLOAT] = "FLOAT",
    [VT_BOOLEAN] = "BOOLEAN",
};

// TODO: Maybe change to big number!
typedef union
{
  int64_t integerNumber;
  double64_t floatNumber;
  bool booleanValue;
} u_value_as;

typedef struct
{
  e_value_type type;
  u_value_as as;
} value_t;

typedef union
{
  value_t value;
  e_single_value_operator_type svop;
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
  string_view_t view =
      currTok
          ? string_view_new(ss_get_current_ptr(&currTok->value), currTok->value.len)
          : string_view_new(NULL, 0);

  return (token_t){
      .type = type,
      .pos = pos,
      .in = view,
  };
}

token_t token_value_boolean_val(bool value, input_token_t *currTok)
{
  ASSERT_NULL(currTok);
  token_t token = base_token(TT_VALUE, currTok->pos, currTok);
  token.as.value.type = VT_BOOLEAN;
  token.as.value.as.booleanValue = value;
  return token;
}

token_t token_value_integer_num(int64_t value, input_token_t *currTok)
{
  ASSERT_NULL(currTok);
  token_t token = base_token(TT_VALUE, currTok->pos, currTok);
  token.as.value.type = VT_INTEGER;
  token.as.value.as.integerNumber = value;
  return token;
}

token_t token_value_floating_point_num(double64_t value, input_token_t *currTok)
{
  ASSERT_NULL(currTok);
  token_t token = base_token(TT_VALUE, currTok->pos, currTok);
  token.as.value.type = VT_FLOAT;
  token.as.value.as.floatNumber = value;
  return token;
}

token_t token_single_value_operator(e_single_value_operator_type value, input_token_t *currTok)
{
  ASSERT_NULL(currTok);
  token_t token = base_token(TT_SINGLE_VALUE_OPERATOR, currTok->pos, currTok);
  token.as.svop = value;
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

bool tok_is_specific_single_value_operator(token_t *token, e_single_value_operator_type type)
{
  return tok_is(token, TT_SINGLE_VALUE_OPERATOR) && token->as.svop == type;
}

bool tok_not_specific_single_value_operator(token_t *token, e_single_value_operator_type type)
{
  return tok_not(token, TT_SINGLE_VALUE_OPERATOR) || token->as.svop != type;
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

bool tok_is_unary_operator(token_t *token)
{
  return tok_is_specific_operator(token, OP_ADD) ||
         tok_is_specific_operator(token, OP_SUB) ||
         tok_is_specific_single_value_operator(token, SVO_EXCLAMATION_MARK) ||
         tok_is_specific_single_value_operator(token, SVO_BIT_NOT);
}

bool tok_not_unary_operator(token_t *token)
{
  return !tok_is_unary_operator(token);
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

bool lex_current_is_specific_single_value_operator(lexer_t *lexer, e_single_value_operator_type svop)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_is_specific_single_value_operator(lex_current(lexer), svop);
}

bool lex_current_not_specific_single_value_operator(lexer_t *lexer, e_single_value_operator_type svop)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_not_specific_single_value_operator(lex_current(lexer), svop);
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

bool lex_current_is_unary_operator(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_is_unary_operator(lex_current(lexer));
}

bool lex_current_not_unary_operator(lexer_t *lexer)
{
  assert(lexer);
  assert(lex_is_valid(lexer));
  return tok_not_unary_operator(lex_current(lexer));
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

  input_token_t *lastToken = NULL;

  for (size_t i = 0; i < tokenizer->count; ++i)
  {
    input_token_t *currentToken = tokenizer_at(tokenizer, i);
    ASSERT_NULL(currentToken);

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
      if (ss_is_single_value_operator(&currentToken->value))
      {
        e_single_value_operator_type uop = ss_to_single_value_operator_type(&currentToken->value);
        if (uop == SVO_INVALID)
          UNREACHABLE("Invalid unary-operator-type!");

        lexer_append(arena, &lexer, token_single_value_operator(uop, currentToken));
      }
      else if (ss_is_operator(&currentToken->value))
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
        L_ERROR_SS(currentToken->pos, "'" SS_FMT "' is an invalid literal value!", &currentToken->value);
        lexer.isError = true;
      }
    }
    break;
    case IT_ID:
    {
      // Check keywords here.
      if (ss_is_keyword(&currentToken->value))
      {
        switch (ss_to_keyword_type(&currentToken->value))
        {
        case KW_TRUE:
          lexer_append(arena, &lexer, token_value_boolean_val(true, currentToken));
          break;
        case KW_FALSE:
          lexer_append(arena, &lexer, token_value_boolean_val(false, currentToken));
          break;
        case KW_COUNT:
        case KW_INVALID:
        default:
          UNREACHABLE("Invalid keyword-type!");
        }
        break;
      }

      // TODO: Rethink! Allows for: "2x" -> "2*x"
      // if (lexer.count > 0 && lex_at(&lexer, lexer.count - 1)->type == TT_VALUE)
      //   lexer_append(arena, &lexer, token_operator(OP_MUL, NULL));

      // Just a symbol like variable-names, math-constants, function-names, ...
      lexer_append(arena, &lexer, token_symbol(currentToken->value, currentToken));
    }
    break;
    case IT_NUMBER:
    {
      switch (currentToken->numType)
      {
      case NPT_DEC_FLOAT:
      {
        double64_t number = 0.0;
        if (!cstr_to_floating_point_num(ss_get_current_ptr(&currentToken->value), currentToken->value.len - ss_current_cursor(&currentToken->value), &number))
          UNREACHABLE("Error while converting a string to a decimal number!");
        lexer_append(arena, &lexer, token_value_floating_point_num(number, currentToken));
      }
      break;
      case NPT_DEC_INT:
      case NPT_HEX:
      case NPT_BIN:
      {
        int64_t number = 0;
        if (!cstr_to_integer_num(ss_get_current_ptr(&currentToken->value), currentToken->value.len - ss_current_cursor(&currentToken->value), &number))
          UNREACHABLE("Error while converting a string to a non decimal number!");

        lexer_append(arena, &lexer, token_value_integer_num(number, currentToken));
      }
      break;
      case NPT_NONE:
      case NPT_COUNT:
      default:
        UNREACHABLE("Invalid number-presentation-type!");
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
  if (lastToken)
    eofPos = line_pos_next(lastToken->pos);

  lexer_append(arena, &lexer, token_eof(eofPos));

  return lexer;
}

void lexer_print(lexer_t *lexer)
{
  ASSERT_NULL(lexer);

  if (lex_is_error(lexer))
  {
    L_ERROR("Can't print the lexer because an error happend!");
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
    case TT_VALUE:
    {
      switch (token->as.value.type)
      {
      case VT_BOOLEAN:
        printf("(%s, %s)", bool_cstr(token->as.value.as.booleanValue), valueTypeNames[token->as.value.type]);
        break;
      case VT_INTEGER:
        printf("(" INTEGER_PRINT_FORMAT ", %s)", token->as.value.as.integerNumber, valueTypeNames[token->as.value.type]);
        break;
      case VT_FLOAT:
        printf("(" FLOAT_PRINT_FORMAT ", %s)", token->as.value.as.floatNumber, valueTypeNames[token->as.value.type]);
        break;
      case VT_COUNT:
      default:
        UNREACHABLE("Invalid number-value-type!");
      }
    }
    break;
    case TT_SINGLE_VALUE_OPERATOR:
      printf("(%s)", singleValueOperatorTypeNames[token->as.svop]);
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
        printf(": Math-Constant(" FLOAT_PRINT_FORMAT ", %s)", mathConstantTypeValues[mc], mathConstantTypeNames[mc]);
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
