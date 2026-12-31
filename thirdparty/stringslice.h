#ifndef _STRING_SLICE_H_
#define _STRING_SLICE_H_

#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>

#define SS_FMT "%.*s"
#define SS_ARG(ss) (int)(ss)->len, (ss)->src

typedef struct
{
  size_t row;
  size_t col;
} row_col_t;

typedef struct
{
  const char *file_name;
  size_t cursor;
  size_t row;
  size_t col;
} line_pos_t;

line_pos_t add_cursor_to_line_pos(line_pos_t old, size_t cursor)
{
  old.cursor += cursor;
  old.col += cursor;
  return old;
}

#define PRINT_LINE_POS(stream, pos)                                            \
  do                                                                           \
  {                                                                            \
    if ((pos).file_name)                                                       \
      fprintf((stream), "%s:%zu:%zu:", (pos).file_name, (pos).row, (pos).col); \
    else                                                                       \
      fprintf((stream), "%zu:%zu:", (pos).row, (pos).col);                     \
  } while (0)

// FILENAME:ROW:COL: ERROR-TYPE: ERROR-MESSAGE
// ROW:COL: ERROR-TYPE: ERROR-MESSAGE
#define PRINT_LINE_POS_ERROR(stream, pos, errorType) \
  do                                                 \
  {                                                  \
    PRINT_LINE_POS(stream, pos);                     \
    fprintf(stream, " %s: ", errorType);             \
  } while (0)

line_pos_t line_pos_new(const char *fileName, size_t cursor, size_t row, size_t col)
{
  return (line_pos_t){
      .file_name = fileName,
      .cursor = cursor,
      .row = row,
      .col = col,
  };
}

line_pos_t line_pos_next(line_pos_t pos)
{
  line_pos_t newPos = pos;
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
  row_col_t pos;
  const char *file_name;
} string_slice_t;

#define ss_current_cursor(slice) ((size_t)((slice)->current_ptr - (slice)->start_ptr))

#define _SS_ASSERT_SLICE_NOT_NULL(slice) \
  assert((slice) && "Given string-slice reference was NULL!")
#define _SS_ASSERT_IF_NOT_VALID(slice)              \
  do                                                \
  {                                                 \
    _SS_ASSERT_SLICE_NOT_NULL(slice);               \
    assert(slice->len > 0 && "Not a valid input!"); \
  } while (0)
#define _SS_IS_IN_RANGE(slice) (ss_current_cursor(slice) < (slice)->len)
#define _SS_IS_NEXT_IN_RANGE(slice) (ss_current_cursor(slice) + 1 < (slice)->len)
#define _SS_IS_PREV_IN_RANGE(slice) (ss_current_cursor(slice) != 0)

void ss_init_ex(string_slice_t *slice, const char *src, size_t len, const char *fileName)
{
  _SS_ASSERT_SLICE_NOT_NULL(slice);
  assert(src && "'src' was NULL!");
  *slice = (string_slice_t){
      .src = src,
      .len = len,
      .start_ptr = (uintptr_t)src,
      .current_ptr = (uintptr_t)src,
      .pos = {
          .row = 1,
          .col = 1,
      },
      .file_name = fileName,
  };
}

void ss_init(string_slice_t *slice, const char *src, const char *fileName)
{
  _SS_ASSERT_SLICE_NOT_NULL(slice);
  assert(src && "'src' was NULL!");
  ss_init_ex(slice, src, strlen(src), fileName);
}

line_pos_t ss_current_line_pos_ex(string_slice_t *slice, const char *file, size_t line)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  if (!_SS_IS_IN_RANGE(slice))
  {
    fprintf(stderr, "%s:%zu: Out of range!\n", file, line);
    abort();
  }
  return line_pos_new(slice->file_name, ss_current_cursor(slice), slice->pos.row, slice->pos.col);
}

#define ss_current_line_pos(slice) ss_current_line_pos_ex((slice), __FILE__, __LINE__)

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
  return isspace(ss_get_current(slice));
}

bool ss_is_new_line(string_slice_t *slice)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  return ss_current_is(slice, '\n');
}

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
  char c = *((char *)(++slice->current_ptr));

  if (!_SS_IS_IN_RANGE(slice))
    return c;

  if (ss_is_new_line(slice))
  {
    slice->pos.col = 0;
    slice->pos.row++;
  }
  else
    slice->pos.col++;

  return c;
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

  if (_SS_IS_IN_RANGE(slice))
  {
    if (ss_is_new_line(slice))
    {
      slice->pos.col = 0;
      slice->pos.row--;
    }
    else
      slice->pos.col--;
  }

  slice->current_ptr = slice->current_ptr > slice->start_ptr ? slice->current_ptr - 1 : slice->start_ptr;
  return *((char *)slice->current_ptr);
}

void ss_pos_to(string_slice_t *slice, size_t pos)
{
  _SS_ASSERT_IF_NOT_VALID(slice);
  assert(pos < slice->len && "Given position is out of range!");

  size_t oldCursor = ss_current_cursor(slice);

  if (oldCursor == pos)
    return;
  else if (oldCursor < pos)
    for (; oldCursor < pos; ++oldCursor)
      ss_seek(slice);
  else
    for (; oldCursor > pos; --oldCursor)
      ss_revert_seek(slice);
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
  size_t startPos = ss_current_cursor(slice);
  while (ss_in_range(slice))
  {
    ss_seek_spaces_ex(slice, false);

    if (ss_in_range(slice) && ss_is_new_line(slice))
    {
      newLineCount++;
      lastNewLinePos = ss_current_cursor(slice);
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
  size_t endCursor = ss_current_cursor(slice);
  while (ss_can_revert(slice) && ss_is_space(slice))
    ss_revert_seek(slice);
  size_t endPos = ss_current_cursor(slice);
  ss_pos_to(slice, endCursor);
  if (shouldSeekAgain)
    ss_seek(slice);
  return endPos;
}

bool ss_compare_cstr(string_slice_t *ss, const char *cstr)
{
  if (!ss || !cstr)
    return false;
  if (ss->len != strlen(cstr))
    return false;
  if (strncmp(ss->src, cstr, ss->len) == 0)
    return true;
  return false;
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
