#ifndef _TOKENIZER_H_
#define _TOKENIZER_H_

#include <arena.h>
#include <error_message.h>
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

static_assert(IT_COUNT == 5, "Amount of input-token-types has changed!");

const char *inputTokenTypeNames[IT_COUNT] = {
    [IT_NEW_LINE] = "New-Line",
    [IT_COMMENT] = "Comment",
    [IT_NUMBER] = "Number",
    [IT_ID] = "Identifier",
    [IT_LITERAL] = "Literal",
};

typedef enum
{
    NPT_NONE,
    NPT_DEC_INT,
    NPT_DEC_FLOAT,
    NPT_HEX,
    NPT_BIN,

    NPT_COUNT,
} e_number_presentation_type;

static_assert(NPT_COUNT == 5, "Amount of number-presentation-types has changed!");

const char *numberPresentationTypeNames[NPT_COUNT] = {
    [NPT_NONE] = "NONE",
    [NPT_DEC_INT] = "DECIMAL-INT",
    [NPT_DEC_FLOAT] = "DECIMAL-FLOAT",
    [NPT_HEX] = "HEXADECIMAL",
    [NPT_BIN] = "BINARY",
};

typedef struct
{
    e_in_tok_type type;
    string_slice_t value;
    e_number_presentation_type numType;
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

void tokenizer_append_new_line(arena_t *arena, tokenizer_t *tokenizer, line_pos_t pos, const char *startPtr)
{
    ASSERT_NULL(arena);
    ASSERT_NULL(tokenizer);
    ASSERT_NULL(startPtr);

    // TODO: Maybe change to string_view_t for a smaller type.
    string_slice_t ss = {0};
    ss_init_ex(&ss, startPtr, 1, NULL);

    input_token_t token = {
        .type = IT_NEW_LINE,
        .pos = pos,
        .value = ss,
    };

    arena_da_append(arena, tokenizer, token);
}

void tokenizer_append_comment(arena_t *arena, tokenizer_t *tokenizer, line_pos_t pos, const char *startPtr, size_t length)
{
    ASSERT_NULL(arena);
    ASSERT_NULL(tokenizer);
    ASSERT_NULL(startPtr);

    // TODO: Maybe change to string_view_t for a smaller type.
    string_slice_t ss = {0};
    ss_init_ex(&ss, startPtr, length, NULL);

    input_token_t token = {
        .type = IT_COMMENT,
        .pos = pos,
        .value = ss,
    };

    arena_da_append(arena, tokenizer, token);
}

void tokenizer_append_number(arena_t *arena, tokenizer_t *tokenizer, line_pos_t pos, const char *startPtr, size_t length, e_number_presentation_type type)
{
    ASSERT_NULL(arena);
    ASSERT_NULL(tokenizer);
    ASSERT_NULL(startPtr);

    // TODO: Maybe change to string_view_t for a smaller type.
    string_slice_t ss = {0};
    ss_init_ex(&ss, startPtr, length, NULL);

    input_token_t token = {
        .type = IT_NUMBER,
        .pos = pos,
        .value = ss,
        .numType = type,
    };

    arena_da_append(arena, tokenizer, token);
}

void tokenizer_append_identifier(arena_t *arena, tokenizer_t *tokenizer, line_pos_t pos, const char *startPtr, size_t length)
{
    ASSERT_NULL(arena);
    ASSERT_NULL(tokenizer);
    ASSERT_NULL(startPtr);

    // TODO: Maybe change to string_view_t for a smaller type.
    string_slice_t ss = {0};
    ss_init_ex(&ss, startPtr, length, NULL);

    input_token_t token = {
        .type = IT_ID,
        .pos = pos,
        .value = ss,
    };

    arena_da_append(arena, tokenizer, token);
}

void tokenizer_append_literal(arena_t *arena, tokenizer_t *tokenizer, line_pos_t pos, const char *value, size_t length)
{
    ASSERT_NULL(arena);
    ASSERT_NULL(tokenizer);
    ASSERT_NULL(value);

    string_slice_t ss = {0};
    ss_init_ex(&ss, value, length, NULL);

    input_token_t token = {
        .type = IT_LITERAL,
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
        tokenizer_append_new_line(arena, tokenizer, ss_current_line_pos(ss), ss_get_current_ptr(ss));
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

    line_pos_t commentStartPos = ss_current_line_pos(ss);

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

    tokenizer_append_comment(arena, tokenizer, commentStartPos, startPtr, length);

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

    char current = ss_get_current(ss);

    if (!isascii(current) || !isgraph(current))
        return false;

    line_pos_t numberStartPos = ss_current_line_pos(ss);
    size_t startCursor = ss_current_cursor(ss);
    const char *startPtr = ss_get_current_ptr(ss);

    e_number_presentation_type numType = NPT_NONE;

    if (ss_can_peek(ss))
    {
        if (strncmp(startPtr, "0x", 2) == 0)
        {
            // 0x0-9a-fA-F
            ss_seek(ss);
            ss_seek(ss);
            if (ss_can_peek(ss))
            {
                while (ss_in_range(ss))
                {
                    current = ss_get_current(ss);
                    if ((current >= '0' && current <= '9') ||
                        (current >= 'a' && current <= 'f') ||
                        (current >= 'A' && current <= 'F'))
                    {
                        ss_seek(ss);
                        continue;
                    }
                    break;
                }
                if (ss_in_range(ss) && (!isascii(current) || isalnum(current)))
                {
                    tokenizer->isError = true;
                    T_ERROR_EX(ss_current_line_pos(ss), "'%c' is not a valid hexadecimal character!", current);
                    return true;
                }
                numType = NPT_HEX;
            }
            else
            {
                ss_revert_seek(ss);
                ss_revert_seek(ss);
                current = ss_get_current(ss);
            }
        }
        else if (strncmp(startPtr, "0b", 2) == 0)
        {
            // 0b0-1
            ss_seek(ss);
            ss_seek(ss);
            if (ss_can_peek(ss))
            {
                while (ss_in_range(ss))
                {
                    current = ss_get_current(ss);
                    if (current == '0' || current == '1')
                    {
                        ss_seek(ss);
                        continue;
                    }
                    break;
                }
                if (ss_in_range(ss) && (!isascii(current) || isalnum(current)))
                {
                    tokenizer->isError = true;
                    T_ERROR_EX(ss_current_line_pos(ss), "'%c' is not a valid binary character!", current);
                    return true;
                }
                numType = NPT_BIN;
            }
            else
            {
                ss_revert_seek(ss);
                ss_revert_seek(ss);
                current = ss_get_current(ss);
            }
        }
    }

    if (numType == NPT_NONE)
    {
        bool decimalSeperatorFound = false;
        while (ss_in_range(ss))
        {
            current = ss_get_current(ss);

            if (!isascii(current) || !isgraph(current) || (!isdigit(current) && !c_is_decimal_seperator(current)))
                break;

            // 10.5 -> 10.5
            // 10.. -> 10, '..'
            // 10..5 -> 10, '..', 5
            // 10.23...5 -> 10.23, '..', 0.5
            // 10.5.2 -> ERROR: Decimal sep already found
            if (c_is_decimal_seperator(current))
            {
                if (ss_can_peek(ss) && c_is_decimal_seperator(ss_peek(ss)))
                    break;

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
        // TODO: Rethink! Allows this to be valid: "2test", "10x", ... instead of for example: "2 * test", or "10 * x"
        // if (ss_in_range(ss) && (!isascii(current) || isalnum(current)))
        // {
        //     tokenizer->isError = true;
        //     T_ERROR_EX(ss_current_line_pos(ss), "'%c' is not a valid decimal character!", current);
        //     return true;
        // }
        numType = decimalSeperatorFound ? NPT_DEC_FLOAT : NPT_DEC_INT;
    }

    size_t length = ss_current_cursor(ss) - startCursor;

    if (length == 0)
        return false;

    // Only a decimal seperator char found. Will get ignored and handled by literal checking.
    if (length == 1 && c_is_decimal_seperator(*startPtr))
    {
        ss_revert_seek(ss);
        return false;
    }

    tokenizer_append_number(arena, tokenizer, numberStartPos, startPtr, length, numType);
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
    const char *startPtr = ss_get_current_ptr(ss);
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

    tokenizer_append_identifier(arena, tokenizer, idStartPos, startPtr, length);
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

    line_pos_t litStartPos = ss_current_line_pos(ss);
    const char *startPtr = ss_get_current_ptr(ss);
    char current = ss_get_current(ss);

    if (c_is_literal(current))
    {
        size_t lenFound = 1;

        if (ss_can_peek(ss))
        {
            char next = ss_peek(ss);
            switch (current)
            {
            case '=':
            case '!':
            case '<':
            case '>':
                if ((next == '=') ||
                    (current == '<' && next == '<') ||
                    (current == '>' && next == '>') ||
                    (current == '=' && next == '>'))
                    lenFound = 2;
                break;
                break;
            case '|':
                if (next == '|')
                    lenFound = 2;
                break;
            case '&':
                if (next == '&')
                    lenFound = 2;
                break;
            case '^': // TODO: Rethink! Used for xor
                if (next == '^')
                    lenFound = 2;
                break;
            case '.': // Range operator for list gen
                if (next == '.')
                    lenFound = 2;
            default:
                break;
            }
        }

        tokenizer_append_literal(arena, tokenizer, litStartPos, startPtr, lenFound);
        for (size_t i = 0; i < lenFound; ++i)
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
        T_ERROR_EX(ss_current_line_pos(ss), "Invalid character found: '%c'", ss_get_current(ss));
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
        case IT_NUMBER:
        {
            assert(currTok->numType < NPT_COUNT);
            printf("%s('" SS_FMT "', %s), len=%zu", inputTokenTypeNames[currTok->type], SS_ARG(&currTok->value), numberPresentationTypeNames[currTok->numType], currTok->value.len);
        }
        break;
        case IT_COMMENT:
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