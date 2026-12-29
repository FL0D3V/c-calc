#define _GNU_SOURCE
#include <versioning.h>
#define FLAG_IMPLEMENTATION
#define FLAG_PUSH_DASH_DASH_BACK
#include <flag.h>
#include "config.h"
#include "parser.h"
#include <arena_string.h>
#define ARENA_IMPLEMENTATION
#include <arena.h>

// Program informations
#define COPYRIGHT_CREATOR "Florian Maier"
#define COPYRIGHT_YEAR "2024-2026"
#define PROGRAM_LICENCE_LINK "https://github.com/FL0D3V/c-calc/blob/main/LICENSE"
#define PROGRAM_LICENCE "MIT"
#define FULL_DOCUMENTATION_LINK "https://github.com/FL0D3V/c-calc"
#define CREATOR_LINK "https://github.com/FL0D3V"
// MAJOR, MINOR, REVISION/PATCH, BUILD
#define CURRENT_PROGRAM_VERSION version_new_ex(0, 0, 1, 1);

// TODO: Rethink!
#define COMPILER_VERSION "gcc version 14.2.0 (Debian 14.2.0-6)"
// #define GIT_HASH "ca4cfbe4eb4217a42dcc832bbdd47e7849160764"
// #define BUILD_TIME "2026-10-25 03:45:00"

typedef struct command command_t;

typedef bool (*command_run_func)(const command_t *self, const char *programName, int argc, char **argv);

struct command
{
  int test;
  const char *name;
  const char *short_description;
  const char *extra_description;
  const char *signature;
  bool deprecated;
  command_run_func run;
};

bool math_run(const command_t *self, const char *programName, int argc, char **argv);
bool cli_run(const command_t *self, const char *programName, int argc, char **argv);
bool help_run(const command_t *self, const char *programName, int argc, char **argv);
bool version_run(const command_t *self, const char *programName, int argc, char **argv);
bool test_run(const command_t *self, const char *programName, int argc, char **argv);
bool system_test_run(const command_t *self, const char *programName, int argc, char **argv);

command_t commands[] = {
    {
        .name = "input",
        .signature = "[OPTIONS] [EXPRESSION...]",
        .short_description = "Execute the given expression with verbose logging and exit.",
        .run = math_run,
    },
    {
        .name = "cli",
        .signature = "[OPTIONS]",
        .short_description =
            "Enters into CLI mode where you can enter multiple lines one by one and each gets evalutated directly. Variables can also be created and directly used.",
        .run = cli_run,
    },
    {
        .name = "help",
        .signature = "[OPTIONS]",
        .short_description = "Display this help and exit.",
        .run = help_run,
    },
    {
        .name = "version",
        .signature = "[OPTIONS]",
        .short_description = "Output version information and exit.",
        .run = version_run,
    },
    {
        .name = "test",
        .signature = "[OPTIONS]",
        .short_description =
            "Tests the AST generation and evaluation of pre defined expressions.",
        .run = test_run,
    },
    {
        .name = "system-test",
        .signature = "[OPTIONS]",
        .short_description =
            "Tests all systems.",
        .run = system_test_run,
    },
};

void print_command_usage(FILE *sink, const command_t *command, const char *program_name, void *c)
{
  fprintf(sink, "Usage:\n");
  fprintf(sink, "    %s %s", program_name, command->name);
  if (command->signature)
  {
    fprintf(sink, " %s", command->signature);
  }
  fprintf(sink, "\n");
  fprintf(sink, "\n");

  if (command->short_description)
  {
    fprintf(sink, "Description:\n");
    fprintf(sink, "    %s", command->short_description);
    if (command->extra_description)
    {
      fprintf(sink, " %s", command->extra_description);
    }
    fprintf(sink, "\n");
    fprintf(sink, "\n");
  }

  if (c)
  {
    fprintf(sink, "OPTIONS:\n");
    flag_c_print_options(c, sink);
    fprintf(sink, "\n");
  }
}

void print_available_commands(FILE *sink, const char *programName, bool deprecated)
{
  const size_t arrLen = ARRAY_LEN(commands);

  size_t maxWidth = max_cstr_len_from_arr_offset(commands, arrLen, sizeof(command_t), offsetof(command_t, name));

  fprintf(sink, "Available commands:\n");
  for (size_t i = 0; i < arrLen; ++i)
  {
    const command_t *current = &commands[i];
    if (current->deprecated)
      continue;
    fprintf(sink, "    \033[30m%-*s\033[0m   %s\n", (int)maxWidth, current->name, current->short_description);
  }
  fprintf(sink, "\n");

  if (deprecated)
  {
    int deprecatedCommands = 0;
    fprintf(sink, "Deprecated commands:\n");
    for (size_t i = 0; i < arrLen; ++i)
    {
      const command_t *current = &commands[i];
      if (!current->deprecated)
        continue;
      fprintf(sink, "    \033[30m%-*s\033[0m - %s\n", (int)maxWidth, current->name, current->short_description);
      deprecatedCommands++;
    }
    if (deprecatedCommands == 0)
      fprintf(sink, "    No deprecated commands found.\n");
    fprintf(sink, "\n");
  }

  fprintf(sink, "Use `%s <COMMAND> -h` to learn more about a command.\n", programName);
}

