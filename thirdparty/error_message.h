#ifndef _ERROR_MESSAGE_H_
#define _ERROR_MESSAGE_H_

#include <stdio.h>
#include <arena_string.h>
#include <stringslice.h>

#define PRINT_ERROR(type, message) fprintf(stderr, type ": %s\n", (message))

#define PRINT_LINE_ERROR_EX(type, linePos, message, arg) \
    do                                                   \
    {                                                    \
        PRINT_LINE_POS_ERROR(stderr, linePos, type);     \
        fprintf(stderr, message "\n", (arg));            \
    } while (0)

#define PRINT_LINE_ERROR(type, linePos, message)     \
    do                                               \
    {                                                \
        PRINT_LINE_POS_ERROR(stderr, linePos, type); \
        fprintf(stderr, "%s\n", (message));          \
    } while (0)

#define PRINT_LINE_ERROR_SS_2(type, linePos, message, ss, arg) \
    do                                                         \
    {                                                          \
        PRINT_LINE_POS_ERROR(stderr, linePos, type);           \
        fprintf(stderr, message "\n", SS_ARG(ss), (arg));      \
    } while (0)

#define PRINT_LINE_ERROR_SS(type, linePos, message, ss) \
    do                                                  \
    {                                                   \
        PRINT_LINE_POS_ERROR(stderr, linePos, type);    \
        fprintf(stderr, message "\n", SS_ARG(ss));      \
    } while (0)

#define PRINT_LINE_ERROR_SV(type, linePos, message, sv) \
    do                                                  \
    {                                                   \
        PRINT_LINE_POS_ERROR(stderr, linePos, type);    \
        fprintf(stderr, message "\n", SV_ARG(sv));      \
    } while (0)

#endif // _ERROR_MESSAGE_H_