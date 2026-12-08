#ifndef _STRING_SLICE_H_
#define _STRING_SLICE_H_

#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>

#define SS_FMT "%.*s"
#define SS_ARG(ss) (int)(ss)->len, (ss)->src

// TODO: Implement line position!
typedef struct
{
  size_t cursor;
  size_t row;
  size_t col;
} line_pos_t;

line_pos_t line_pos_new(size_t cursor, size_t row, size_t col)
{
  return (line_pos_t){
      .cursor = cursor,
      .row = row,
      .col = col,
  };
}

line_pos_t line_pos_next(line_pos_t *pos)
{
  ASSERT_NULL(pos);
  line_pos_t newPos = *pos;
  newPos.cursor++;
  newPos.col++;
  return newPos;
}

typedef struct
{
  const char *src;
  uintptr_t start_ptr;
  uintptr_t current_ptr;
  size_t len;
} string_slice_t;

#define ss_current_pos(slice) ((size_t)((slice)->current_ptr - (slice)->start_ptr))

#define _SS_ASSERT_SLICE_NOT_NULL(slice) \
  assert((slice) && "Given string-slice reference was NULL!")
#define _SS_ASSERT_IF_NOT_VALID(slice)              \
  do                                                \
  {                                                 \
    _SS_ASSERT_SLICE_NOT_NULL(slice);               \
    assert(slice->len > 0 && "Not a valid input!"); \
  } while (0)
#define _SS_IS_IN_RANGE(slice) (ss_current_pos(slice) < (slice)->len)
#define _SS_IS_NEXT_IN_RANGE(slice) (ss_current_pos(slice) + 1 < (slice)->len)
#define _SS_IS_PREV_IN_RANGE(slice) (ss_current_pos(slice) != 0)

void ss_init_ex(string_slice_t *slice, const char *src, size_t len)
{
  _SS_ASSERT_SLICE_NOT_NULL(slice);
  assert(src && "'src' was NULL!");
  *slice = (string_slice_t){
      .src = src,
      .len = len,
      .start_ptr = (uintptr_t)src,
      .current_ptr = (uintptr_t)src,
  };
}

void ss_init(string_slice_t *slice, const char *src)
{
  _SS_ASSERT_SLICE_NOT_NULL(slice);
  assert(src && "'src' was NULL!");
  ss_init_ex(slice, src, strlen(src));
}

bool ss_valid(string_slice_t *slice)
{
  _SS_ASSERT_SLICE_NOT_NULL(slice);
  return slice->len > 0;
}

bool ss_in_range(string_slice_t *slice)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  return _SS_IS_IN_RANGE(slice);
}

char ss_get_current_ex(string_slice_t *slice, const char *file, size_t line)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  if (!_SS_IS_IN_RANGE(slice))
  {
    fprintf(stderr, "%s:%zu: Out of range!\n", file, line);
    abort();
  }
  return *((char *)slice->current_ptr);
}

#define ss_get_current(slice) ss_get_current_ex((slice), __FILE__, __LINE__)

const char *ss_get_current_ptr_ex(string_slice_t *slice, const char *file, size_t line)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  if (!_SS_IS_IN_RANGE(slice))
  {
    fprintf(stderr, "%s:%zu: Out of range!\n", file, line);
    abort();
  }
  return (char *)slice->current_ptr;
}

#define ss_get_current_ptr(slice) ss_get_current_ptr_ex((slice), __FILE__, __LINE__)

bool ss_can_peek(string_slice_t *slice)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  return _SS_IS_NEXT_IN_RANGE(slice);
}

// Peaks the next character in the string-slice without seeking.
char ss_peek_ex(string_slice_t *slice, const char *file, size_t line)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  if (!ss_can_peek(slice))
  {
    fprintf(stderr, "%s:%zu: Peeked after the end!\n", file, line);
    abort();
  }
  return *(((char *)slice->current_ptr) + 1);
}