void print_detail_info(const char *arg)
{
  bool found = false;

  for (size_t j = 0; j < ARRAY_LEN(functionTypeIdentifiers); ++j)
  {
    if (strcmp(arg, functionTypeIdentifiers[j]) == 0)
    {
      printf("Function '%s(...)':\n", functionTypeIdentifiers[j]);
      printf("    %s\n", functionTypeDescriptions[j]);
      found = true;
      break;
    }
  }

  for (size_t j = 0; !found && j < ARRAY_LEN(mathConstantTypeIdentifiers); ++j)
  {
    if (strcmp(arg, mathConstantTypeIdentifiers[j]) == 0)
    {
      printf("Constant '%s':\n", mathConstantTypeIdentifiers[j]);
      printf("    %s\n", mathConstantTypeNames[j]);
      printf("    = " FLOAT_PRINT_FORMAT "\n", mathConstantTypeValues[j]);
      found = true;
      break;
    }
  }

  if (!found)
    fprintf(stderr, "ERROR: Unknown value '%s'! Only buildin functions or constants are supported.\n", arg);
}

void load_linker_file(eval_context_t *ctx, string_slice_t *input, node_variable_store_t *vs, bool verbose)
{
  ASSERT_NULL(ctx);
  ASSERT_NULL(input);
  ASSERT_NULL(vs);

  tokenizer_t tokenizer = tokenizer_execute_ss(&ctx->arenaPersistent, input);
  if (!tokenizer_is_valid(&tokenizer))
    return;

  if (verbose)
  {
    tokenizer_print(&tokenizer);
    printf("\n");
  }

  lexer_t lexer = lexer_execute(&ctx->arenaPersistent, &tokenizer);
  if (!lex_is_valid(&lexer))
    return;

  if (verbose)
  {
    lexer_print(&lexer);
    printf("\n");
  }

  parser_execute_ex(&ctx->arenaPersistent, &lexer, vs, true);

  if (verbose)
  {
    print_variables(ctx, vs, true, true, false);
    printf("\n");
  }
}

bool execute_math_expression(eval_context_t *ctx, string_slice_t *input, node_variable_store_t *vs, bool verbose, bool usePrefixEqualsSign)
{
  ASSERT_NULL(ctx);
  ASSERT_NULL(input);
  ASSERT_NULL(vs);

  tokenizer_t tokenizer = tokenizer_execute_ss(&ctx->arenaPersistent, input);
  if (!tokenizer_is_valid(&tokenizer))
    return false;

  if (verbose)
  {
    tokenizer_print(&tokenizer);
    printf("\n");
  }

  lexer_t lexer = lexer_execute(&ctx->arenaPersistent, &tokenizer);
  if (!lex_is_valid(&lexer))
    return false;

  if (verbose)
  {
    lexer_print(&lexer);
    printf("\n");
  }

  parser_t parser = parser_execute_ex(&ctx->arenaPersistent, &lexer, vs, usePrefixEqualsSign);

  if (verbose)
  {
    print_parser(ctx, &parser, true, true, false);
    printf("\n");
  }

  parser_eval(ctx, &parser);

  return true;
}

bool load_file_into_string_slice(eval_context_t *ctx, const char *fileName, string_slice_t *out)
{
  ASSERT_NULL(ctx);
  ASSERT_NULL(fileName);
  ASSERT_NULL(out);

  string_view_t linkerFileView = {0};

  e_read_file_err_codes err = arena_read_file(&ctx->arenaPersistent, fileName, &linkerFileView);
  if (err != 0)
  {
    print_read_file_error(fileName, err);
    return false;
  }

  ss_init_ex(out, linkerFileView.value, linkerFileView.length, fileName);

  return true;
}

