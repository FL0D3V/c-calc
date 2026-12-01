#ifndef _C_HELPERS_H_
#define _C_HELPERS_H_

#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>

// Array functions

#define ARRAY_LEN(array) (sizeof(array) / sizeof(array[0]))

// Errors

#define _UNREACHABLE "UNREACHABLE"
#define UNREACHABLE_MSG(message)        \
  fprintf(stderr, "%s:%d: "_UNREACHABLE \
                  ": %s\n",             \
          __FILE__, __LINE__, message)
#define UNREACHABLE(message)  \
  do                          \
  {                           \
    UNREACHABLE_MSG(message); \
    abort();                  \
  } while (0)
#define UNREACHABLE_DEFER(message) \
  do                               \
  {                                \
    UNREACHABLE_MSG(message);      \
    goto defer;                    \
  } while (0)
#define ASSERT_NULL(value) assert((value) && #value)
#define return_defer() goto defer

// Bool functions

#define bool_cstr(flag) (flag) ? "true" : "false"

// Char functions

// TODO: Does currently not print correctly after around 5 decimal digits!
#define DOUBLE_PRINT_FORMAT "%.05lf"

#define _DECIMAL_SEPERATOR_CHARACTER '.'

bool c_is_decimal_seperator(char c)
{
  return c == _DECIMAL_SEPERATOR_CHARACTER;
}

bool c_is_number(char c)
{
  return isdigit(c) || c_is_decimal_seperator(c);
}

// String functions

void cstr_chop_till_last_delim(char **cstr, char delimiter)
{
  if (!cstr)
    return;

  size_t len = strlen(*cstr);
  size_t index = 0;

  for (size_t i = 0; i < len; ++i)
    if ((*cstr)[i] == delimiter)
      index = i;

  *cstr += index + 1;
}

// Bit-Operations

#define set_bit(flags, bit) flags |= bit
#define unset_bit(flags, bit) flags &= ~bit
#define is_bit_set(flags, bit) (flags & bit)
#define is_only_bit_set(flags, bit) (flags == bit)
bool is_not_only_bit_set(int flags, int bit)
{
  int index = 0;

  if (!is_bit_set(flags, bit))
    return false;

  while (index < (int)sizeof(int))
  {
    int mask = (1u << (index++));

    if (is_bit_set(flags, mask) && bit != mask)
      return true;
  }

  return false;
}

// Number functions

// Compares two doubles up to a specific number of decimal places.
// Returns true if they match up to the given precision.
bool compare_doubles(double a, double b, int decimal_places)
{
  // Calculate epsilon (e.g., 2 decimal places -> 0.01, 3 -> 0.001)
  double epsilon = pow(10, -decimal_places);

  // fabs() gets the absolute difference between the two numbers
  return fabs(a - b) < epsilon;
}

static bool cstr_to_number_base(const char *cstr, size_t length, double *result)
{
  assert(cstr);
  assert(result);

  char *endptr;
  *result = strtod(cstr, &endptr);
  if (!endptr || endptr == cstr || (size_t)(endptr - cstr) != length)
    return false;
  return true;
}

typedef enum
{
  // Input was NULL or empty. Cursor will be set to 0.
  NCR_NULL_OR_EMPTY,
  // Input IS a valid number and the cursor will be set to the length of the input.
  NCR_VALID,
  // Input has too many commas. Cursor will be set to the error position in the string.
  NCR_TOO_MANY_COMMAS,
  // The comma was the last character. Cursor will be set to the error position in the string.
  NCR_COMMA_AT_END,
  // Input was NOT a number. Cursor will be set to the error position in the string.
  NCR_NOT_A_NUMBER,

  // Count of return values.
  NCR_COUNT
} e_num_res_error_codes;

static_assert(NCR_COUNT == 5, "Amount of number-check-return-values have changed");

// TODO: Maybe implement a union with an int and double value. Could be used if some functions must use interger values.
typedef struct
{
  double result;
  size_t cursor;
  e_num_res_error_codes errorCode;
} number_res_t;

static number_res_t num_res_success(size_t cur, double value)
{
  return (number_res_t){
      .errorCode = NCR_VALID,
      .cursor = cur,
      .result = value,
  };
}

static number_res_t num_res_err_null()
{
  return (number_res_t){
      .errorCode = NCR_NULL_OR_EMPTY,
  };
}

static number_res_t num_res_err_too_many_commas(size_t cur)
{
  return (number_res_t){
      .errorCode = NCR_TOO_MANY_COMMAS,
      .cursor = cur,
  };
}

static number_res_t num_res_err_comma_at_end(size_t cur)
{
  return (number_res_t){
      .errorCode = NCR_COMMA_AT_END,
      .cursor = cur,
  };
}

static number_res_t num_res_err_not_a_number(size_t cur)
{
  return (number_res_t){
      .errorCode = NCR_NOT_A_NUMBER,
      .cursor = cur,
  };
}

number_res_t cstr_to_number_ex(const char *cstr, size_t len, bool handlePrefixOperator)
{
  if (!cstr || len == 0)
    return num_res_err_null();

  bool prefixMinusFound;
  bool decimalSeperatorFound = false;

  char *current = (char *)cstr;

  for (size_t i = 0; i < len; ++i)
  {
    if (handlePrefixOperator && i == 0 && (*current == '-' || *current == '+'))
    {
      if (*current == '-')
        prefixMinusFound = true;
      continue;
    }

    if (!c_is_number(*current))
      return num_res_err_not_a_number(i);

    if (c_is_decimal_seperator(*current))
    {
      if (decimalSeperatorFound)
        return num_res_err_too_many_commas(i);

      if (i == len - 1)
        return num_res_err_comma_at_end(i);

      decimalSeperatorFound = true;
    }

    current++;
  }

  double number = 0.0;

  if (!cstr_to_number_base(cstr, len, &number))
    UNREACHABLE("Error while converting a string to a number!");

  if (handlePrefixOperator && prefixMinusFound)
    number = 0 - number;

  return num_res_success(len, number);
}

number_res_t cstr_to_number(const char *cstr, bool handlePrefixOperator)
{
  if (!cstr)
    return num_res_err_null();

  return cstr_to_number_ex(cstr, strlen(cstr), handlePrefixOperator);
}

#endif // !_C_HELPERS_H_