#define ss_peek(slice) ss_peek_ex((slice), __FILE__, __LINE__)

// This function is UNSAFE because it can seek after the length of the input.
// That is implemented because else there would be no way to fully traverse the input.
char ss_seek(string_slice_t *slice)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  return *((char *)(++slice->current_ptr));
}

// TODO: Rethink! Maybe use seek or revert seek to implement this function for easier internal cursor/line position tracking.
void ss_pos_to(string_slice_t *slice, size_t pos)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  assert(pos < slice->len && "Given position is out of range!");
  slice->current_ptr = slice->start_ptr + pos;
}

bool ss_can_revert(string_slice_t *slice)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  return _SS_IS_PREV_IN_RANGE(slice);
}

// Used for going one character back again.
char ss_revert_seek(string_slice_t *slice)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  slice->current_ptr = slice->current_ptr > slice->start_ptr ? slice->current_ptr - 1 : slice->start_ptr;
  return *((char *)slice->current_ptr);
}

bool ss_current_is(string_slice_t *slice, char c)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  return ss_get_current(slice) == c;
}

bool ss_current_not(string_slice_t *slice, char c)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  return ss_get_current(slice) != c;
}

bool ss_is_space(string_slice_t *slice)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  char current = ss_get_current(slice);
  return isspace(current);
}

bool ss_is_new_line(string_slice_t *slice)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  // TODO: Rethink!
  return ss_current_is(slice, '\n') || ss_current_is(slice, '\r');
}

// Returns the amount of spaces that were seeked over.
size_t ss_seek_spaces_ex(string_slice_t *slice, bool seekNewLines)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  size_t count = 0;
  while (ss_in_range(slice) && ss_is_space(slice))
  {
    if (!seekNewLines && ss_is_new_line(slice))
      break;
    ss_seek(slice);
    count++;
  }
  return count;
}

// Returns the amount of spaces that were seeked over.
size_t ss_seek_spaces(string_slice_t *slice)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  size_t count = 0;
  while (ss_in_range(slice) && ss_is_space(slice))
  {
    ss_seek(slice);
    count++;
  }
  return count;
}

// Used to filter out all spaces and extra new-lines.
// This function will remove excessive new-lines and leave just the first.
// Returns the amount of new-lines that were seeked over.
size_t ss_seek_extra_new_lines(string_slice_t *slice)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  size_t newLineCount = 0;
  size_t lastNewLinePos = 0;
  size_t startPos = ss_current_pos(slice);
  while (ss_in_range(slice))
  {
    ss_seek_spaces_ex(slice, false);

    if (ss_in_range(slice) && ss_is_new_line(slice))
    {
      newLineCount++;
      lastNewLinePos = ss_current_pos(slice);
      ss_seek(slice);
    }
    else
      break;
  }
  if (!ss_in_range(slice))
    return newLineCount;
  if (newLineCount > 0 && startPos > 0)
    ss_pos_to(slice, lastNewLinePos);
  return newLineCount;
}

// Peeks back to the first non space character and returns it's position.
// The position will not be changed after calling this function.
size_t ss_peek_back_to_first_non_space_char(string_slice_t *slice)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  bool shouldSeekAgain = false;
  if (!ss_in_range(slice))
  {
    shouldSeekAgain = true;
    ss_revert_seek(slice);
  }
  size_t endCursor = ss_current_pos(slice);
  while (ss_can_revert(slice) && ss_is_space(slice))
    ss_revert_seek(slice);
  size_t endPos = ss_current_pos(slice);
  ss_pos_to(slice, endCursor);
  if (shouldSeekAgain)
    ss_seek(slice);
  return endPos;
}

bool ss_compare(string_slice_t *val1, string_slice_t *val2)
{
  if (!val1 || !val2)
    return false;
  if (val1->len != val2->len)
    return false;
  if (strncmp(val1->src, val2->src, val1->len) == 0)
    return true;
  return false;
}

#endif // _STRING_SLICE_H_