bool math_run(const command_t *self, const char *programName, int argc, char **argv)
{
  bool evalResult = false;
  bool verbose = false;
  bool help = false;

  void *c = flag_c_new(programName);
  flag_c_bool_var(c, &help, "h", false, "Print this help message");
  char **detailHelpArg = flag_c_str(c, "d", NULL, "Get detail informations about buildin functions and constants");
  flag_c_bool_var(c, &verbose, "v", false, "Execute the given expression with verbose logging");
  char **mathExpression = flag_c_str(c, "i", NULL, "Input expression to evaluate");
  char **exprFileName = flag_c_str(c, "f", NULL, "Read all expressions from that file and evaluate the expressions");
  char **linkerFileName = flag_c_str(c, "l", NULL, "Used for linking to external variables");

  if (!flag_c_parse(c, argc, argv))
  {
    print_command_usage(stderr, self, programName, c);
    flag_c_print_error(c, stderr);

    // Cleanup
    flag_c_free(c);
    return false;
  }

  argc = flag_c_rest_argc(c);
  argv = flag_c_rest_argv(c);

  // Used for printing a help menu.
  if (help)
  {
    if (argc != 0)
    {
      print_command_usage(stderr, self, programName, c);
      fprintf(stderr, "ERROR: Invalid arguments!\n");

      // Cleanup
      flag_c_free(c);
      return false;
    }

    print_command_usage(stderr, self, programName, c);

    // Cleanup
    flag_c_free(c);
    return true;
  }

  // Used for getting detailed informations about buildin functions or constants.
  if (*detailHelpArg)
  {
    if (argc != 0)
    {
      print_command_usage(stderr, self, programName, c);
      fprintf(stderr, "ERROR: Invalid arguments!\n");

      // Cleanup
      flag_c_free(c);
      return false;
    }

    print_detail_info(*detailHelpArg);

    // Cleanup
    flag_c_free(c);
    return true;
  }

  eval_context_t ctx = {0};
  node_variable_store_t vs = {0};
  string_slice_t inputString = {0};

  char *input = *mathExpression;

  if (argc > 0)
  {
    if (!input)
      input = flag_shift_args(&argc, &argv);

    // Try to parse the remaining arguments to check for invalid flags or options.
    if (!flag_c_parse(c, argc, argv))
    {
      print_command_usage(stderr, self, programName, c);
      flag_c_print_error(c, stderr);
      return_defer();
    }

    argc = flag_c_rest_argc(c);
    argv = flag_c_rest_argv(c);

    if (input && *mathExpression)
    {
      print_command_usage(stderr, self, programName, c);
      fprintf(stderr, "ERROR: Invalid arguments!\n");
      return_defer();
    }

    if (*mathExpression)
      input = *mathExpression;
  }

  if (input && *exprFileName)
  {
    print_command_usage(stderr, self, programName, c);
    fprintf(stderr, "ERROR: Invalid arguments!\n");
    return_defer();
  }

  if (!input && !*exprFileName)
  {
    print_command_usage(stderr, self, programName, c);
    fprintf(stderr, "ERROR: No input provided!\n");
    return_defer();
  }

  // Check if the linker should loads all variables from a given linker file.
  if (*linkerFileName)
  {
    string_slice_t linkerInput = {0};

    if (!load_file_into_string_slice(&ctx, *linkerFileName, &linkerInput))
      return_defer();

    change_global_program_mode(GPM_LINKER_FILE);
    load_linker_file(&ctx, &linkerInput, &vs, verbose);

    printf("LINKER(%s): File loaded!\n", *linkerFileName);
  }

  // Just simple single line cli mode.
  if (input && !*exprFileName)
  {
    ss_init(&inputString, input, NULL);
    change_global_program_mode(GPM_SINGLE_CLI_EXPRESSION_ARG);
  }

  // An expression file is the input.
  if (!input && *exprFileName)
  {
    if (!load_file_into_string_slice(&ctx, *exprFileName, &inputString))
      return_defer();

    change_global_program_mode(GPM_EXPRESSION_FILE);
  }

  // Finally execute the math expression.
  evalResult = execute_math_expression(&ctx, &inputString, &vs, verbose, *exprFileName ? true : false);

defer:
  change_global_program_mode(GPM_SINGLE_CLI_EXPRESSION_ARG);

  eval_context_free(&ctx);
  flag_c_free(c);
  return evalResult;
}

typedef enum
{
  CLI_HELP,
  CLI_SHOW,
  CLI_SHOWEX,
  CLI_EXIT,

  CLI_ERROR,
} e_cli_command_type;

typedef struct
{
  const e_cli_command_type type;
  const char *name;
  const char *description;
} cli_command_t;

cli_command_t cliCommands[] = {
    {
        .type = CLI_HELP,
        .name = "help",
        .description = "Show this help message.",
    },
    {
        .type = CLI_SHOW,
        .name = "show",
        .description = "Print all variables without values.",
    },
    {
        .type = CLI_SHOWEX,
        .name = "showex",
        .description = "Print all variables with values.",
    },
    {
        .type = CLI_EXIT,
        .name = "exit",
        .description = "Exits the program.",
    },
};

e_cli_command_type cli_command_type_from_cstr(const char *cstr)
{
  for (size_t i = 0; i < ARRAY_LEN(cliCommands); ++i)
  {
    cli_command_t *command = &cliCommands[i];
    if (strcmp(cstr, command->name) == 0)
      return command->type;
  }
  return CLI_ERROR;
}

void print_available_cli_commands()
{
  const size_t arrLen = ARRAY_LEN(cliCommands);

  size_t maxWidth = max_cstr_len_from_arr_offset(cliCommands, arrLen, sizeof(cli_command_t), offsetof(cli_command_t, name));

  printf("Commands:\n");

  for (size_t i = 0; i < arrLen; ++i)
  {
    const cli_command_t *current = &cliCommands[i];
    printf("    \033[30m%-*s\033[0m   %s\n", (int)maxWidth, current->name, current->description);
  }
}

