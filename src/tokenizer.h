#ifndef _TOKENIZER_H_
#define _TOKENIZER_H_

#include <error_message.h>
#include <arena.h>
#include <chelpers.h>
#include <stringslice.h>

#define T_ERROR_NAME "\033[31mTOKENIZATION-ERROR\033[0m"
#define T_ERROR(message) PRINT_ERROR(T_ERROR_NAME, message)
#define T_ERROR_L(linePos, message) PRINT_LINE_ERROR(T_ERROR_NAME, linePos, message)
#define T_ERROR_EX(linePos, message, arg) PRINT_LINE_ERROR_EX(T_ERROR_NAME, linePos, message, arg)

#define COMMENT_LITERAL '#'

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
    bool decimalSeperatorFound = false;

    while (ss_in_range(ss))
    {
        char current = ss_get_current(ss);

        // TODO: Handle multiple number types:
        // - 0x...       = base16
        // - 0b...       = base2
        // - 10 or 10.52 = base10

        if (!isascii(current) || !isgraph(current) || (!isdigit(current) && !c_is_decimal_seperator(current)))
            break;

        if (c_is_decimal_seperator(current))
        {
            if (decimalSeperatorFound && c_is_decimal_seperator(current))
            {
                tokenizer->isError = true;
                T_ERROR_L(ss_current_line_pos(ss), "A number can only have one decimal seperator!");
                return true;
            }

            decimalSeperatorFound = true;
        }

        ss_seek(ss);
    }

    size_t length = ss_current_cursor(ss) - numberStartPos.cursor;

    if (length == 0)
        return false;

    // Only a decimal char found. Will get ignored and handled by literal checking.
    if (length == 1 && c_is_decimal_seperator(*startPtr))
    {
        ss_revert_seek(ss);
        return false;
    }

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

    if (c_is_literal(current))
    {
        if (ss_can_peek(ss))
        {
            char next = ss_peek(ss);

            if (c_is_literal(next))
            {
                switch (current)
                {
                case '=':
                case '!':
                case '<':
                case '>':
                    if ((next == '=') ||
                        (current == '<' && next == '<') ||
                        (current == '>' && next == '>'))
                    {
                        tokenizer_append(arena, tokenizer, ss_get_current_ptr(ss), 2, ss_current_line_pos(ss), IT_LITERAL);
                        ss_seek(ss);
                        ss_seek(ss);
                        return true;
                    }
                    break;
                case '|':
                    if (next == '|')
                    {
                        tokenizer_append(arena, tokenizer, ss_get_current_ptr(ss), 2, ss_current_line_pos(ss), IT_LITERAL);
                        ss_seek(ss);
                        ss_seek(ss);
                        return true;
                    }
                    break;
                case '&':
                    if (next == '&')
                    {
                        tokenizer_append(arena, tokenizer, ss_get_current_ptr(ss), 2, ss_current_line_pos(ss), IT_LITERAL);
                        ss_seek(ss);
                        ss_seek(ss);
                        return true;
                    }
                    break;
                case '^': // TODO: Rethink! Used for xor
                    if (next == '^')
                    {
                        tokenizer_append(arena, tokenizer, ss_get_current_ptr(ss), 2, ss_current_line_pos(ss), IT_LITERAL);
                        ss_seek(ss);
                        ss_seek(ss);
                        return true;
                    }
                    break;
                default:
                    break;
                }
            }
        }

        tokenizer_append(arena, tokenizer, ss_get_current_ptr(ss), 1, ss_current_line_pos(ss), IT_LITERAL);
        ss_seek(ss);
        return true;
    }

    return false;
}

void tokenizer_execute_base(arena_t *arena, tokenizer_t *tokenizer, string_slice_t *ss)
{
    ASSERT_NULL(arena);
    ASSERT_NULL(tokenizer);
    ASSERT_NULL(ss);

    if (!ss_valid(ss))
    {
        T_ERROR("No input given!");
        tokenizer->isError = true;
        return;
    }

    while (ss_in_range(ss))
    {
        if (!tokenizer_is_valid(tokenizer))
            break;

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
        T_ERROR_EX(ss_current_line_pos(ss), "Invalid character found: '%c'!", ss_get_current(ss));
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
        T_ERROR("Can't print the tokenizer because an error happend!");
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

#endif // _TOKENIZER_H_