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

#define PRINT_DEPTH_SPACES(indented, depth, spacer) \
  do                                                \
  {                                                 \
    if (indented)                                   \
      for (size_t i = 0; i < (depth); ++i)          \
        printf("%s", spacer);                       \
  } while (0)

// Bool functions

#define bool_cstr(flag) (flag) ? "true" : "false"

// Char functions

#define DECIMAL_SEPERATOR_CHARACTER '.'

bool c_is_decimal_seperator(char c)
{
  return c == DECIMAL_SEPERATOR_CHARACTER;
}

bool c_is_number(char c)
{
  return isdigit(c) || c_is_decimal_seperator(c);
}

bool c_is_literal(char c)
{
  return isascii(c) && isgraph(c) && ispunct(c) && !isalpha(c) && !isdigit(c);
}

// Simple number functions. These are not part of the C standard library and are implemented here for convenience.

#define max(a, b) ((a) > (b) ? (a) : (b))
#define min(a, b) ((a) < (b) ? (a) : (b))

// Array functions

#define ARRAY_LEN(array) (sizeof(array) / sizeof(array[0]))

size_t max_cstr_len_from_arr(const char **array, size_t count)
{
  assert(array && count > 0);
  size_t maxWidth = 0;
  for (size_t i = 0; i < count; ++i)
  {
    const char *cstr = array[i];
    assert(cstr);
    size_t width = strlen(cstr);
    maxWidth = max(width, maxWidth);
  }
  return maxWidth;
}

typedef const char *(array_cstr_retriever_func)(void *data, size_t index);

size_t max_cstr_len_from_arr_ex(void *array, size_t count, array_cstr_retriever_func retriever)
{
  assert(array && count > 0 && retriever);
  size_t maxWidth = 0;
  for (size_t i = 0; i < count; ++i)
  {
    const char *cstr = retriever((void *)array, i);
    assert(cstr);
    size_t width = strlen(cstr);
    maxWidth = max(width, maxWidth);
  }
  return maxWidth;
}

size_t max_cstr_len_from_arr_offset(void *array, size_t count, size_t typeSize, size_t offset)
{
  assert(array && count > 0 && typeSize > 0 && offset < typeSize);
  size_t maxWidth = 0;
  for (size_t i = 0; i < count; ++i)
  {
    const char *cstr = *(const char **)((uintptr_t)array + (i * typeSize) + offset);
    assert(cstr);
    size_t width = strlen(cstr);
    maxWidth = max(width, maxWidth);
  }
  return maxWidth;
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

// TODO: Rethink!
// typedef signed long long int64_t;
typedef int64_t int64_t;
typedef long double double64_t;

double64_t round_floating_point_num(double64_t value, int decimal_places)
{
  // Calculate the factor to multiply and divide by to round to the desired decimal places
  double64_t factor = powl(10.0, decimal_places);

  // Round the value to the specified number of decimal places
  return roundl(value * factor) / factor;
}

// TODO: Maybe implement these functions for all boolean checks!
// Compares two doubles up to a specific number of decimal places.
// Returns true if they match up to the given precision.
bool compare_floating_point_num(double64_t a, double64_t b, int decimal_places)
{
  // Calculate epsilon (e.g., 2 decimal places -> 0.01, 3 -> 0.001)
  double64_t epsilon = powl(10, -decimal_places);

  // fabs() gets the absolute difference between the two numbers
  return fabsl(a - b) < epsilon;
}

bool cstr_to_floating_point_num(const char *cstr, size_t length, double64_t *result)
{
  assert(cstr);
  assert(result);
  char *endptr;
  *result = strtold(cstr, &endptr);
  if (!endptr || endptr == cstr || (size_t)(endptr - cstr) != length)
    return false;
  return true;
}

bool cstr_to_integer_num(const char *cstr, size_t length, int64_t *result)
{
  assert(cstr);
  assert(result);
  char *endptr;
  // TODO: Rethink!
  // *result = strtol(cstr, &endptr, 10);
  *result = strtoll(cstr, &endptr, 0);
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

static_assert(NCR_COUNT == 5, "Amount of number-check-return-values have changed!");

typedef enum
{
  NRT_NOT_DECIMAL,
  NRT_DECIMAL,

  NRT_COUNT
} e_number_res_type;

static_assert(NRT_COUNT == 2, "Amount of number-res-types have changed!");

// TODO: Maybe change to big number!
typedef union
{
  int64_t nonDecimalResult;
  double64_t decimalResult;
} u_number_res_as;

typedef struct
{
  e_number_res_type type;
  u_number_res_as as;
  size_t cursor;
  e_num_res_error_codes errorCode;
} number_res_t;

number_res_t num_res_success_integer_num(size_t cur, int64_t value)
{
  return (number_res_t){
      .errorCode = NCR_VALID,
      .type = NRT_NOT_DECIMAL,
      .as.nonDecimalResult = value,
      .cursor = cur,
  };
}

number_res_t num_res_success_floating_point_num(size_t cur, double64_t value)
{
  return (number_res_t){
      .errorCode = NCR_VALID,
      .type = NRT_DECIMAL,
      .as.decimalResult = value,
      .cursor = cur,
  };
}

number_res_t num_res_err_null()
{
  return (number_res_t){
      .errorCode = NCR_NULL_OR_EMPTY,
  };
}

number_res_t num_res_err_too_many_commas(size_t cur)
{
  return (number_res_t){
      .errorCode = NCR_TOO_MANY_COMMAS,
      .cursor = cur,
  };
}

number_res_t num_res_err_comma_at_end(size_t cur)
{
  return (number_res_t){
      .errorCode = NCR_COMMA_AT_END,
      .cursor = cur,
  };
}

number_res_t num_res_err_not_a_number(size_t cur)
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

  if (decimalSeperatorFound)
  {
    double64_t number = 0.0;

    if (!cstr_to_floating_point_num(cstr, len, &number))
      UNREACHABLE("Error while converting a string to a decimal number!");

    if (handlePrefixOperator && prefixMinusFound)
      number = 0 - number;

    return num_res_success_floating_point_num(len, number);
  }
  else
  {
    int64_t number = 0;

    if (!cstr_to_integer_num(cstr, len, &number))
      UNREACHABLE("Error while converting a string to a non decimal number!");

    if (handlePrefixOperator && prefixMinusFound)
      number = 0 - number;

    return num_res_success_integer_num(len, number);
  }
}

number_res_t cstr_to_number(const char *cstr, bool handlePrefixOperator)
{
  if (!cstr)
    return num_res_err_null();

  return cstr_to_number_ex(cstr, strlen(cstr), handlePrefixOperator);
}

#endif // !_C_HELPERS_H_