bool cli_run(const command_t *self, const char *programName, int argc, char **argv)
{
  bool help = false;

  void *c = flag_c_new(programName);
  flag_c_bool_var(c, &help, "h", false, "Print this help message");
  char **linkerFileName = flag_c_str(c, "l", NULL, "Used for linking to external variables");

  if (!flag_c_parse(c, argc, argv))
  {
    print_command_usage(stderr, self, programName, c);
    flag_c_print_error(c, stderr);

    // Cleanup
    flag_c_free(c);
    return false;
  }

  argc = flag_c_rest_argc(c);
  argv = flag_c_rest_argv(c);

  // Used for printing a help menu.
  if (help)
  {
    if (argc != 0)
    {
      print_command_usage(stderr, self, programName, c);
      fprintf(stderr, "ERROR: Invalid arguments!\n");

      // Cleanup
      flag_c_free(c);
      return false;
    }

    print_command_usage(stderr, self, programName, c);

    // Cleanup
    flag_c_free(c);
    return true;
  }

  if (argc != 0)
  {
    print_command_usage(stderr, self, programName, c);
    fprintf(stderr, "ERROR: Invalid arguments!\n");

    // Cleanup
    flag_c_free(c);
    return false;
  }

  printf("CCALC - CLI MODE\n");
  printf("Enter expressions and store variables.\n");
  print_available_cli_commands();
  printf("\n\n");

  eval_context_t ctx = {0};
  node_variable_store_t vs = {0};

  if (*linkerFileName)
  {
    string_slice_t linkerInput = {0};

    if (!load_file_into_string_slice(&ctx, *linkerFileName, &linkerInput))
      return_defer();

    change_global_program_mode(GPM_LINKER_FILE);
    load_linker_file(&ctx, &linkerInput, &vs, false);

    printf("LINKER(%s): File loaded!\n", *linkerFileName);
    printf("\n");
  }

  change_global_program_mode(GPM_FULL_CLI);

  while (true)
  {
    printf("\033[30m#>\033[0m ");

    char *line = NULL;
    size_t lineAllocSize = 0;

    if (getline(&line, &lineAllocSize, stdin) == -1)
    {
      fprintf(stderr, "ERROR: Couldn't read the current line!\n");
      free(line);
      break;
    }

    line[strcspn(line, "\n")] = '\0'; // Strip trailing newline

    bool shouldExit = false;

    switch (cli_command_type_from_cstr(line))
    {
    case CLI_HELP:
    {
      print_available_cli_commands();
      continue;
    }
    case CLI_SHOW:
    {
      print_variables(&ctx, &vs, false, true, false);
      continue;
    }
    case CLI_SHOWEX:
    {
      print_variables(&ctx, &vs, true, true, false);
      continue;
    }
    case CLI_EXIT:
    {
      shouldExit = true;
      break;
    }
    case CLI_ERROR:
    default:
      break;
    }

    if (shouldExit)
    {
      free(line);
      break;
    }

    // Line needs to be stored in memory for referencing because the program only uses views into that string.
    const char *currentLine = arena_strdup(&ctx.arenaPersistent, line);

    free(line); // Free's the input line buffer.

    tokenizer_t tokenizer = tokenizer_execute_cstr(&ctx.arenaPersistent, currentLine);
    if (!tokenizer_is_valid(&tokenizer))
      continue;

    lexer_t lexer = lexer_execute(&ctx.arenaPersistent, &tokenizer);
    if (!lex_is_valid(&lexer))
      continue;

    size_t oldVarCount = vs.count;

    parser_t parser = parser_execute_ex(&ctx.arenaPersistent, &lexer, &vs, false);

    if (parser_contains_variables(&parser) && vs.count != oldVarCount)
    {
      printf("New variable stored.\n");
      continue;
    }

    if (parser_contains_expressions(&parser))
      node_print_result(&ctx, &vs, *parser.exprs.items);
  }

defer:
  printf("Stopping program.\n");

  eval_context_free(&ctx);
  flag_c_free(c);
  return true;
}

bool version_run(const command_t *self, const char *programName, int argc, char **argv)
{
  bool help = false;

  void *c = flag_c_new(programName);
  flag_c_bool_var(c, &help, "h", false, "Print this help message");

  if (!flag_c_parse(c, argc, argv))
  {
    print_command_usage(stderr, self, programName, c);
    flag_c_print_error(c, stderr);
    return false;
  }

  argc = flag_c_rest_argc(c);
  argv = flag_c_rest_argv(c);

  if (help)
  {
    print_command_usage(stdout, self, programName, c);
    return true;
  }

  flag_c_free(c);

  const version_t v = CURRENT_PROGRAM_VERSION;
#ifdef GIT_HASH
  printf("%s " VERSION_FORMAT " commit %s\n", programName, VERSION_ARGS(v), GIT_HASH);
#else
  printf("%s " VERSION_FORMAT "\n", programName, VERSION_ARGS(v));
#endif // GIT_HASH
#ifdef BUILD_TIME
  printf("Build time: %s\n", BUILD_TIME);
#endif // BUILD_TIME
#ifdef COMPILER_VERSION
  printf("Compiler: %s\n", COMPILER_VERSION);
#endif // COMPILER_VERSION

  printf("\n");
  printf("Copyright (c): " COPYRIGHT_YEAR " " COPYRIGHT_CREATOR "\n");
  printf("License: " PROGRAM_LICENCE " <" PROGRAM_LICENCE_LINK ">\n");
  printf("More information: <" FULL_DOCUMENTATION_LINK ">\n");
  printf("\n");
  printf("This is FREE software, you are free to change and redistribute it.\n");
  printf("There is NO WARRANTY, to the extent permitted by law.\n");
  printf("\n");
  printf("<" CREATOR_LINK ">\n");

  return true;
}

void print_available_operators()
{
  printf("Supported operators [USAGE, NAME]:\n");
  for (size_t i = 0; i < OP_COUNT; ++i)
    printf("    \033[30m%-*s\033[0m   %s\n", 1, operatorTypeIdentifiers[i], operatorTypeNames[i]);
}

void print_available_function()
{
  size_t maxWidth = max_cstr_len_from_arr(functionTypeIdentifiers, FT_COUNT);

  printf("Supported functions [USAGE(x), DESCRIPTION]:\n");
  for (size_t i = 0; i < FT_COUNT; ++i)
    printf("    \033[30m%-*s\033[0m   %s\n", (int)maxWidth, functionTypeIdentifiers[i], functionTypeDescriptions[i]);
}

void print_available_math_constants()
{
  size_t maxWidth = max_cstr_len_from_arr(mathConstantTypeIdentifiers, MC_COUNT);

  printf("Supported math-constants [USAGE, NAME]:\n");
  for (size_t i = 0; i < MC_COUNT; ++i)
    printf("    \033[30m%-*s\033[0m   %s\n", (int)maxWidth, mathConstantTypeIdentifiers[i], mathConstantTypeNames[i]);
}

void print_program_config_help()
{
  printf("\033[36mConfiguration & mode descriptions:\033[0m\n\n");

  printf("\033[34mConfiguration descriptions:\033[0m\n\n");

  for (size_t configIdx = 0; configIdx < SPMC_COUNT; ++configIdx)
  {
    printf("\033[33m%s:\033[0m\n", specificProgramModeConfigNames[configIdx]);
    printf("%s\n", specificProgramModeConfigDescriptions[configIdx]);
    if (configIdx < SPMC_COUNT - 1)
      printf("\n");
  }

  printf("\n\n");

  size_t maxWidth = max_cstr_len_from_arr(specificProgramModeConfigNames, SPMC_COUNT);

  printf("\033[34mConfigurations by mode:\033[0m\n\n");

  for (e_global_program_mode pModeIdx = 0; pModeIdx < GPM_COUNT; ++pModeIdx)
  {
    printf("\033[33m%s:\033[0m\n", globalProgramModeNames[pModeIdx]);
    printf("%s\n\n", globalProgramModeDescriptions[pModeIdx]);

    printf("Specific configurations: [CONFIG, SETTING]\n");

    // Prints all configurations for a specific program-mode.
    for (e_specific_program_mode_config configIdx = 0; configIdx < SPMC_COUNT; ++configIdx)
    {
      bool configFlag = get_specific_program_config_ex(pModeIdx, configIdx);
      printf("    \033[30m%-*s\033[0m   %s\n", (int)maxWidth, specificProgramModeConfigNames[configIdx], bool_cstr(configFlag));
    }

    if (pModeIdx < GPM_COUNT - 1)
      printf("\n");
  }
}

bool help_run(const command_t *self, const char *programName, int argc, char **argv)
{
  bool help = false;
  bool deprecated = false;

  void *c = flag_c_new(programName);
  flag_c_bool_var(c, &help, "h", false, "Print this help message");
  flag_c_bool_var(c, &deprecated, "d", false, "Print deprecated commands");

  if (!flag_c_parse(c, argc, argv))
  {
    print_command_usage(stderr, self, programName, c);
    flag_c_print_error(c, stderr);
    return false;
  }

  argc = flag_c_rest_argc(c);
  argv = flag_c_rest_argv(c);

  if (help)
  {
    print_command_usage(stdout, self, programName, c);
    return true;
  }

  flag_c_free(c);

  if (argc == 0)
  {
    printf("%s - A terminal based calculator\n", programName);
    printf("Usage: %s <command> [OPTIONS]\n", programName);
    printf("\n");
    printf("Execute simple to more complex math expressions in the terminal.\n");
    printf("\n");
    printf("Example:\n");
    printf(">>> \033[32m%s input \"10.5 + 30 - sqrt(PI * 5.2) / 8\"\033[0m\n", programName);
    printf("\n");

    print_available_commands(stdout, programName, deprecated);
    printf("\n");
    print_available_operators();
    printf("\n");
    print_available_function();
    printf("\n");
    print_available_math_constants();
    printf("\n");
    print_program_config_help();
    printf("\n");

    printf("Full documentation <" FULL_DOCUMENTATION_LINK ">\n");
    return true;
  }

  const char *command_name = flag_shift_args(&argc, &argv);

  for (size_t i = 0; i < ARRAY_LEN(commands); ++i)
  {
    command_t *current = &commands[i];

    if (strcmp(command_name, current->name) == 0)
    {
      char *help_flag = "-h";

      if (!current->run(current, programName, 1, &help_flag))
        return false;
      return true;
    }
  }

  // Error
  print_available_commands(stderr, programName, deprecated);

  fprintf(stderr, "\n");
  fprintf(stderr, "ERROR: Unknown command `%s`\n", command_name);

  return false;
}

bool test_run(const command_t *self, const char *programName, int argc, char **argv)
{
  bool verbose = false;
  bool help = false;

  void *c = flag_c_new(programName);
  flag_c_bool_var(c, &help, "h", false, "Print this help message");
  flag_c_bool_var(c, &verbose, "v", NULL, "Execute all tests with verbose logging");

  if (!flag_c_parse(c, argc, argv))
  {
    print_command_usage(stderr, self, programName, c);
    flag_c_print_error(c, stderr);
    return false;
  }

  argc = flag_c_rest_argc(c);
  argv = flag_c_rest_argv(c);

  if (help)
  {
    print_command_usage(stdout, self, programName, c);
    return true;
  }

  if (argc != 0)
  {
    print_command_usage(stderr, self, programName, c);
    fprintf(stderr, "ERROR: Too many parameters given\n");
    return false;
  }

  flag_c_free(c);

  eval_context_t ctx = {0};
  node_variable_store_t vs = {0};

  node_func_args_t test2ArgsList1 = {0};
  node_t *test2ArgsList1Item1 = node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 10}, node_constant_integer(10));
  node_func_args_append(&ctx.arenaPersistent, &test2ArgsList1, test2ArgsList1Item1);

  node_func_args_t test3ArgsList1 = {0};
  node_t *test3ArgsList1Item1 = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 19}, OP_SUB,
                                           node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 15}, node_constant_float(3.5L)),
                                           node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 21}, node_constant_buildin_const(MC_EULERS_NUMBER)));
  node_func_args_append(&ctx.arenaPersistent, &test3ArgsList1, test3ArgsList1Item1);

  node_func_args_t test3ArgsList2 = {0};
  node_t *test3ArgsList2Item1 = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 37}, OP_MUL,
                                           node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 31}, node_constant_float(44.23L)),
                                           node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 42}, OP_POW,
                                                      node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 39}, node_constant_float(6.4L)),
                                                      node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 43}, node_constant_float(2.0L))));
  node_func_args_append(&ctx.arenaPersistent, &test3ArgsList2, test3ArgsList2Item1);

  node_func_args_t test3ArgsList3 = {0};
  node_t *test3ArgsList3Item1 = node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 57}, node_constant_integer(10));
  node_func_args_append(&ctx.arenaPersistent, &test3ArgsList3, test3ArgsList3Item1);

  node_func_args_t test3ArgsList4 = {0};
  node_t *test3ArgsList4Item1 = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 72}, OP_POW,
                                           node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 71}, node_constant_integer(5)),
                                           node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 73}, node_constant_buildin_const(MC_EULERS_CONSTANT)));
  node_func_args_append(&ctx.arenaPersistent, &test3ArgsList4, test3ArgsList4Item1);

  node_func_args_t test4ArgsList1 = {0};
  node_t *test4ArgsList1Item1 = node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 12}, node_constant_integer(4));
  node_func_args_append(&ctx.arenaPersistent, &test4ArgsList1, test4ArgsList1Item1);

  node_func_args_t test11ArgsList1 = {0};
  node_t *test11ArgsList1Item1 = node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 23}, node_constant_integer(2));
  node_t *test11ArgsList1Item2 = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 27}, OP_POW,
                                            node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 26}, node_constant_integer(5)),
                                            node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 28}, node_constant_buildin_const(MC_EULERS_CONSTANT)));
  node_func_args_append(&ctx.arenaPersistent, &test11ArgsList1, test11ArgsList1Item1);
  node_func_args_append(&ctx.arenaPersistent, &test11ArgsList1, test11ArgsList1Item2);

  node_test_t tests[] = {
      // Test 1
      {
          .input = "1 + 2 + (PI ^ 2) / 3",
          .expectedResult = 6.28986,
          .expressionTree = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 3}, OP_ADD,
                                       node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1}, node_constant_integer(1)),
                                       node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 7}, OP_ADD,
                                                  node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 5}, node_constant_integer(2)),
                                                  node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 18}, OP_DIV,
                                                             node_paren(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 9},
                                                                        node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 13}, OP_POW,
                                                                                   node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 10}, node_constant_buildin_const(MC_PI)),
                                                                                   node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 15}, node_constant_integer(2)))),
                                                             node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 20}, node_constant_integer(3))))),
      },
      // Test 2
      {
          .input = "100 + ln(10)",
          .expectedResult = 102.30258,
          .expressionTree = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 5}, OP_ADD,
                                       node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1}, node_constant_integer(100)),
                                       node_func(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 7}, node_func_buildin(FT_LN, test2ArgsList1))),
      },
      // Test 3
      {
          .input = "100.53 + sqrt(3.5 - EN) + cos(44.23 * 6.4^2) / 8.3 + ln(10) - PI + ln(5^EC)",
          .expectedResult = 101.44295,
          .expressionTree = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 52}, OP_ADD,
                                       node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 25}, OP_ADD,
                                                  node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 8}, OP_ADD,
                                                             node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1}, node_constant_float(100.53L)),
                                                             node_func(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 10}, node_func_buildin(FT_SQRT, test3ArgsList1))),
                                                  node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 46}, OP_DIV,
                                                             node_func(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 27}, node_func_buildin(FT_COS, test3ArgsList2)),
                                                             node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 48}, node_constant_float(8.3L)))),
                                       node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 66}, OP_ADD,
                                                  node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 61}, OP_SUB,
                                                             node_func(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 54}, node_func_buildin(FT_LN, test3ArgsList3)),
                                                             node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 63}, node_constant_buildin_const(MC_PI))),
                                                  node_func(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 68}, node_func_buildin(FT_LN, test3ArgsList4)))),
      },
      // Test 4
      {
          // IN: "10.5 * exp(4)"
          // AST: mult(10.5, exp(4))
          // = 573.28058
          .input = "10.5 * exp(4)",
          .expectedResult = 573.28058,
          .expressionTree = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 6}, OP_MUL,
                                       node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1}, node_constant_float(10.5L)),
                                       node_func(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 8}, node_func_buildin(FT_EXP, test4ArgsList1))),
      },
      // Test 5
      {
          // IN: "10 + 5 / (5 * 0)"
          // AST: "add(10, divide(5, paren(mult(5, 0))))"
          // = ERR (Divide by Zero)
          .input = "10 + 5 / (5 * 0)",
          .shouldFail = true,
          .expressionTree = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 4}, OP_ADD,
                                       node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1}, node_constant_integer(10)),
                                       node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 8}, OP_DIV,
                                                  node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 6}, node_constant_integer(5)),
                                                  node_paren(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 10},
                                                             node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 13}, OP_MUL,
                                                                        node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 11}, node_constant_integer(5)),
                                                                        node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 15}, node_constant_integer(0)))))),
      },
      // Test 6
      {
          // IN: "(5 * 0)"
          // AST: "paren(mult(5, 0))"
          // = 0
          .input = "(5 * 0)",
          .expectedResult = 0,
          .expressionTree = node_paren(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1},
                                       node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 4}, OP_MUL,
                                                  node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 2}, node_constant_integer(5)),
                                                  node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 6}, node_constant_integer(0)))),
      },
      // Test 7
      {
          // IN: "10 / 0"
          // AST: "div(10, 0)"
          // = ERR (Divide by Zero)
          .input = "10 / 0",
          .shouldFail = true,
          .expressionTree = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 4}, OP_DIV,
                                       node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1}, node_constant_integer(10)),
                                       node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 6}, node_constant_integer(0))),
      },
      // Test 8
      {
          // IN: "10 / (4)"
          // AST: "div(10, paren(4))"
          // = 2.5
          .input = "10 / (4)",
          .expectedResult = 2.5,
          .expressionTree = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 4}, OP_DIV,
                                       node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1}, node_constant_integer(10)),
                                       node_paren(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 6},
                                                  node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 7}, node_constant_integer(4)))),
      },
      // Test 9
      {
          // IN: "(2 + 2) * 8 / 2"
          // AST "divide(mult(par(add(2,2)),8),2)"
          // = 16
          .input = "(2 + 2) * 8 / 2",
          .expectedResult = 16.0,
          .expressionTree = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 13}, OP_DIV,
                                       node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 9}, OP_MUL,
                                                  node_paren(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1},
                                                             node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 4}, OP_ADD,
                                                                        node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 2}, node_constant_integer(2)),
                                                                        node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 6}, node_constant_integer(2)))),
                                                  node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 11}, node_constant_integer(8))),
                                       node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 15}, node_constant_integer(2))),
      },
      // Test 10
      {
          // IN: "8 / 2 * (2 + 2)"
          // AST "divide(8,mult(2,par(add(2,2))))"
          // = 16
          .input = "8 / 2 * (2 + 2)",
          .expectedResult = 16.0,
          .expressionTree = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 7}, OP_MUL,
                                       node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 3}, OP_DIV,
                                                  node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1}, node_constant_integer(8)),
                                                  node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 5}, node_constant_integer(2))),
                                       node_paren(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 9},
                                                  node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 12}, OP_ADD,
                                                             node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 10}, node_constant_integer(2)),
                                                             node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 14}, node_constant_integer(2))))),
      },
      // Test 11
      {
          // IN: "100 / (2 + 3) * atan2(2, 5^EC)"
          // AST "mult(divide(100,paren(add(2,3))),atan2(2,pow(5,EC)))"
          // = 13.37107
          .input = "100 / (2 + 3) * atan2(2, 5^EC)",
          .expectedResult = 13.37107,
          .expressionTree = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 15}, OP_MUL,
                                       node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 5}, OP_DIV,
                                                  node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1}, node_constant_integer(100)),
                                                  node_paren(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 7},
                                                             node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 10}, OP_ADD,
                                                                        node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 8}, node_constant_integer(2)),
                                                                        node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 12}, node_constant_integer(3))))),
                                       node_func(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 17}, node_func_buildin(FT_ATAN2, test11ArgsList1))),
      },
      // Test 12
      {
          .input = "10 + 5 / 2",
          .expectedResult = 12.5,
          .expressionTree = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 4}, OP_ADD,
                                       node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1}, node_constant_integer(10)),
                                       node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 8}, OP_DIV,
                                                  node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 6}, node_constant_integer(5)),
                                                  node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 10}, node_constant_integer(2)))),
      },
      // Test 13
      {
          .input = "3 + 4 * 2 / (1 - 5) ^ 2 ^ 3",
          .expectedResult = 3.00012,
          .expressionTree = node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 3}, OP_ADD,
                                       node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 1}, node_constant_integer(3)),
                                       node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 11}, OP_DIV,
                                                  node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 7}, OP_MUL,
                                                             node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 5}, node_constant_integer(4)),
                                                             node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 9}, node_constant_integer(2))),
                                                  node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 21}, OP_POW,
                                                             node_paren(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 13},
                                                                        node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 16}, OP_SUB,
                                                                                   node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 14}, node_constant_integer(1)),
                                                                                   node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 18}, node_constant_integer(5)))),
                                                             node_binop(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 25}, OP_POW,
                                                                        node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 23}, node_constant_integer(2)),
                                                                        node_constant(&ctx.arenaPersistent, (line_pos_t){.row = 1, .col = 27}, node_constant_integer(3)))))),
      },
  };

  bool testsResult = execute_tests(&ctx, &vs, tests, ARRAY_LEN(tests), verbose);

  eval_context_free(&ctx);

  return testsResult;
}

bool system_test_run(const command_t *self, const char *programName, int argc, char **argv)
{
  bool verbose = false;
  bool help = false;

  void *c = flag_c_new(programName);
  flag_c_bool_var(c, &help, "h", false, "Print this help message");
  flag_c_bool_var(c, &verbose, "v", NULL, "Execute all tests with verbose logging");

  if (!flag_c_parse(c, argc, argv))
  {
    print_command_usage(stderr, self, programName, c);
    flag_c_print_error(c, stderr);
    return false;
  }

  argc = flag_c_rest_argc(c);
  argv = flag_c_rest_argv(c);

  if (help)
  {
    print_command_usage(stdout, self, programName, c);
    return true;
  }

  if (argc != 0)
  {
    print_command_usage(stderr, self, programName, c);
    fprintf(stderr, "ERROR: Too many parameters given\n");
    return false;
  }

  flag_c_free(c);

  const char *input =
      "test = 2 * 2 + a\n"
      "testList = [10*0.5, 20, 30] # List test\n"
      "= testList\n"
      "= [10*0.5, 20, 30]\n"
      "#      This is a comment!     \n"
      "# Another comment.\n"
      "a = 2 ^ 2 + func(20, 10, 5)\n"
      "atan2(x,y,z) = test * 20 * x + 10 * y - 5 * z\n"
      "PI = test * 20\n"
      "func(x,y,z) = 1 * x + 2 * y - 3 * z\n"
      "# A test function.\n"
      "testFunc(s) = 10 + PI * s\n"
      "# Below are all expressions which should get evaluated.\n"
      "= (func(1+1, 2+2, 3+3) * test + 10 + (PI * 2)) + testFunc(a + (PI ^ 2))\n"
      "= 1 + ((test) / (2 * sqrt((PI ^ 2) + (3 ^ 2))) - 2) * (2 + 2) + atan2(5, 10) - func(10+5, PI, a)\n"
      "= 10 + 20 * PI\n"
      "#            Test   ";

  eval_context_t ctx = {0};

  if (verbose)
  {
    printf("Given input:\n");
    printf("##################\n");
    printf("%s\n", input);
    printf("##################\n");
    printf("\n");
  }

  tokenizer_t tokenizer = tokenizer_execute_cstr(&ctx.arenaPersistent, input);
  if (tokenizer.isError)
  {
    eval_context_free(&ctx);
    return false;
  }

  if (verbose)
  {
    tokenizer_print(&tokenizer);
    printf("\n");
  }

  lexer_t lexer = lexer_execute(&ctx.arenaPersistent, &tokenizer);
  if (lexer.isError)
  {
    eval_context_free(&ctx);
    return false;
  }

  if (verbose)
  {
    lexer_print(&lexer);
    printf("\n");
  }

  parser_t parser = parser_execute(&ctx.arenaPersistent, &lexer, true);

  if (verbose)
  {
    print_parser(&ctx, &parser, true, true, false);
    printf("\n");
  }

  parser_eval(&ctx, &parser);

  // Cleanup
  eval_context_free(&ctx);
  return true;
}

int main(int argc, char **argv)
{
  char *programName = flag_shift_args(&argc, &argv);

  // TODO: Rethink! Store only the current program name without path: './bin/PROGRAM_NAME' -> 'PROGRAM_NAME'
  // cstr_chop_till_last_delim(&programName, '/');

  if (argc <= 0)
  {
    print_available_commands(stderr, programName, false);
    fprintf(stderr, "\n");
    fprintf(stderr, "ERROR: No command is provided!\n");
    return 0;
  }

  const char *command_name = flag_shift_args(&argc, &argv);

  for (size_t i = 0; i < ARRAY_LEN(commands); ++i)
  {
    command_t *c = &commands[i];
    if (strcmp(command_name, c->name) == 0)
      return !c->run(c, programName, argc, argv);
  }

  print_available_commands(stderr, programName, false);

  fprintf(stderr, "\n");
  fprintf(stderr, "ERROR: Unknown command `%s`\n", command_name);

  return 1;
}
