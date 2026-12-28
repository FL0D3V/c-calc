#ifndef _PARSER_H_
#define _PARSER_H_

#include "lexer.h"

#define G_ERROR_NAME "\033[31mERROR\033[0m"
#define G_ERROR(message) PRINT_ERROR(G_ERROR_NAME, message)

#define S_ERROR_NAME "\033[31mSEMANTIC-ERROR\033[0m"
#define S_ERROR_EX(linePos, message, arg) PRINT_LINE_ERROR_EX(S_ERROR_NAME, linePos, message, arg)
#define S_ERROR(linePos, message) PRINT_LINE_ERROR(S_ERROR_NAME, linePos, message)
#define S_ERROR_SS(linePos, message, ss) PRINT_LINE_ERROR_SS(S_ERROR_NAME, linePos, message, ss)
#define S_ERROR_SV(linePos, message, sv) PRINT_LINE_ERROR_SV(S_ERROR_NAME, linePos, message, sv)

#define E_ERROR_NAME "\033[31mEVALUATION-ERROR\033[0m"
#define E_ERROR_EX(linePos, message, arg) PRINT_LINE_ERROR_EX(E_ERROR_NAME, linePos, message, arg)
#define E_ERROR(linePos, message) PRINT_LINE_ERROR(E_ERROR_NAME, linePos, message)
#define E_ERROR_SS_2(linePos, message, ss, arg) PRINT_LINE_ERROR_SS_2(E_ERROR_NAME, linePos, message, ss, arg)
#define E_ERROR_SS(linePos, message, ss) PRINT_LINE_ERROR_SS(E_ERROR_NAME, linePos, message, ss)

// Just for debug printing token data.
#define DEBUG_PRINT_TOK_EX_2(tok, idx, d) printf("DEPTH(%zu), TOKEN(%zu) = %s\n", d, idx, tokenTypeNames[(tok)->type])
#define DEBUG_PRINT_TOK_EX_1(tok, idx) printf("TOKEN(%zu) = %s\n", idx, tokenTypeNames[(tok)->type])
#define DEBUG_PRINT_TOK(tok) printf("TOKEN = %s\n", tokenTypeNames[(tok)->type])

#define _PRINT_DEPTH_SPACES(indented, depth) \
  PRINT_DEPTH_SPACES(indented, depth, "\033[32m:  \033[0m")

#ifndef CALL_STACK_MAX_RECURSION_DEPTH
#define CALL_STACK_MAX_RECURSION_DEPTH (size_t)1024
#endif

#ifndef CALL_STACK_MAX_RECURSION_PRINT_DEPTH
#define CALL_STACK_MAX_RECURSION_PRINT_DEPTH (size_t)10
#endif

bool _contains_equals(lexer_t *lexer, token_t *current, size_t pos)
{
  (void)lexer;
  (void)pos;
  return tok_is_specific_literal(current, CLT_EQUALS);
}

typedef struct node node_t;

typedef enum
{
  NT_EXPR_HEADER,
  NT_UNARY,
  NT_POSTFIX,
  NT_TERNARY,
  NT_RANGE_OP,
  NT_CONSTANT,
  NT_BINOP,
  NT_FUNCTION,
  NT_PAREN,

  NT_COUNT
} e_node_type;

static_assert(NT_COUNT == 9, "Amount of node-types has changed!");

const char *nodeTypeNames[NT_COUNT] = {
    [NT_EXPR_HEADER] = "header",
    [NT_UNARY] = "unary",
    [NT_POSTFIX] = "postfix",
    [NT_TERNARY] = "ternary",
    [NT_RANGE_OP] = "list-range",
    [NT_CONSTANT] = "constant",
    [NT_BINOP] = "operator",
    [NT_FUNCTION] = "function",
    [NT_PAREN] = "paren",
};

typedef struct
{
  e_operator_type type;
  node_t *lhs;
  node_t *rhs;
} node_binop_t;

typedef struct
{
  node_t **items;
  size_t capacity;
  size_t count;
} node_func_args_t;

void node_func_args_append(arena_t *arena, node_func_args_t *args, node_t *arg)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(args);
  ASSERT_NULL(arg);
  arena_da_append(arena, args, arg);
}

bool node_func_args_emtpy(node_func_args_t *args)
{
  ASSERT_NULL(args);
  return args->count == 0;
}

node_t *node_func_args_at(node_func_args_t *args, size_t index)
{
  ASSERT_NULL(args);
  assert(index < args->count);
  return args->items[index];
}

typedef union
{
  e_function_type buildinFunc;
  string_slice_t variableName;
  // TODO: Maybe add a third type for lambda functions.
} u_func_node_as;

typedef enum
{
  FN_BUILDIN_FUNC,
  FN_VARIABLE,

  FN_COUNT
} e_func_node_type;

static_assert(FN_COUNT == 2, "Amount of func-node-types has changed!");

const char *funcNodeTypeNames[FN_COUNT] = {
    [FN_BUILDIN_FUNC] = "Buildin-Function",
    [FN_VARIABLE] = "Variable",
};

typedef struct
{
  e_func_node_type type;
  u_func_node_as as;
  node_func_args_t args;
} node_func_t;

node_func_t node_func_buildin(e_function_type type, node_func_args_t args)
{
  return (node_func_t){
      .type = FN_BUILDIN_FUNC,
      .as.buildinFunc = type,
      .args = args,
  };
}

node_func_t node_func_variable(string_slice_t val, node_func_args_t args)
{
  return (node_func_t){
      .type = FN_VARIABLE,
      .as.variableName = val,
      .args = args,
  };
}

typedef struct
{
  node_t *child;
} node_paren_t;

typedef enum
{
  CVT_BOOLEAN,
  CVT_INTEGER,
  CVT_FLOAT,
  CVT_LIST,
  // CVT_MATRIX
  // ...

  CVT_COUNT,
} e_constant_value_type;

static_assert(CVT_COUNT == 4, "Amount of constant-value-types has changed!");

const char *constantValueTypeNames[CVT_COUNT] = {
    [CVT_BOOLEAN] = "Boolean",
    [CVT_INTEGER] = "Integer",
    [CVT_FLOAT] = "Float",
    [CVT_LIST] = "List",
};

bool const_val_type_is_number(e_constant_value_type type)
{
  return type == CVT_INTEGER || type == CVT_FLOAT;
}

typedef struct
{
  node_t **items;
  size_t count;
  size_t capacity;
} list_constant_value_t;

void list_const_val_append(arena_t *arena, list_constant_value_t *list, node_t *value)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(list);
  ASSERT_NULL(value);
  arena_da_append(arena, list, value);
}

bool list_const_val_empty(list_constant_value_t *list)
{
  ASSERT_NULL(list);
  return list->count == 0;
}

node_t *list_const_val_at(list_constant_value_t *list, size_t index)
{
  ASSERT_NULL(list);
  assert(!list_const_val_empty(list));
  assert(index < list->count);
  return list->items[index];
}

typedef union
{
  bool boolean;
  int64_t integerValue;  // TODO: Maybe implement big-number
  double64_t floatValue; // TODO: Maybe implement big-number
  list_constant_value_t list;
  // TODO: Add these constant value types:
  // - Matrix -> mat_new([2, 3], [1, 2, 3, 4, 5, 6]) or mat_new(2, 3, [1, 2, 3, 4, 5, 6]) -> range & values
  // - Lambda-Function -> Example: "x => 10 + x ^ 2"
  // - ...
} u_constant_value_as;

typedef struct
{
  e_constant_value_type type;
  u_constant_value_as as;
} constant_value_t;

typedef union
{
  constant_value_t value;
  e_math_constant_type buildinConstant;
  string_slice_t variableName;
} u_const_node_as;

typedef enum
{
  CN_VALUE,
  CN_BUILDIN_CONST,
  CN_VARIABLE,

  CN_COUNT
} e_const_node_type;

static_assert(CN_COUNT == 3, "Amount of const-node-types has changed!");

const char *constNodeTypeNames[CN_COUNT] = {
    [CN_VALUE] = "Value",
    [CN_BUILDIN_CONST] = "Math-Constant",
    [CN_VARIABLE] = "Variable",
};

typedef struct
{
  e_const_node_type type;
  u_const_node_as as;
} node_const_t;

constant_value_t constant_value_boolean(bool value)
{
  constant_value_t constant = {
      .type = CVT_BOOLEAN,
      .as.boolean = value,
  };
  return constant;
}

constant_value_t constant_value_integer(int64_t value)
{
  constant_value_t constant = {
      .type = CVT_INTEGER,
      .as.integerValue = value,
  };
  return constant;
}

constant_value_t constant_value_float(double64_t value)
{
  constant_value_t constant = {
      .type = CVT_FLOAT,
      .as.floatValue = value,
  };
  return constant;
}

constant_value_t constant_value_list(list_constant_value_t value)
{
  constant_value_t constant = {
      .type = CVT_LIST,
      .as.list = value,
  };
  return constant;
}

node_const_t base_node_constant(constant_value_t value)
{
  return (node_const_t){
      .type = CN_VALUE,
      .as.value = value,
  };
}

node_const_t node_constant_boolean(bool value)
{
  constant_value_t constant = constant_value_boolean(value);
  return base_node_constant(constant);
}

node_const_t node_constant_integer(int64_t value)
{
  constant_value_t constant = constant_value_integer(value);
  return base_node_constant(constant);
}

node_const_t node_constant_float(double64_t value)
{
  constant_value_t constant = constant_value_float(value);
  return base_node_constant(constant);
}

node_const_t node_constant_list(list_constant_value_t value)
{
  constant_value_t constant = constant_value_list(value);
  return base_node_constant(constant);
}

node_const_t node_constant_buildin_const(e_math_constant_type val)
{
  return (node_const_t){
      .type = CN_BUILDIN_CONST,
      .as.buildinConstant = val,
  };
}

node_const_t node_constant_variable(string_slice_t val)
{
  return (node_const_t){
      .type = CN_VARIABLE,
      .as.variableName = val,
  };
}

typedef enum
{
  NU_PLUS,
  NU_MINUS,
  NU_BOOL_NOT,
  NU_BIT_NOT,

  NU_COUNT,
} e_node_unary_type;

static_assert(NU_COUNT == 4, "Amount of node-unary-types has changed!");

const char *nodeUnaryTypeNames[NU_COUNT] = {
    [NU_PLUS] = "plus",
    [NU_MINUS] = "minus",
    [NU_BOOL_NOT] = "bool-not",
    [NU_BIT_NOT] = "bit-not",
};

void print_unary_type_name(e_node_unary_type type)
{
  printf("%s-%s", nodeTypeNames[NT_UNARY], nodeUnaryTypeNames[type]);
}

typedef struct
{
  e_node_unary_type type;
  node_t *child;
} node_unary_t;

typedef enum
{
  NP_FACULTY,
  NP_LIST_AT_INDEX,

  NP_COUNT,
} e_node_postfix_type;

static_assert(NP_COUNT == 2, "Amount of node-postfix-types has changed!");

const char *nodePostfixTypeNames[NP_COUNT] = {
    [NP_FACULTY] = "faculty",
    [NP_LIST_AT_INDEX] = "list-at-index",
};

void print_postfix_type_name(e_node_postfix_type type)
{
  printf("%s-%s", nodeTypeNames[NT_POSTFIX], nodePostfixTypeNames[type]);
}

typedef struct
{
  e_node_postfix_type type;
  node_t *listIndex;
  node_t *child;
} node_postfix_t;

typedef struct
{
  node_t *condition;
  node_t *trueBranch;
  node_t *falseBranch;
} node_ternary_t;

typedef struct
{
  node_t *start;
  node_t *end;
  node_t *step;
} node_range_op_t;

typedef struct
{
  string_view_t input;
  node_t *child;
} node_expression_header_t;

typedef union
{
  node_expression_header_t exprHeader;
  node_const_t constant;
  node_unary_t unary;
  node_postfix_t postfix;
  node_ternary_t ternary;
  node_range_op_t rangeOp;
  node_binop_t binop;
  node_paren_t paren;
  node_func_t func;
} u_node_as;

struct node
{
  e_node_type type;
  line_pos_t pos;
  u_node_as as;
};

node_t *base_node(arena_t *arena, line_pos_t pos, e_node_type type)
{
  ASSERT_NULL(arena);
  assert(type < NT_COUNT);
  node_t *newNode = (node_t *)arena_alloc(arena, sizeof(node_t));
  memset(newNode, 0, sizeof(*newNode));
  if (!newNode)
    return NULL;
  *newNode = (node_t){
      .type = type,
      .pos = pos,
  };
  return newNode;
}

node_t *node_expr_header(arena_t *arena, line_pos_t pos, string_view_t input, node_t *child)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(child);
  node_t *node = base_node(arena, pos, NT_EXPR_HEADER);
  if (!node)
    return NULL;
  node->as.exprHeader = (node_expression_header_t){
      .input = input,
      .child = child,
  };
  return node;
}

node_t *node_unary(arena_t *arena, line_pos_t pos, e_node_unary_type type, node_t *child)
{
  ASSERT_NULL(arena);
  assert(type < NU_COUNT);
  ASSERT_NULL(child);
  node_t *node = base_node(arena, pos, NT_UNARY);
  if (!node)
    return NULL;
  node->as.unary = (node_unary_t){
      .type = type,
      .child = child,
  };
  return node;
}

node_t *base_node_postfix(arena_t *arena, line_pos_t pos, e_node_postfix_type type, node_t *child, node_t *listIndex)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(child);
  node_t *node = base_node(arena, pos, NT_POSTFIX);
  if (!node)
    return NULL;
  node->as.postfix = (node_postfix_t){
      .type = type,
      .child = child,
      .listIndex = listIndex,
  };
  return node;
}

node_t *node_postfix_faculty(arena_t *arena, line_pos_t pos, node_t *child)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(child);
  node_t *node = base_node_postfix(arena, pos, NP_FACULTY, child, NULL);
  return node;
}

node_t *node_postfix_list_index(arena_t *arena, line_pos_t pos, node_t *child, node_t *listIndex)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(child);
  ASSERT_NULL(listIndex);
  node_t *node = base_node_postfix(arena, pos, NP_LIST_AT_INDEX, child, listIndex);
  return node;
}

node_t *node_ternary(arena_t *arena, line_pos_t pos, node_t *condition, node_t *trueBranch, node_t *falseBranch)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(condition);
  ASSERT_NULL(trueBranch);
  ASSERT_NULL(falseBranch);
  node_t *node = base_node(arena, pos, NT_TERNARY);
  if (!node)
    return NULL;
  node->as.ternary = (node_ternary_t){
      .condition = condition,
      .trueBranch = trueBranch,
      .falseBranch = falseBranch,
  };
  return node;
}

node_t *node_range_op(arena_t *arena, line_pos_t pos, node_t *start, node_t *end, node_t *step)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(start);
  ASSERT_NULL(end);
  node_t *node = base_node(arena, pos, NT_RANGE_OP);
  if (!node)
    return NULL;
  node->as.rangeOp = (node_range_op_t){
      .start = start,
      .end = end,
      // Can be null depending on if the user specified a specific step size. Else it will be 1 or -1 depending on the direction specified.
      .step = step,
  };
  return node;
}

node_t *node_constant(arena_t *arena, line_pos_t pos, node_const_t constant)
{
  ASSERT_NULL(arena);
  node_t *node = base_node(arena, pos, NT_CONSTANT);
  if (!node)
    return NULL;
  node->as.constant = constant;
  return node;
}

node_t *node_binop(arena_t *arena, line_pos_t pos, e_operator_type type, node_t *lhs, node_t *rhs)
{
  ASSERT_NULL(arena);
  assert(type < OP_COUNT);
  ASSERT_NULL(lhs);
  ASSERT_NULL(rhs);
  node_t *node = base_node(arena, pos, NT_BINOP);
  if (!node)
    return NULL;
  node->as.binop = (node_binop_t){
      .type = type,
      .lhs = lhs,
      .rhs = rhs,
  };
  return node;
}

node_t *node_func(arena_t *arena, line_pos_t pos, node_func_t function)
{
  ASSERT_NULL(arena);
  node_t *node = base_node(arena, pos, NT_FUNCTION);
  if (!node)
    return NULL;
  node->as.func = function;
  return node;
}

node_t *node_paren(arena_t *arena, line_pos_t pos, node_t *child)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(child);
  node_t *node = base_node(arena, pos, NT_PAREN);
  if (!node)
    return NULL;
  node->as.paren = (node_paren_t){
      .child = child,
  };
  return node;
}

typedef struct
{
  // Each indivually defined function argument name like "x, y, z", or "a1, a2, a3", ...
  // These are locally available in the given expression as variable symbols.
  // They will be replaced with the corresponding values when the function is called.
  string_slice_t *items;
  size_t capacity;
  size_t count;
} node_func_definition_args_t;

void node_func_def_args_append(arena_t *arena, node_func_definition_args_t *funcArgs, string_slice_t arg)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(funcArgs);
  arena_da_append(arena, funcArgs, arg);
}

bool node_func_def_args_empty(node_func_definition_args_t *args)
{
  ASSERT_NULL(args);
  return args->count == 0;
}

string_slice_t *node_func_def_args_at(node_func_definition_args_t *args, size_t index)
{
  ASSERT_NULL(args);
  assert(index < args->count);
  return &args->items[index];
}

bool node_func_def_args_check_name_used(node_func_definition_args_t *funcArgs, string_slice_t *argName)
{
  for (size_t i = 0; i < funcArgs->count; ++i)
  {
    if (ss_compare(argName, node_func_def_args_at(funcArgs, i)))
      return true;
  }
  return false;
}

typedef struct
{
  // The name of the constant variable. With this name the variable can be called in an expression.
  string_slice_t name;
  // The assigned expression tree to this variable
  node_t *expression;
  // The cached final evalued value used for avoiding evaluation of the same variable multiple times. This will store the final value.
  // TODO: When the expression gets invalidated/changed, this value must be reset back to NULL so that the constant-evaluation sets it again with the new value!
  node_t *cachedExpression;
} node_constant_definition_t;

typedef struct
{
  // The name of the function. With this name the function can be called in an expression.
  string_slice_t name;
  // A list of function argument names, which can be used, when using these symbols in the expression.
  node_func_definition_args_t args;
  // The assigned expression tree to this variable
  node_t *expression;
} node_function_definition_t;

typedef struct
{
  node_t **items;
  size_t count;
  size_t capacity;
} function_argument_expression_stack_t;

bool node_function_argument_expression_stack_empty(function_argument_expression_stack_t *stack)
{
  ASSERT_NULL(stack);
  return stack->count == 0;
}

node_t *node_function_argument_expression_stack_at(function_argument_expression_stack_t *stack, size_t index)
{
  ASSERT_NULL(stack);
  assert(!node_function_argument_expression_stack_empty(stack));
  assert(index < stack->count);
  return stack->items[index];
}

node_t *node_function_argument_expression_stack_current(function_argument_expression_stack_t *stack)
{
  ASSERT_NULL(stack);
  assert(!node_function_argument_expression_stack_empty(stack));
  return node_function_argument_expression_stack_at(stack, stack->count - 1);
}

void node_function_argument_expression_stack_push(arena_t *arena, function_argument_expression_stack_t *stack, node_t *value)
{
  ASSERT_NULL(stack);
  ASSERT_NULL(value);
  arena_da_append(arena, stack, value);
}

void node_function_argument_expression_stack_pop(function_argument_expression_stack_t *stack)
{
  ASSERT_NULL(stack);
  assert(!node_function_argument_expression_stack_empty(stack));
  stack->count--;
}

typedef struct
{
  // The name of the function to which this function argument variable belongs to.
  string_slice_t funcName;
  // The argument variable name. With this the variable can be called in an expression.
  string_slice_t argName;
  // Here will all values be stored for recursive function calls.
  function_argument_expression_stack_t valueStack;
} node_function_arg_definition_t;

typedef union
{
  node_constant_definition_t varDef;
  node_function_definition_t funcDef;
  node_function_arg_definition_t funcArgDef;
} u_node_variable_as;

typedef enum
{
  // Just a constant variable definition. This means it evaluates directly down to a constant value like a math constant.
  NV_CONST_VARIABLE_DEFINITION,
  // A function definition. This means it will have at least one argument, which can be used in the assined expression.
  NV_FUNCTION_DEFINITION,
  // Defines an argument from a function. Stores the function-name and the argument name.
  NV_FUNCTION_ARG_DEFINITION,

  // Count of variable names.
  NV_COUNT
} e_node_variable_type;

static_assert(NV_COUNT == 3, "Amount of variable-node-types has changed!");

const char *nodeVariableTypeNames[NV_COUNT] = {
    [NV_CONST_VARIABLE_DEFINITION] = "Constant-Definition",
    [NV_FUNCTION_DEFINITION] = "Function-Definition",
    [NV_FUNCTION_ARG_DEFINITION] = "Function-Argument-Definition",
};

typedef struct
{
  e_node_variable_type type;
  u_node_variable_as as;
} node_variable_t;

node_t *try_get_node_variable_expression(node_variable_t *var)
{
  ASSERT_NULL(var);

  switch (var->type)
  {
  case NV_CONST_VARIABLE_DEFINITION:
    // TODO: Rethink! Maybe return the cached-value here directly if set, but this can change printing behavior when printing the variables after something which uses this var was evaluated.
    // TODO: Rethink! Maybe just check in the eval constant node function if the cached value was already set and then early return with this value.
    // return var->as.varDef.cachedExpression ? var->as.varDef.cachedExpression : var->as.varDef.expression;
    return var->as.varDef.expression;
  case NV_FUNCTION_DEFINITION:
    return var->as.funcDef.expression;
  case NV_FUNCTION_ARG_DEFINITION:
  {
    function_argument_expression_stack_t *valStack = &var->as.funcArgDef.valueStack;
    if (node_function_argument_expression_stack_empty(valStack))
      return NULL;
    return node_function_argument_expression_stack_current(valStack);
  }
  case NV_COUNT:
  default:
    UNREACHABLE("Invalid node-variable-type!");
  }
}

node_variable_t base_node_variable(e_node_variable_type type)
{
  return (node_variable_t){
      .type = type,
  };
}

node_variable_t node_variable_constant(string_slice_t varName, node_t *value)
{
  ASSERT_NULL(value);
  node_variable_t var = base_node_variable(NV_CONST_VARIABLE_DEFINITION);
  var.as.varDef = (node_constant_definition_t){
      .name = varName,
      .expression = value,
  };
  return var;
}

node_variable_t node_variable_function(string_slice_t varName, node_func_definition_args_t funcArgs, node_t *value)
{
  ASSERT_NULL(value);
  node_variable_t var = base_node_variable(NV_FUNCTION_DEFINITION);
  var.as.funcDef = (node_function_definition_t){
      .name = varName,
      .args = funcArgs,
      .expression = value,
  };
  return var;
}

node_variable_t node_variable_func_arg(string_slice_t funcName, string_slice_t argName)
{
  node_variable_t var = base_node_variable(NV_FUNCTION_ARG_DEFINITION);
  var.as.funcArgDef = (node_function_arg_definition_t){
      .funcName = funcName,
      .argName = argName,
      .valueStack = {0},
  };
  return var;
}

typedef struct
{
  node_variable_t *items;
  size_t capacity;
  size_t count;
} node_variable_store_t;

typedef enum
{
  FVM_ALL,
  FVM_CONST,
  FVM_FUNC,
  FVM_FUNC_ARG,

  FVM_COUNT
} e_find_var_mode;

static_assert(FVM_COUNT == 4, "Amount of find-node-var-modes has changed!");

typedef enum
{
  CSI_GLOBAL_VAR,
  CSI_FUNC_DEF_VAR,
  CSI_FUNC_VAR,
  CSI_FUNC_ARG_VAR,

  CSI_COUNT,
} e_vs_call_stack_item_type;

static_assert(CSI_COUNT == 4, "Amount of vs-call-stack-item-types has changed!");

const char *vsCallStackItemTypeNames[CSI_COUNT] = {
    [CSI_GLOBAL_VAR] = "GLOBAL-VALUE",
    [CSI_FUNC_DEF_VAR] = "FUNCTION-DEFINITION",
    [CSI_FUNC_VAR] = "FUNCTION-CALL",
    [CSI_FUNC_ARG_VAR] = "FUNCTION-ARGUMENT",
};

typedef struct
{
  e_vs_call_stack_item_type type;
  string_view_t name;
  size_t count;
} vs_call_stack_recursion_depth_counter_item_t;

typedef struct
{
  vs_call_stack_recursion_depth_counter_item_t *items;
  size_t count;
  size_t capacity;
} vs_call_stack_recursion_depth_counter_t;

vs_call_stack_recursion_depth_counter_item_t *vs_call_stack_recursion_depth_counter_item_at(vs_call_stack_recursion_depth_counter_t *counter, size_t index)
{
  ASSERT_NULL(counter);
  assert(index < counter->count);
  return &counter->items[index];
}

vs_call_stack_recursion_depth_counter_item_t *vs_find_call_stack_recursion_depth_counter_item(vs_call_stack_recursion_depth_counter_t *counter, e_vs_call_stack_item_type type, string_view_t name)
{
  ASSERT_NULL(counter);
  for (size_t i = 0; i < counter->count; ++i)
  {
    vs_call_stack_recursion_depth_counter_item_t *item = vs_call_stack_recursion_depth_counter_item_at(counter, i);
    if (item->type == type &&
        item->name.length == name.length &&
        strncmp(item->name.value, name.value, item->name.length) == 0)
      return item;
  }
  return NULL;
}

bool vs_call_stack_recursion_depth_counter_can_push_ex(vs_call_stack_recursion_depth_counter_item_t *item, size_t maxDepth)
{
  ASSERT_NULL(item);
  if (item->count + 1 > maxDepth)
    return false;
  return true;
}

bool vs_call_stack_recursion_depth_counter_can_push(vs_call_stack_recursion_depth_counter_item_t *item)
{
  ASSERT_NULL(item);
  return vs_call_stack_recursion_depth_counter_can_push_ex(item, CALL_STACK_MAX_RECURSION_DEPTH);
}

bool vs_call_stack_recursion_depth_counter_push(arena_t *arena, vs_call_stack_recursion_depth_counter_t *counter, e_vs_call_stack_item_type type, string_view_t name)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(counter);
  vs_call_stack_recursion_depth_counter_item_t *item = vs_find_call_stack_recursion_depth_counter_item(counter, type, name);
  if (!item)
  {
    vs_call_stack_recursion_depth_counter_item_t newItem = {
        .type = type,
        .name = name,
        .count = 1,
    };
    arena_da_append(arena, counter, newItem);
    return true;
  }
  if (!vs_call_stack_recursion_depth_counter_can_push(item))
    return false;
  item->count++;
  return true;
}

bool vs_call_stack_recursion_depth_counter_pop(vs_call_stack_recursion_depth_counter_t *counter, e_vs_call_stack_item_type type, string_view_t name)
{
  ASSERT_NULL(counter);
  vs_call_stack_recursion_depth_counter_item_t *item = vs_find_call_stack_recursion_depth_counter_item(counter, type, name);
  if (!item || item->count == 0)
    return false;
  item->count--;
  return true;
}

typedef struct
{
  e_vs_call_stack_item_type type;
  string_slice_t *value;
} vs_call_stack_item_t;

typedef struct
{
  vs_call_stack_item_t *items;
  size_t count;
  size_t capacity;
  vs_call_stack_recursion_depth_counter_t recursionDepthCounter;
} vs_call_stack_t;

bool vs_empty(node_variable_store_t *vs);
void vs_variable_push(arena_t *a, node_variable_store_t *vs, node_variable_t var);
void vs_variable_pop_ex(node_variable_store_t *vs, size_t count);
node_variable_t *vs_variable_pop(node_variable_store_t *vs);
node_variable_t *vs_at(node_variable_store_t *vs, size_t index);

bool vs_call_stack_empty(vs_call_stack_t *stack);
vs_call_stack_item_t *vs_call_stack_at(vs_call_stack_t *stack, size_t index);
vs_call_stack_item_t *vs_call_stack_current(vs_call_stack_t *stack);
bool vs_call_stack_push(arena_t *arena, vs_call_stack_t *stack, string_slice_t *value, e_vs_call_stack_item_type type);
bool vs_call_stack_can_pop(vs_call_stack_t *stack);
void vs_call_stack_pop(vs_call_stack_t *stack);
bool vs_call_stack_item_check(vs_call_stack_item_t *item, e_vs_call_stack_item_type type, string_slice_t *name);
bool vs_call_stack_name_exists(vs_call_stack_t *stack, string_slice_t *name, e_vs_call_stack_item_type type);
bool vs_call_stack_item_depth_check_valid_ex(vs_call_stack_t *stack, e_vs_call_stack_item_type type, string_slice_t *name, size_t maxDepth);
bool vs_call_stack_item_depth_check_valid(vs_call_stack_t *stack, e_vs_call_stack_item_type type, string_slice_t *name);
void print_vs_call_stack(vs_call_stack_t *stack);

node_variable_t *vs_find_variable_ex(node_variable_store_t *vs, string_slice_t *name, string_slice_t *funcName, e_find_var_mode mode);
node_variable_t *vs_find_variable(node_variable_store_t *vs, string_slice_t *name, string_slice_t *funcName);

bool vs_variable_name_exists_ex(node_variable_store_t *vs, string_slice_t *name, string_slice_t *funcName, e_find_var_mode mode);
bool vs_variable_name_exists(node_variable_store_t *vs, string_slice_t *name, string_slice_t *funcName);

bool vs_check_variable_name_errors(node_variable_store_t *vs, string_slice_t *name, string_slice_t *funcName, line_pos_t linePos);
string_slice_t *vs_get_variable_name(node_variable_t *variable);
void vs_push_func_args(arena_t *arena, node_variable_store_t *vs, node_function_definition_t *varFuncDef, node_func_args_t *funcArgs);
void vs_pop_func_args(node_variable_store_t *vs, node_function_definition_t *varFuncDef);
node_variable_t *vs_find_variable_func_arg(node_variable_store_t *vs, string_slice_t *name, vs_call_stack_t *callStack);

bool vs_empty(node_variable_store_t *vs)
{
  ASSERT_NULL(vs);
  return vs->count == 0;
}

void vs_variable_push(arena_t *a, node_variable_store_t *vs, node_variable_t var)
{
  ASSERT_NULL(a);
  ASSERT_NULL(vs);
  arena_da_append(a, vs, var);
}

void vs_variable_pop_ex(node_variable_store_t *vs, size_t count)
{
  ASSERT_NULL(vs);
  vs->count -= count;
}

node_variable_t *vs_variable_pop(node_variable_store_t *vs)
{
  ASSERT_NULL(vs);
  return &vs->items[vs->count--];
}

node_variable_t *vs_at(node_variable_store_t *vs, size_t index)
{
  ASSERT_NULL(vs);
  if (vs_empty(vs))
    return NULL;
  assert(index < vs->count);
  return &(vs)->items[index];
}

void vs_push_constant_variable(arena_t *arena, node_variable_store_t *vs, string_slice_t varName, node_t *expression)
{
  // Create and add a new constant variable.
  node_variable_t constantVar = node_variable_constant(varName, expression);
  vs_variable_push(arena, vs, constantVar);
}

void vs_push_function_variable(arena_t *arena, node_variable_store_t *vs, string_slice_t funcName, node_func_definition_args_t funcArgs, node_t *expression)
{
  // Create and add the function variable.
  node_variable_t funcVar = node_variable_function(funcName, funcArgs, expression);
  vs_variable_push(arena, vs, funcVar);

  // Create the function argument links.
  for (size_t i = 0; i < funcArgs.count; ++i)
  {
    string_slice_t *argName = node_func_def_args_at(&funcArgs, i);
    node_variable_t funcArg = node_variable_func_arg(funcName, *argName);
    vs_variable_push(arena, vs, funcArg);
  }
}

bool vs_call_stack_empty(vs_call_stack_t *stack)
{
  ASSERT_NULL(stack);
  return stack->count == 0;
}

vs_call_stack_item_t *vs_call_stack_at(vs_call_stack_t *stack, size_t index)
{
  ASSERT_NULL(stack);
  if (vs_call_stack_empty(stack))
    return NULL;
  assert(index < stack->count);
  return &stack->items[index];
}

vs_call_stack_item_t *vs_call_stack_current(vs_call_stack_t *stack)
{
  ASSERT_NULL(stack);
  return vs_call_stack_at(stack, stack->count - 1);
}

bool vs_call_stack_push(arena_t *arena, vs_call_stack_t *stack, string_slice_t *value, e_vs_call_stack_item_type type)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(stack);

  vs_call_stack_item_t item = {
      .type = type,
      .value = value,
  };

  arena_da_append(arena, stack, item);

  string_view_t name = string_view_new(ss_get_current_ptr(value), value->len - ss_current_cursor(value));

  return vs_call_stack_recursion_depth_counter_push(arena, &stack->recursionDepthCounter, type, name);
}

bool vs_call_stack_can_pop(vs_call_stack_t *stack)
{
  ASSERT_NULL(stack);
  return !vs_call_stack_empty(stack);
}

void vs_call_stack_pop(vs_call_stack_t *stack)
{
  ASSERT_NULL(stack);
  assert(vs_call_stack_can_pop(stack));

  vs_call_stack_item_t *item = vs_call_stack_current(stack);

  string_view_t name = string_view_new(ss_get_current_ptr(item->value), item->value->len - ss_current_cursor(item->value));

  vs_call_stack_recursion_depth_counter_pop(&stack->recursionDepthCounter, item->type, name);

  stack->count--;
}

bool vs_call_stack_item_check(vs_call_stack_item_t *item, e_vs_call_stack_item_type type, string_slice_t *name)
{
  ASSERT_NULL(item);
  ASSERT_NULL(name);
  if (item->type == type && ss_compare(name, item->value))
    return true;
  return false;
}

bool vs_call_stack_name_exists(vs_call_stack_t *stack, string_slice_t *name, e_vs_call_stack_item_type type)
{
  ASSERT_NULL(stack);
  ASSERT_NULL(name);

  for (size_t i = 0; i < stack->count; ++i)
  {
    vs_call_stack_item_t *item = vs_call_stack_at(stack, stack->count - 1 - i);

    if (vs_call_stack_item_check(item, type, name))
      return true;
  }

  return false;
}

vs_call_stack_recursion_depth_counter_item_t *vs_get_call_stack_depth_counter_item(vs_call_stack_t *stack, e_vs_call_stack_item_type type, string_slice_t *name)
{
  ASSERT_NULL(stack);
  ASSERT_NULL(name);

  string_view_t nameInternal = string_view_new(ss_get_current_ptr(name), name->len - ss_current_cursor(name));

  vs_call_stack_recursion_depth_counter_item_t *item = vs_find_call_stack_recursion_depth_counter_item(
      &stack->recursionDepthCounter,
      type,
      nameInternal);

  return item;
}

bool vs_call_stack_item_depth_check_valid_ex(vs_call_stack_t *stack, e_vs_call_stack_item_type type, string_slice_t *name, size_t maxDepth)
{
  ASSERT_NULL(stack);
  ASSERT_NULL(name);

  vs_call_stack_recursion_depth_counter_item_t *item = vs_get_call_stack_depth_counter_item(stack, type, name);
  if (!item)
    return true;

  return vs_call_stack_recursion_depth_counter_can_push_ex(item, maxDepth);
}

bool vs_call_stack_item_depth_check_valid(vs_call_stack_t *stack, e_vs_call_stack_item_type type, string_slice_t *name)
{
  ASSERT_NULL(stack);
  ASSERT_NULL(name);

  vs_call_stack_recursion_depth_counter_item_t *item = vs_get_call_stack_depth_counter_item(stack, type, name);
  if (!item)
    return true;

  return vs_call_stack_recursion_depth_counter_can_push(item);
}

void print_vs_call_stack(vs_call_stack_t *stack)
{
  ASSERT_NULL(stack);

  printf("Printing Call-Stack:\n");

  if (stack->count == 0)
  {
    printf("Call-Stack is empty!\n");
    return;
  }

  for (size_t i = 0; i < stack->count; ++i)
  {
    vs_call_stack_item_t *curr = vs_call_stack_at(stack, i);

    printf("STACK(%zu): VALUE='" SS_FMT "', TYPE=%s\n", i, SS_ARG(curr->value), vsCallStackItemTypeNames[curr->type]);
  }
}

node_variable_t *vs_find_variable_ex(node_variable_store_t *vs, string_slice_t *name, string_slice_t *funcName, e_find_var_mode mode)
{
  ASSERT_NULL(vs);
  ASSERT_NULL(name);
  assert(mode < FVM_COUNT);

  for (size_t i = 0; i < vs->count; ++i)
  {
    node_variable_t *curr = vs_at(vs, i);

    switch (mode)
    {
    case FVM_ALL:
    {
      switch (curr->type)
      {
      case NV_CONST_VARIABLE_DEFINITION:
      {
        if (funcName)
          continue;

        if (ss_compare(name, &curr->as.varDef.name))
          return curr;
      }
      break;
      case NV_FUNCTION_DEFINITION:
      {
        if (funcName)
          continue;

        if (ss_compare(name, &curr->as.funcDef.name))
          return curr;
      }
      break;
      case NV_FUNCTION_ARG_DEFINITION:
      {
        if (!funcName)
          continue;

        if (ss_compare(funcName, &curr->as.funcArgDef.funcName) &&
            ss_compare(name, &curr->as.funcArgDef.argName))
          return curr;
      }
      break;
      case NV_COUNT:
      default:
        UNREACHABLE("Invalid node-variable-type!");
      }
    }
    break;
    case FVM_CONST:
    {
      if (funcName)
        continue;

      if (curr->type == NV_CONST_VARIABLE_DEFINITION)
        if (ss_compare(name, &curr->as.varDef.name))
          return curr;
    }
    break;
    case FVM_FUNC:
    {
      if (funcName)
        continue;

      if (curr->type == NV_FUNCTION_DEFINITION)
        if (ss_compare(name, &curr->as.funcDef.name))
          return curr;
    }
    break;
    case FVM_FUNC_ARG:
    {
      if (!funcName)
        continue;

      if (curr->type == NV_FUNCTION_ARG_DEFINITION)
        if (ss_compare(funcName, &curr->as.funcArgDef.funcName) &&
            ss_compare(name, &curr->as.funcArgDef.argName))
          return curr;
    }
    break;
    case FVM_COUNT:
    default:
      UNREACHABLE("Invalid find-var-mode!");
    }
  }

  return NULL;
}

node_variable_t *vs_find_variable(node_variable_store_t *vs, string_slice_t *name, string_slice_t *funcName)
{
  ASSERT_NULL(vs);
  ASSERT_NULL(name);

  return vs_find_variable_ex(vs, name, funcName, FVM_ALL);
}

bool vs_variable_name_exists_ex(node_variable_store_t *vs, string_slice_t *name, string_slice_t *funcName, e_find_var_mode mode)
{
  ASSERT_NULL(vs);
  ASSERT_NULL(name);

  node_variable_t *v = vs_find_variable_ex(vs, name, funcName, mode);
  return v != NULL;
}

bool vs_variable_name_exists(node_variable_store_t *vs, string_slice_t *name, string_slice_t *funcName)
{
  ASSERT_NULL(vs);
  ASSERT_NULL(name);

  return vs_variable_name_exists_ex(vs, name, funcName, FVM_ALL);
}

bool vs_check_variable_name_used_internal_errors(string_slice_t *varName, line_pos_t linePos)
{
  if (ss_is_math_constant(varName))
  {
    S_ERROR_SS(linePos, "Variable name '" SS_FMT "' overlaps with a buildin math-constant!", varName);
    return true;
  }

  if (ss_is_function_type(varName))
  {
    S_ERROR_SS(linePos, "Variable name '" SS_FMT "' overlaps with a buildin function!", varName);
    return true;
  }

  return false;
}

bool vs_check_variable_name_errors(node_variable_store_t *vs, string_slice_t *name, string_slice_t *funcName, line_pos_t linePos)
{
  ASSERT_NULL(vs);
  ASSERT_NULL(name);

  if (vs_variable_name_exists(vs, name, funcName))
  {
    S_ERROR_SS(linePos, "Variable '" SS_FMT "' exists already!", name);
    return false;
  }

  if (vs_check_variable_name_used_internal_errors(name, linePos))
    return false;

  return true;
}

string_slice_t *vs_get_variable_name(node_variable_t *variable)
{
  ASSERT_NULL(variable);

  switch (variable->type)
  {
  case NV_CONST_VARIABLE_DEFINITION:
    return &variable->as.varDef.name;
  case NV_FUNCTION_DEFINITION:
    return &variable->as.funcDef.name;
  case NV_FUNCTION_ARG_DEFINITION:
    return &variable->as.funcArgDef.argName;
  case NV_COUNT:
  default:
    UNREACHABLE("Invalid node-variable-type!");
  }
}

node_function_arg_definition_t *vs_get_func_arg_var(node_variable_store_t *vs, string_slice_t *funcName, string_slice_t *argName)
{
  ASSERT_NULL(vs);
  ASSERT_NULL(funcName);
  ASSERT_NULL(argName);

  node_variable_t *argVar = vs_find_variable_ex(vs, argName, funcName, FVM_FUNC_ARG);

  ASSERT_NULL(argVar);

  return &argVar->as.funcArgDef;
}

void vs_push_func_args(arena_t *arena, node_variable_store_t *vs, node_function_definition_t *varFuncDef, node_func_args_t *funcArgs)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(varFuncDef);
  ASSERT_NULL(funcArgs);
  assert(varFuncDef->args.count == funcArgs->count);

  for (size_t i = 0; i < varFuncDef->args.count; ++i)
  {
    node_function_arg_definition_t *argVar = vs_get_func_arg_var(vs, &varFuncDef->name, &varFuncDef->args.items[i]);
    node_function_argument_expression_stack_push(arena, &argVar->valueStack, funcArgs->items[i]);
  }
}

void vs_pop_func_args(node_variable_store_t *vs, node_function_definition_t *varFuncDef)
{
  ASSERT_NULL(vs);
  ASSERT_NULL(varFuncDef);

  for (size_t i = 0; i < varFuncDef->args.count; ++i)
  {
    node_function_arg_definition_t *argVar = vs_get_func_arg_var(vs, &varFuncDef->name, &varFuncDef->args.items[i]);
    assert(!node_function_argument_expression_stack_empty(&argVar->valueStack));
    node_function_argument_expression_stack_pop(&argVar->valueStack);
  }
}

node_variable_t *vs_find_variable_func_arg(node_variable_store_t *vs, string_slice_t *name, vs_call_stack_t *callStack)
{
  ASSERT_NULL(vs);
  ASSERT_NULL(name);
  ASSERT_NULL(callStack);

  for (size_t csi = 0; csi < callStack->count; ++csi)
  {
    vs_call_stack_item_t *currentCallStackItem = vs_call_stack_at(callStack, callStack->count - 1 - csi);

    for (size_t vsi = 0; vsi < vs->count; ++vsi)
    {
      node_variable_t *currentVariable = vs_at(vs, vsi);

      if (currentVariable->type != NV_FUNCTION_ARG_DEFINITION)
        continue;

      if (ss_compare(currentCallStackItem->value, &currentVariable->as.funcArgDef.funcName) &&
          ss_compare(name, &currentVariable->as.funcArgDef.argName) &&
          currentCallStackItem->type == CSI_FUNC_DEF_VAR)
        return currentVariable;
    }
  }

  return NULL;
}

typedef struct
{
  node_t **items;
  size_t count;
  size_t capacity;
} node_expressions_list_t;

bool node_exprs_empty(node_expressions_list_t *exprs)
{
  ASSERT_NULL(exprs);
  return exprs->count == 0;
}

node_t *node_exprs_at(node_expressions_list_t *exprs, size_t index)
{
  ASSERT_NULL(exprs);
  assert(index < exprs->count);

  return exprs->items[index];
}

void node_exprs_add(arena_t *arena, node_expressions_list_t *result, node_t *node)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(result);
  ASSERT_NULL(node);

  arena_da_append(arena, result, node);
}

typedef struct
{
  node_variable_store_t vs;
  node_expressions_list_t exprs;
} parser_t;

bool parser_contains_variables(parser_t *parser)
{
  ASSERT_NULL(parser);
  return parser->vs.count > 0;
}

bool parser_contains_expressions(parser_t *parser)
{
  ASSERT_NULL(parser);
  return parser->exprs.count > 0;
}

typedef struct
{
  constant_value_t value;
  bool isError;
} ast_eval_res_t;

ast_eval_res_t ast_eval_res_success(constant_value_t val)
{
  return (ast_eval_res_t){
      .value = val,
      .isError = false,
  };
}

ast_eval_res_t ast_eval_res_error()
{
  return (ast_eval_res_t){
      .value = constant_value_integer(0),
      .isError = true,
  };
}

// Variable parsing
bool try_parse_const_variable(node_variable_store_t *vs, arena_t *arena, lexer_t *lexer, bool *isError);
bool try_parse_func_variable(node_variable_store_t *vs, arena_t *arena, lexer_t *lexer, bool *isError);
void print_variables(arena_t *arena, node_variable_store_t *vs, bool showValue, bool indented, bool printNewLineBetween);

// Expression parsing
node_t *try_parse_constant(arena_t *arena, lexer_t *lexer);
node_t *try_parse_unary(arena_t *arena, lexer_t *lexer, size_t *stackSize, bool *isError);
node_t *try_parse_postfix(arena_t *arena, lexer_t *lexer, size_t *stackSize, node_t *child, bool *isError);
node_t *try_parse_paren(arena_t *arena, lexer_t *lexer, size_t *stackSize, bool *isError);
node_t *try_parse_func(arena_t *arena, lexer_t *lexer, size_t *stackSize, bool *isError);
node_t *try_parse_list(arena_t *arena, lexer_t *lexer, size_t *stackSize, bool *isError);
node_t *try_parse_primary(arena_t *arena, lexer_t *lexer, size_t *stackSize, bool *isError);
node_t *try_parse_range_op(arena_t *arena, lexer_t *lexer, size_t *stackSize, line_pos_t pos, node_t *start, e_operator_type opType, bool *isError);
node_t *try_parse_ternary_statement(arena_t *arena, lexer_t *lexer, size_t *stackSize, line_pos_t pos, node_t *statement, e_operator_type opType, bool *isError);
node_t *try_parse_binop(arena_t *arena, lexer_t *lexer, size_t *stackSize, e_precedence minPrecedence, bool *isError);
node_t *try_parse_expression_base(arena_t *arena, lexer_t *lexer, size_t *stackSize, bool *isError);
node_t *try_parse_expression_without_equals(arena_t *arena, lexer_t *lexer, bool *isError);
node_t *try_parse_expression_with_equals(arena_t *arena, lexer_t *lexer, bool *isError);
bool try_parse_expression(node_expressions_list_t *exprs, arena_t *arena, lexer_t *lexer, bool *isError, bool usePrefixEqualsSign);
parser_t parser_execute_ex(arena_t *arena, lexer_t *lexer, node_variable_store_t *vs, bool usePrefixEqualsSign);
parser_t parser_execute(arena_t *arena, lexer_t *lexer, bool usePrefixEqualsSign);

// Parser result
void node_print_result(arena_t *arena, node_variable_store_t *vs, node_t *root);
void parser_eval(arena_t *arena, parser_t *parser);
void print_node_ex(arena_t *arena, node_variable_store_t *vs, node_t *node, bool indented, size_t depth, vs_call_stack_t *callStack);
void print_node(arena_t *arena, node_variable_store_t *vs, node_t *root, bool indented);
void print_node_simple(arena_t *arena, node_t *node, bool indented);
void print_expressions(arena_t *arena, node_variable_store_t *vs, node_expressions_list_t *exprs, bool indented, bool printNewLineBetween);
void print_parser(arena_t *arena, parser_t *parser, bool indented, bool showVariableValues, bool printNewLineBetween);

// Expression evaluation
constant_value_t node_constant_to_value(arena_t *arena, node_variable_store_t *vs, node_t *node, vs_call_stack_t *callStack, bool *isError);
node_t *ast_eval_binop(arena_t *arena, node_variable_store_t *vs, line_pos_t pos, node_t *lhs, node_t *rhs, e_operator_type op, vs_call_stack_t *callStack);
node_t *ast_eval_buildin_func(arena_t *arena, node_variable_store_t *vs, line_pos_t pos, e_function_type ft, node_func_args_t *args, vs_call_stack_t *callStack);
node_t *ast_eval_ex(arena_t *arena, node_variable_store_t *vs, node_t *expr, vs_call_stack_t *callStack);
ast_eval_res_t ast_eval(arena_t *arena, node_variable_store_t *vs, node_t *expr);

typedef struct
{
  const char *input;
  double64_t expectedResult;
  bool shouldFail;
  node_t *expressionTree;
} node_test_t;

bool handle_test_result(arena_t *arena, node_test_t *test, const char *name, ast_eval_res_t *evalResult);
bool execute_test(arena_t *arena, node_variable_store_t *vs, node_test_t *test, bool verbose, bool indented);
bool execute_tests(arena_t *arena, node_variable_store_t *vs, node_test_t *tests, size_t totalTests, bool verbose);

bool try_parse_const_variable(node_variable_store_t *vs, arena_t *arena, lexer_t *lexer, bool *isError)
{
  ASSERT_NULL(vs);
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));

  if (*isError ||
      !lex_at_start_of_line(lexer) ||
      !lex_contains_in_current_line(lexer, _contains_equals))
    return false;

  token_t *varNameTok = lex_current(lexer);

  if (!lex_current_is(lexer, TT_SYMBOL))
    return false;

  if (!lex_can_peek(lexer))
    return false;

  lex_seek(lexer);

  if (lex_at_end(lexer) || lex_current_not_specific_literal(lexer, CLT_EQUALS))
    return false;

  if (!lex_can_peek(lexer))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "After a variable-assignment must be an expression!");
    return false;
  }

  lex_seek(lexer);

  if (lex_at_end(lexer))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Invalid constant-variable definition!");
    return false;
  }

  size_t stackSize = 0;
  node_t *expression = try_parse_expression_base(arena, lexer, &stackSize, isError);
  assert(stackSize == 0);

  if (!expression || *isError)
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected an expression after a variable-assignment!");
    return false;
  }

  // Checks if the variable name is already used
  if (!vs_check_variable_name_errors(vs, &varNameTok->as.symbol, NULL, varNameTok->pos))
  {
    *isError = true;
    return false;
  }

  // Create and add a new variable.
  vs_push_constant_variable(arena, vs, varNameTok->as.symbol, expression);

  return true;
}

bool func_arg_name_valid(node_variable_store_t *vs, string_slice_t *funcName, node_func_definition_args_t *funcArgs, string_slice_t *argName, line_pos_t linePos)
{
  ASSERT_NULL(vs);
  ASSERT_NULL(funcName);
  ASSERT_NULL(funcArgs);
  ASSERT_NULL(argName);

  // Checks if the name is the function name.
  if (ss_compare(argName, funcName))
  {
    S_ERROR_SS(linePos, "Argument-Name '" SS_FMT "' can't have the same name as the function-definition!", argName);
    return false;
  }

  // Checks if the name is already used in the func args. Very important!
  if (node_func_def_args_check_name_used(funcArgs, argName))
  {
    S_ERROR_SS(linePos, "Argument-Name '" SS_FMT "' already used in function-definition!", argName);
    return false;
  }

  return true;
}

bool try_parse_func_variable(node_variable_store_t *vs, arena_t *arena, lexer_t *lexer, bool *isError)
{
  ASSERT_NULL(vs);
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));

  if (*isError ||
      !lex_at_start_of_line(lexer) ||
      !lex_contains_in_current_line(lexer, _contains_equals))
    return false;

  token_t *funcNameTok = lex_current(lexer);

  if (!lex_current_is(lexer, TT_SYMBOL))
    return false;

  if (!lex_can_peek(lexer))
    return false;

  lex_seek(lexer);

  if (lex_at_end(lexer) || lex_current_not_specific_paren(lexer, PT_OPAREN))
    return false;

  if (!lex_can_peek(lexer))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected at least one function-argument name!");
    return false;
  }

  node_func_definition_args_t funcArgs = {0};
  token_t *lastTok = NULL;

  do
  {
    lex_seek(lexer);

    // Just a function call not definition.
    if ((!lastTok && lex_current_is_specific_literal(lexer, CLT_COMMA)) ||
        (lastTok && tok_is_specific_literal(lastTok, CLT_COMMA) && lex_current_is_specific_literal(lexer, CLT_COMMA)))
    {
      *isError = true;
      S_ERROR(lex_current_line_pos(lexer), "Expected an argument-name!");
      return false;
    }

    // This propably lets the function call parser handle the problem.
    if (lex_at_end(lexer))
      return false;

    // Parse arg name.
    if (lex_current_is(lexer, TT_SYMBOL))
    {
      token_t *argNameTok = lex_current(lexer);

      // Check if function argument is already used.
      if (!func_arg_name_valid(vs, &funcNameTok->as.symbol, &funcArgs, &argNameTok->as.symbol, argNameTok->pos))
      {
        *isError = true;
        return false;
      }

      // Checks if the name is in the variable stack or is a buildin constant or function.
      if (vs_check_variable_name_used_internal_errors(&argNameTok->as.symbol, argNameTok->pos))
        return false;

      // Add the argument if valid.
      node_func_def_args_append(arena, &funcArgs, argNameTok->as.symbol);
    }
    // Continue to next arg name.
    else if (lex_current_is_specific_literal(lexer, CLT_COMMA))
      continue;
    // End arg name parsing.
    else if (lex_current_is_specific_paren(lexer, PT_CPAREN))
      break;
    else
    {
      // Maybe its a function call and the value is f.e. a number.
      return false;
    }

    lastTok = lex_current(lexer);
  } while (!lex_at_end(lexer));

  if (lastTok && tok_is_specific_literal(lastTok, CLT_COMMA))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected an argument-name!");
    return false;
  }

  if (lex_at_end(lexer) || lex_current_not_specific_paren(lexer, PT_CPAREN))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected a closing paren, then an assignment and then an expression!");
    return false;
  }

  if (node_func_def_args_empty(&funcArgs))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected at least one function-argument!");
    return false;
  }

  if (!lex_can_peek(lexer))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Invalid function-definition! Expected at least an assignment and then an expression.");
    return false;
  }

  lex_seek(lexer);

  if (lex_at_end(lexer) || lex_current_not_specific_literal(lexer, CLT_EQUALS))
    return false;

  if (!lex_can_peek(lexer))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "After a variable-assignment must be an expression!");
    return false;
  }

  lex_seek(lexer);

  if (lex_at_end(lexer))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Invalid function-variable definition!");
    return false;
  }

  size_t stackSize = 0;
  node_t *expression = try_parse_expression_base(arena, lexer, &stackSize, isError);
  assert(stackSize == 0);

  if (!expression || *isError)
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected an expression after a function-definition!");
    return false;
  }

  // Checks if the variable name is already used
  if (!vs_check_variable_name_errors(vs, &funcNameTok->as.symbol, NULL, funcNameTok->pos))
  {
    *isError = true;
    return false;
  }

  vs_push_function_variable(arena, vs, funcNameTok->as.symbol, funcArgs, expression);

  return true;
}

void print_variables(arena_t *arena, node_variable_store_t *vs, bool showValue, bool indented, bool printNewLineBetween)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);

  if (vs_empty(vs))
  {
    printf("No variables found.\n");
    return;
  }

  vs_call_stack_t callStack = {0};

  printf("Printing variables (%zu):\n", vs->count);

  for (size_t i = 0; i < vs->count; ++i)
  {
    node_variable_t *variable = vs_at(vs, i);

    switch (variable->type)
    {
    case NV_CONST_VARIABLE_DEFINITION:
    {
      printf("\033[35m" SS_FMT "\033[0m", SS_ARG(&variable->as.varDef.name));

      vs_call_stack_push(arena, &callStack, &variable->as.varDef.name, CSI_GLOBAL_VAR);
    }
    break;
    case NV_FUNCTION_DEFINITION:
    {
      printf("\033[35m" SS_FMT "\033[0m", SS_ARG(&variable->as.funcDef.name));
      printf("(");
      for (size_t i = 0; i < variable->as.funcDef.args.count; ++i)
      {
        printf("\033[34m" SS_FMT "\033[0m", SS_ARG(&variable->as.funcDef.args.items[i]));
        if (i < variable->as.funcDef.args.count - 1)
          printf(", ");
      }
      printf(")");

      vs_call_stack_push(arena, &callStack, &variable->as.funcDef.name, CSI_FUNC_DEF_VAR);
    }
    break;
    case NV_FUNCTION_ARG_DEFINITION:
    {
      printf("\033[35m" SS_FMT "\033[0m"
             "::"
             "\033[34m" SS_FMT "\033[0m",
             SS_ARG(&variable->as.funcArgDef.funcName),
             SS_ARG(&variable->as.funcArgDef.argName));
    }
    break;
    case NV_COUNT:
    default:
      UNREACHABLE("Invalid variable-type!");
    }

    node_t *varExpression = try_get_node_variable_expression(variable);

    if (showValue && varExpression)
    {
      printf(" ->%s", indented ? "\n" : " ");
      print_node_ex(arena, vs, varExpression, indented, 1, &callStack);
    }

    printf("\n");

    if (vs_call_stack_can_pop(&callStack))
      vs_call_stack_pop(&callStack);

    assert(callStack.count == 0);

    if (printNewLineBetween && i < vs->count - 1)
      printf("\n");
  }
}

node_t *try_parse_constant(arena_t *arena, lexer_t *lexer)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  assert(lex_is_valid(lexer));

  if (lex_at_end(lexer))
    return NULL;

  token_t *constantStartToken = lex_current(lexer);

  bool found = false;
  node_const_t constant = {0};

  if (lex_current_is(lexer, TT_NUMBER))
  {
    switch (constantStartToken->as.number.type)
    {
    case NVT_INTEGER:
      constant = node_constant_integer(constantStartToken->as.number.as.integerNumber);
      break;
    case NVT_FLOAT:
      constant = node_constant_float(constantStartToken->as.number.as.floatNumber);
      break;
    case NVT_COUNT:
    default:
      UNREACHABLE("Invalid number-value-type!");
    }

    found = true;
  }
  else if (lex_current_is_math_constant(lexer))
  {
    // Checks if the symbol is a valid buildin math constant name.
    e_math_constant_type mc = ss_to_math_constant(&constantStartToken->as.symbol);
    if (mc == MC_INVALID)
      UNREACHABLE("Math-Constant-Type not implemented!");

    constant = node_constant_buildin_const(mc);
    found = true;
  }
  else if (lex_current_is(lexer, TT_SYMBOL))
  {
    constant = node_constant_variable(constantStartToken->as.symbol);
    found = true;
  }

  if (!found)
    return NULL;

  lex_seek(lexer);

  return node_constant(arena, constantStartToken->pos, constant);
}

node_t *try_parse_unary(arena_t *arena, lexer_t *lexer, size_t *stackSize, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(stackSize);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));

  if (*isError || lex_at_end(lexer))
    return NULL;

  if (lex_current_not(lexer, TT_OPERATOR) && lex_current_not(lexer, TT_SINGLE_VALUE_OPERATOR))
    return NULL;

  token_t *unaryStartToken = lex_current(lexer);

  e_node_unary_type type = NU_COUNT;

  if (lex_current_is_specific_operator(lexer, OP_ADD))
    type = NU_PLUS;
  else if (lex_current_is_specific_operator(lexer, OP_SUB))
    type = NU_MINUS;
  else if (lex_current_is_specific_single_value_operator(lexer, SVO_EXCLAMATION_MARK))
    type = NU_BOOL_NOT;
  else if (lex_current_is_specific_single_value_operator(lexer, SVO_BIT_NOT))
    type = NU_BIT_NOT;
  else
  {
    *isError = true;
    S_ERROR_SV(lex_current_line_pos(lexer), "'" SV_FMT "' is an invalid unary operator!", &unaryStartToken->in);
    return NULL;
  }

  if (!lex_can_peek(lexer))
  {
    *isError = true;
    S_ERROR(lex_last_line_pos(lexer), "Expected an expression after a unary operator!");
    return NULL;
  }

  lex_seek(lexer);

  if (lex_at_end(lexer))
  {
    *isError = true;
    S_ERROR(lex_last_line_pos(lexer), "Expected an expression after a unary operator!");
    return NULL;
  }

  if (lex_current_is_unary_operator(lexer))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Nested unary operators are not allowed!");
    return NULL;
  }

  // Not try_parse_primary(), because unary-operators bind a bit less than exponents in math.
  node_t *child = try_parse_binop(arena, lexer, stackSize, BP_UNARY, isError);
  if (!child || *isError)
  {
    *isError = true;
    return NULL;
  }

  assert(type != NU_COUNT);

  return node_unary(arena, unaryStartToken->pos, type, child);
}

node_t *try_parse_postfix(arena_t *arena, lexer_t *lexer, size_t *stackSize, node_t *child, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(stackSize);
  ASSERT_NULL(child);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));

  if (*isError)
    return NULL;

  if (lex_at_end(lexer))
    return child;

  node_t *resultNode = child;

  // TODO: Maybe implement postfix function calls for variable/lambda function calls
  //       with (arg1, arg2, ...) left/child must then be the variable/lambda.
  //       Would then parse probably a ternary type with a value of "argument_tuple" or something like that.
  //       When evaluating this, check if the child is a constant type of CVT_LAMBDA,
  //       then execute the function call with the arguments of the "argument_tuple".

  // Allows for parsing multiple postfix operators in a row which allows:
  // - testList![2]
  // - [10, 5, 3, 2]![2] = 6
  while (!lex_at_end(lexer))
  {
    token_t *postfixStartToken = lex_current(lexer);

    if (lex_current_is_specific_single_value_operator(lexer, SVO_EXCLAMATION_MARK))
      resultNode = node_postfix_faculty(arena, postfixStartToken->pos, resultNode);
    else if (lex_current_is_specific_paren(lexer, PT_OBRACKET))
    {
      if (!lex_can_peek(lexer))
      {
        *isError = true;
        S_ERROR(lex_last_line_pos(lexer), "Expected a list index!");
        return NULL;
      }

      lex_seek(lexer);

      if (lex_at_end(lexer))
      {
        *isError = true;
        S_ERROR(lex_last_line_pos(lexer), "Expected a list index!");
        return NULL;
      }

      if (lex_current_is_specific_paren(lexer, PT_CBRACKET))
      {
        *isError = true;
        S_ERROR(lex_current_line_pos(lexer), "Expected a the list index!");
        return NULL;
      }

      (*stackSize)++;
      node_t *listIndexNode = try_parse_expression_base(arena, lexer, stackSize, isError);
      if (!listIndexNode || *isError)
      {
        *isError = true;
        (*stackSize)--;
        return NULL;
      }
      (*stackSize)--;

      if (lex_at_end(lexer))
      {
        *isError = true;
        S_ERROR(lex_last_line_pos(lexer), "Expected a closing bracket!");
        return NULL;
      }

      if (lex_current_not_specific_paren(lexer, PT_CBRACKET))
      {
        *isError = true;
        S_ERROR(lex_current_line_pos(lexer), "Expected a closing bracket!");
        return NULL;
      }

      resultNode = node_postfix_list_index(arena, postfixStartToken->pos, resultNode, listIndexNode);
    }
    else
      return resultNode;

    ASSERT_NULL(resultNode);

    lex_seek(lexer);
  }

  ASSERT_NULL(resultNode);

  return resultNode;
}

node_t *try_parse_paren(arena_t *arena, lexer_t *lexer, size_t *stackSize, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(stackSize);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));

  if (*isError || lex_at_end(lexer))
    return NULL;

  if (!lex_current_is_specific_paren(lexer, PT_OPAREN))
    return NULL;

  token_t *tokOParen = lex_current(lexer);

  if (!lex_can_peek(lexer))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected an expression after an open paren!");
    return NULL;
  }

  lex_seek(lexer);

  if (lex_at_end(lexer))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected an expression after an open paren!");
    return NULL;
  }

  ++(*stackSize);
  node_t *child = try_parse_expression_base(arena, lexer, stackSize, isError);
  if (!child)
  {
    *isError = true;
    --(*stackSize);
    return NULL;
  }
  --(*stackSize);

  if (lex_at_end(lexer) || lex_current_not_specific_paren(lexer, PT_CPAREN))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected a closing paren!");
    return NULL;
  }

  lex_seek(lexer);

  return node_paren(arena, tokOParen->pos, child);
}

node_t *try_parse_func(arena_t *arena, lexer_t *lexer, size_t *stackSize, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(stackSize);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));

  if (*isError || lex_at_end(lexer))
    return NULL;

  if (lex_current_not(lexer, TT_SYMBOL))
    return NULL;

  token_t *funcNameTok = lex_current(lexer);

  if (!lex_can_peek(lexer))
    return NULL;

  lex_seek(lexer);

  // Maybe its just a variable.
  if (lex_at_end(lexer) || lex_current_not_specific_paren(lexer, PT_OPAREN))
  {
    lex_revert_seek(lexer);
    return NULL;
  }

  if (!lex_can_peek(lexer))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected at least one function argument!");
    return NULL;
  }

  node_func_args_t argsList = {0};
  token_t *lastTok = NULL;

  do
  {
    lex_seek(lexer);

    if (lex_at_end(lexer))
    {
      *isError = true;
      S_ERROR(lex_current_line_pos(lexer), "Expected a valid function!");
      return NULL;
    }

    if (!lastTok && lex_current_is_specific_literal(lexer, CLT_COMMA))
    {
      *isError = true;
      S_ERROR(lex_current_line_pos(lexer), "Expected a function argument!");
      return NULL;
    }

    if (lastTok && tok_is_specific_literal(lastTok, CLT_COMMA) && lex_current_is_specific_literal(lexer, CLT_COMMA))
    {
      *isError = true;
      S_ERROR(lex_current_line_pos(lexer), "Expected a function argument!");
      return NULL;
    }

    if (lastTok && lex_current_is_specific_paren(lexer, PT_CPAREN) && tok_is_specific_literal(lastTok, CLT_COMMA))
    {
      *isError = true;
      S_ERROR(lex_current_line_pos(lexer), "Expected a function argument!");
      return NULL;
    }

    if (!lastTok && lex_current_is_specific_paren(lexer, PT_CPAREN))
    {
      *isError = true;
      S_ERROR(lex_current_line_pos(lexer), "Expected a function argument!");
      return NULL;
    }

    ++(*stackSize);
    node_t *arg = try_parse_expression_base(arena, lexer, stackSize, isError);
    if (!arg)
    {
      *isError = true;
      --(*stackSize);
      return NULL;
    }
    --(*stackSize);

    lastTok = lex_current(lexer);

    // Add argument to list.
    node_func_args_append(arena, &argsList, arg);
  } while (!lex_at_end(lexer) && lex_current_not_specific_paren(lexer, PT_CPAREN) && lex_current_is_specific_literal(lexer, CLT_COMMA));

  if (lex_at_end(lexer) || lex_current_not_specific_paren(lexer, PT_CPAREN))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected a closing paren!");
    return NULL;
  }

  // Checks if the symbol is a valid function name.
  node_func_t function = {0};
  e_function_type funcType = ss_to_function_type(&funcNameTok->as.symbol);
  if (funcType != FT_INVALID)
    function = node_func_buildin(funcType, argsList);
  else
    function = node_func_variable(funcNameTok->as.symbol, argsList);

  lex_seek(lexer);

  return node_func(arena, funcNameTok->pos, function);
}

node_t *try_parse_list(arena_t *arena, lexer_t *lexer, size_t *stackSize, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(stackSize);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));

  if (*isError || lex_at_end(lexer))
    return NULL;

  if (lex_current_not_specific_paren(lexer, PT_OBRACKET))
    return NULL;

  token_t *oBracketTok = lex_current(lexer);

  if (!lex_can_peek(lexer))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected at least one list item!");
    return NULL;
  }

  list_constant_value_t listConstValue = {0};
  token_t *lastTok = NULL;

  do
  {
    lex_seek(lexer);

    if (lex_at_end(lexer))
    {
      *isError = true;
      S_ERROR(lex_current_line_pos(lexer), "Expected at least one list item!");
      return NULL;
    }

    if (lex_current_is_specific_paren(lexer, PT_OBRACKET))
    {
      *isError = true;
      S_ERROR(lex_current_line_pos(lexer), "Nested lists are not allowed!");
      return NULL;
    }

    if (!lastTok && lex_current_is_specific_literal(lexer, CLT_COMMA))
    {
      *isError = true;
      S_ERROR(lex_current_line_pos(lexer), "Expected a list item!");
      return NULL;
    }

    if (lastTok && tok_is_specific_literal(lastTok, CLT_COMMA) && lex_current_is_specific_literal(lexer, CLT_COMMA))
    {
      *isError = true;
      S_ERROR(lex_current_line_pos(lexer), "Expected a list item!");
      return NULL;
    }

    if (lastTok && lex_current_is_specific_paren(lexer, PT_CBRACKET) && tok_is_specific_literal(lastTok, CLT_COMMA))
    {
      *isError = true;
      S_ERROR(lex_current_line_pos(lexer), "Expected a list item!");
      return NULL;
    }

    if (!lastTok && lex_current_is_specific_paren(lexer, PT_CBRACKET))
    {
      *isError = true;
      S_ERROR(lex_current_line_pos(lexer), "Expected a list item!");
      return NULL;
    }

    ++(*stackSize);
    node_t *arg = try_parse_expression_base(arena, lexer, stackSize, isError);
    if (!arg)
    {
      *isError = true;
      --(*stackSize);
      return NULL;
    }
    --(*stackSize);

    lastTok = lex_current(lexer);

    // Add argument to list.
    list_const_val_append(arena, &listConstValue, arg);
  } while (!lex_at_end(lexer) && lex_current_not_specific_paren(lexer, PT_CBRACKET) && lex_current_is_specific_literal(lexer, CLT_COMMA));

  if (lex_at_end(lexer) || lex_current_not_specific_paren(lexer, PT_CBRACKET))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected a closing bracket!");
    return NULL;
  }

  lex_seek(lexer);

  return node_constant(arena, oBracketTok->pos, node_constant_list(listConstValue));
}

node_t *try_parse_primary(arena_t *arena, lexer_t *lexer, size_t *stackSize, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(stackSize);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));

  if (*isError || lex_at_end(lexer))
    return NULL;

  node_t *node = NULL;

  if (!node)
    node = try_parse_paren(arena, lexer, stackSize, isError);
  if (*isError)
    return NULL;

  if (!node)
    node = try_parse_func(arena, lexer, stackSize, isError);
  if (*isError)
    return NULL;

  if (!node)
    node = try_parse_unary(arena, lexer, stackSize, isError);
  if (*isError)
    return NULL;

  if (!node)
    node = try_parse_list(arena, lexer, stackSize, isError);
  if (*isError)
    return NULL;

  if (!node)
    node = try_parse_constant(arena, lexer);

  if (node)
    node = try_parse_postfix(arena, lexer, stackSize, node, isError);
  if (*isError)
    return NULL;

  if (!node)
  {
    *isError = true;
    S_ERROR_SV(lex_current_line_pos(lexer), "Expected an expression but got: '" SV_FMT "'", &lex_current(lexer)->in);
  }

  return node;
}

node_t *try_parse_range_op(arena_t *arena, lexer_t *lexer, size_t *stackSize, line_pos_t pos, node_t *start, e_operator_type opType, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(stackSize);
  ASSERT_NULL(start);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));
  assert(opType == OP_RANGE);

  if (lex_at_end(lexer))
  {
    *isError = true;
    S_ERROR(lex_last_line_pos(lexer), "Expected the end expression!");
    return NULL;
  }

  node_t *second = try_parse_binop(arena, lexer, stackSize, next_op_prec_by_type(opType), isError);
  if (!second || *isError)
  {
    if (!*isError)
    {
      *isError = true;
      S_ERROR(lex_last_line_pos(lexer), "Expected the end expression!");
    }
    return NULL;
  }

  node_t *third = NULL;

  if (!lex_at_end(lexer) && lex_current_is_specific_operator(lexer, OP_RANGE))
  {
    lex_seek(lexer);
    third = try_parse_binop(arena, lexer, stackSize, next_op_prec_by_type(opType), isError);
    if (!third || *isError)
    {
      if (!*isError)
      {
        *isError = true;
        S_ERROR(lex_last_line_pos(lexer), "Expected the end expression!");
      }
      return NULL;
    }

    if (!lex_at_end(lexer) && lex_current_is_specific_operator(lexer, OP_RANGE))
    {
      *isError = true;
      S_ERROR(lex_last_line_pos(lexer), "Invalid range operator usage! Valid only for 'START .. END', or 'START .. STEP .. END'.");
      return NULL;
    }
  }

  if (third)
    return node_range_op(arena, pos, start, third, second);

  return node_range_op(arena, pos, start, second, third);
}

// Example: (n <= 1) ? 1 : (n * fac(n - 1))
// Example: n <= 1 ? 1 : n * fac(n - 1)
// Example: 5 > 2 ? 4 > 1 ? 5 > 7 ? 10 : 5 > 8 ? (6 > 2 ? 20 : 30) : 5 > 6 ? 40 : 50 : 7 > 2 ? 60 : 70 : 8 > 9 ? 80 : 90
node_t *try_parse_ternary_statement(arena_t *arena, lexer_t *lexer, size_t *stackSize, line_pos_t pos, node_t *statement, e_operator_type opType, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(stackSize);
  ASSERT_NULL(statement);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));
  assert(opType == OP_TERNARY);

  if (lex_at_end(lexer))
  {
    *isError = true;
    S_ERROR(lex_last_line_pos(lexer), "Expected the true branch!");
    return NULL;
  }

  ++(*stackSize);
  node_t *trueBranch = try_parse_binop(arena, lexer, stackSize, next_op_prec_by_type(opType), isError);
  if (!trueBranch || *isError)
  {
    if (!*isError)
    {
      *isError = true;
      S_ERROR(lex_last_line_pos(lexer), "Expected the true branch!");
    }
    --(*stackSize);
    return NULL;
  }
  --(*stackSize);

  if (lex_at_end(lexer))
  {
    *isError = true;
    S_ERROR(lex_last_line_pos(lexer), "Expected a colon!");
    return NULL;
  }

  if (lex_current_not_specific_literal(lexer, CLT_COLON))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected a colon!");
    return NULL;
  }

  if (!lex_can_peek(lexer))
  {
    *isError = true;
    S_ERROR(lex_last_line_pos(lexer), "Expected the false branch!");
    return NULL;
  }

  lex_seek(lexer);

  if (lex_at_end(lexer))
  {
    *isError = true;
    S_ERROR(lex_last_line_pos(lexer), "Expected the false branch!");
    return NULL;
  }

  node_t *falseBranch = try_parse_binop(arena, lexer, stackSize, next_op_prec_by_type(opType), isError);
  if (!falseBranch || *isError)
  {
    if (!*isError)
    {
      *isError = true;
      S_ERROR(lex_last_line_pos(lexer), "Expected the false branch!");
    }
    return NULL;
  }

  return node_ternary(arena, pos, statement, trueBranch, falseBranch);
}

node_t *try_parse_binop(arena_t *arena, lexer_t *lexer, size_t *stackSize, e_precedence minPrecedence, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(stackSize);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));

  if (*isError || lex_at_end(lexer))
    return NULL;

  node_t *lhs = try_parse_primary(arena, lexer, stackSize, isError);
  if (!lhs || *isError)
  {
    *isError = true;
    return NULL;
  }

  while (!lex_at_end(lexer))
  {
    token_t *opTok = lex_current(lexer);

    if (lex_current_not(lexer, TT_OPERATOR))
    {
      // The specific primary function should handle that token
      if (*stackSize != 0)
        break;

      *isError = true;
      S_ERROR_SV(lex_current_line_pos(lexer), "Expected an operator but got '" SV_FMT "'!", &opTok->in);
      return NULL;
    }

    e_operator_type opType = opTok->as.op;

    if (operatorPrecedence[opType] < minPrecedence)
      break;

    lex_seek(lexer);

    // Parse the range operator.
    if (opType == OP_RANGE)
    {
      lhs = try_parse_range_op(arena, lexer, stackSize, opTok->pos, lhs, opType, isError);
      if (!lhs || *isError)
      {
        *isError = true;
        return NULL;
      }
      continue;
    }
    else if (opType == OP_TERNARY)
    {
      lhs = try_parse_ternary_statement(arena, lexer, stackSize, opTok->pos, lhs, opType, isError);
      if (!lhs || *isError)
      {
        *isError = true;
        return NULL;
      }
      continue;
    }

    if (lex_at_end(lexer))
    {
      *isError = true;
      S_ERROR(lex_last_line_pos(lexer), "Expected an expression after the operator!");
      return NULL;
    }

    node_t *rhs = try_parse_binop(arena, lexer, stackSize, next_op_prec_by_type(opType), isError);
    if (!rhs || *isError)
    {
      if (!*isError)
      {
        *isError = true;
        S_ERROR(lex_last_line_pos(lexer), "Invalid expression!");
      }
      return NULL;
    }

    lhs = node_binop(arena, opTok->pos, opType, lhs, rhs);
  }

  return lhs;
}

node_t *try_parse_expression_base(arena_t *arena, lexer_t *lexer, size_t *stackSize, bool *isError)
{
  return try_parse_binop(arena, lexer, stackSize, 0, isError);
}

// Example input: "10 * 5 + PI"
node_t *try_parse_expression_without_equals(arena_t *arena, lexer_t *lexer, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));

  if (*isError || lex_at_end(lexer))
    return NULL;

  assert(lex_at_start_of_line(lexer));

  token_t *headerStartTok = lex_current(lexer);

  size_t stackSize = 0;
  node_t *root = try_parse_expression_base(arena, lexer, &stackSize, isError);
  assert(stackSize == 0);

  if (*isError)
    return NULL;

  if (!root || !lex_at_end(lexer))
  {
    *isError = true;
    S_ERROR_SV(lex_current_line_pos(lexer), "Unexpected token: '" SV_FMT "'", &lex_current(lexer)->in);
  }

  ASSERT_NULL(root);

  token_t *headerEndTok = lex_at(lexer, lex_current_pos(lexer) - 1);

  if (root)
  {
    string_view_t input = string_view_new(headerStartTok->in.value, headerEndTok->pos.cursor + headerEndTok->in.length - headerStartTok->pos.cursor);
    root = node_expr_header(arena, headerStartTok->pos, input, root);
  }

  return root;
}

// Example input: "= 10 * 5 + PI"
node_t *try_parse_expression_with_equals(arena_t *arena, lexer_t *lexer, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));

  if (*isError || lex_at_end(lexer))
    return NULL;

  assert(lex_at_start_of_line(lexer));

  if (!lex_current_is_specific_literal(lexer, CLT_EQUALS))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "First token must be an equals sign!");
    return NULL;
  }

  if (!lex_can_peek(lexer))
  {
    *isError = true;
    S_ERROR(lex_current_line_pos(lexer), "Expected an expression after the equals sign!");
    return NULL;
  }

  token_t *headerStartTok = lex_seek(lexer);

  size_t stackSize = 0;
  node_t *root = try_parse_expression_base(arena, lexer, &stackSize, isError);
  assert(stackSize == 0);

  if (*isError)
    return NULL;

  if (!root || !lex_at_end(lexer))
  {
    *isError = true;
    S_ERROR_SV(lex_current_line_pos(lexer), "Unexpected token: '" SV_FMT "'", &lex_current(lexer)->in);
  }

  ASSERT_NULL(root);

  token_t *headerEndTok = lex_at(lexer, lex_current_pos(lexer) - 1);

  if (root)
  {
    string_view_t input = string_view_new(headerStartTok->in.value, headerEndTok->pos.cursor + headerEndTok->in.length - headerStartTok->pos.cursor);
    root = node_expr_header(arena, headerStartTok->pos, input, root);
  }

  return root;
}

// Example input: "= 10 * 5 + PI" or "10 * 5 + PI"
bool try_parse_expression(node_expressions_list_t *exprs, arena_t *arena, lexer_t *lexer, bool *isError, bool usePrefixEqualsSign)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(exprs);
  ASSERT_NULL(isError);
  assert(lex_is_valid(lexer));

  if (*isError || lex_at_end(lexer))
    return false;

  node_t *root = NULL;

  if (usePrefixEqualsSign)
    root = try_parse_expression_with_equals(arena, lexer, isError);
  else
    root = try_parse_expression_without_equals(arena, lexer, isError);

  if (!root || *isError)
    return false;

  node_exprs_add(arena, exprs, root);

  return true;
}

parser_t parser_execute_ex(arena_t *arena, lexer_t *lexer, node_variable_store_t *vs, bool usePrefixEqualsSign)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  ASSERT_NULL(vs);
  assert(lex_is_valid(lexer));

  node_expressions_list_t exprs = {0};

  lex_reset_pos(lexer);

  while (!lex_at_eof(lexer))
  {
    bool isError = false;

    if (!try_parse_const_variable(vs, arena, lexer, &isError))
    {
      if (!isError)
      {
        lex_reset_to_start_of_line(lexer);

        if (!try_parse_func_variable(vs, arena, lexer, &isError))
        {
          if (!isError)
          {
            lex_reset_to_start_of_line(lexer);

            if (!try_parse_expression(&exprs, arena, lexer, &isError, usePrefixEqualsSign))
            {
              // Unhandled tokens or new-lines will be handled here.
              lex_seek_till_end(lexer);
            }
          }
          else
            lex_seek_till_end(lexer);
        }
      }
      else
        lex_seek_till_end(lexer);
    }

    // Seek to the next line if possible.
    if (!lex_at_eof(lexer))
      lex_seek(lexer);
  }

  assert(lex_at_eof(lexer));

  return (parser_t){
      .vs = *vs,
      .exprs = exprs,
  };
}

parser_t parser_execute(arena_t *arena, lexer_t *lexer, bool usePrefixEqualsSign)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(lexer);
  assert(lex_is_valid(lexer));

  node_variable_store_t vs = {0};

  return parser_execute_ex(arena, lexer, &vs, usePrefixEqualsSign);
}

// TODO: Put everyting inside here into ast_eval_ex() at the constant evaluation. Use this function then only for results where the constant-type is set to CN_VALUE. Every other type should throw an error because it needs to be evaluated already. This should just be a helper function to get the constant-value.
constant_value_t node_constant_to_value(arena_t *arena, node_variable_store_t *vs, node_t *node, vs_call_stack_t *callStack, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(node);
  ASSERT_NULL(callStack);
  ASSERT_NULL(isError);
  assert(node->type == NT_CONSTANT);

  if (*isError)
    return constant_value_integer(0);

  node_const_t *constant = &node->as.constant;

  switch (constant->type)
  {
  case CN_VALUE:
  {
    constant_value_t constValue = constant->as.value;

    switch (constValue.type)
    {
    case CVT_BOOLEAN:
    case CVT_INTEGER:
    case CVT_FLOAT:
      return constValue;
    case CVT_LIST:
    {
      list_constant_value_t evaluatedList = {0};
      list_constant_value_t *list = &constValue.as.list;
      assert(!list_const_val_empty(list));
      for (size_t i = 0; i < list->count; ++i)
      {
        node_t *currNode = list_const_val_at(list, i);
        ASSERT_NULL(currNode);
        node_t *evaluatedNode = ast_eval_ex(arena, vs, currNode, callStack);
        if (!evaluatedNode)
        {
          *isError = true;
          return constant_value_integer(0);
        }
        assert(evaluatedNode->type == NT_CONSTANT && evaluatedNode->as.constant.type == CN_VALUE);
        constant_value_t *evalConst = &evaluatedNode->as.constant.as.value;
        // Only numbers are allowed in lists.
        if (!const_val_type_is_number(evalConst->type))
        {
          *isError = true;
          E_ERROR(evaluatedNode->pos, "Only numbers are allowed inside lists!");
          return constant_value_integer(0);
        }
        list_const_val_append(arena, &evaluatedList, evaluatedNode);
      }
      return constant_value_list(evaluatedList);
    }
    case CVT_COUNT:
    default:
      UNREACHABLE("Invalid constant-value-type!");
    }
  }
  case CN_BUILDIN_CONST:
  {
    e_math_constant_type mc = constant->as.buildinConstant;
    if (mc == MC_INVALID)
      UNREACHABLE("Invalid math-constant-type!");

    return constant_value_float(mathConstantTypeValues[mc]);
  }
  case CN_VARIABLE:
  {
    string_slice_t *varName = &constant->as.variableName;

    node_variable_t *variable = NULL;

    // Check if the variable is a local function argument.
    if (!vs_call_stack_empty(callStack) && vs_call_stack_current(callStack)->type != CSI_FUNC_ARG_VAR)
      variable = vs_find_variable_func_arg(vs, varName, callStack);

    bool isFuncArg = variable != NULL;

    // Check if the variable is a global constant.
    if (!variable)
      variable = vs_find_variable_ex(vs, varName, NULL, FVM_CONST);

    // Check if its another type
    if (!variable)
    {
      variable = vs_find_variable_func_arg(vs, varName, callStack);
      isFuncArg = true;
    }

    if (!variable)
    {
      *isError = true;
      E_ERROR_SS(node->pos, "Variable '" SS_FMT "' not found!", varName);
      return constant_value_integer(0);
    }

    if (!isFuncArg && !vs_call_stack_item_depth_check_valid(callStack, CSI_GLOBAL_VAR, varName))
    {
      *isError = true;
      E_ERROR_SS(node->pos, "Recursion in value '" SS_FMT "' detected!", varName);
      return constant_value_integer(0);
    }

    // TODO: Early return here if the var-type is a constant-var and if the cached value was already set. No further evaluation needed.
    node_t *varExpression = try_get_node_variable_expression(variable);
    ASSERT_NULL(varExpression);

    vs_call_stack_push(arena, callStack, varName, isFuncArg ? CSI_FUNC_ARG_VAR : CSI_GLOBAL_VAR);
    node_t *resNode = ast_eval_ex(arena, vs, varExpression, callStack);
    vs_call_stack_pop(callStack);

    if (!resNode)
    {
      *isError = true;
      return constant_value_integer(0);
    }

    // TODO: When implementing arena-rewinding change the arena to the persistent arena!
    // TODO: When the expression gets invalidated/changed, this value must be reset too!
    // if (variable->type == NV_CONST_VARIABLE_DEFINITION && !variable->as.varDef.cachedExpression)
    // TODO: When the expression gets invalidated/changed, this value must be reset too!
    //   variable->as.varDef.cachedExpression = deep_copy_const_node(arena, resNode);

    constant_value_t result = node_constant_to_value(arena, vs, resNode, callStack, isError);
    if (*isError)
      return constant_value_integer(0);

    return result;
  }
  case CN_COUNT:
  default:
    UNREACHABLE("Invalid constant node type!");
  }
}

typedef enum
{
  CVDC_OK,
  CVDC_BOOLEAN_NOT_CONVERTIBLE,
  CVDC_LIST_NOT_CONVERTIBLE,
} e_constant_value_to_double_err_type;

void handle_constant_value_to_floating_point_num_error_codes(line_pos_t pos, e_constant_value_to_double_err_type error)
{
  switch (error)
  {
  case CVDC_OK:
    // No error.
    break;
  case CVDC_BOOLEAN_NOT_CONVERTIBLE:
    E_ERROR(pos, "Boolean not convertible to number!");
    break;
  case CVDC_LIST_NOT_CONVERTIBLE:
    E_ERROR(pos, "List not convertible to number!");
    break;
  default:
    UNREACHABLE("Invalid constant-operator-op-err-type!");
  }
}

double64_t constant_value_to_floating_point_num(constant_value_t constant, e_constant_value_to_double_err_type *error)
{
  ASSERT_NULL(error);
  *error = CVDC_OK;
  switch (constant.type)
  {
  case CVT_BOOLEAN:
  {
    *error = CVDC_BOOLEAN_NOT_CONVERTIBLE;
    return 0.0;
  }
  case CVT_INTEGER:
    return (double64_t)constant.as.integerValue;
  case CVT_FLOAT:
    return constant.as.floatValue;
  case CVT_LIST:
  {
    *error = CVDC_LIST_NOT_CONVERTIBLE;
    return 0.0;
  }
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

typedef enum
{
  COE_OK,
  COE_ERROR_HANDLED_IN_LIST_FUNC,
  COE_INVALID_TYPE,
  COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE,
  COE_DIV_BY_ZERO,
  COE_LISTS_NOT_EQUAL_LENGTH,
  COE_FACULTY_VALUE_MUST_BE_AN_INTEGER,
  COE_FACULTY_NOT_POSSIBLE_WITH_VALUE_SMALLER_ZERO,
  COE_FACULTY_NUMBER_OVERFLOW,
  COE_LIST_INDEX_OPERATION_ONLY_POSSIBLE_ON_LISTS,
  COE_LIST_INDEX_MUST_BE_AN_INTEGER,
  COE_LIST_INDEX_MUST_BE_GREATER_THAN_ZERO,
  COE_LIST_INDEX_OUT_OF_BOUNDS,
} e_constant_operator_op_err_type;

bool is_constant_operator_op_err_code_error(e_constant_operator_op_err_type error)
{
  return error != COE_OK;
}

void handle_constant_operator_op_error_codes_ex(line_pos_t lPos, line_pos_t rPos, e_constant_operator_op_err_type error, constant_value_t *arg)
{
  switch (error)
  {
  case COE_OK:
  case COE_ERROR_HANDLED_IN_LIST_FUNC:
    // No error.
    break;
  case COE_INVALID_TYPE:
  case COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE:
  {
    line_pos_t pos = error == COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE ? lPos : rPos;
    E_ERROR(pos, "Operation not possible with given type!");
  }
  break;
  case COE_DIV_BY_ZERO:
    E_ERROR(rPos, "Tried to divide by zero!");
    break;
  case COE_LISTS_NOT_EQUAL_LENGTH:
    E_ERROR(rPos, "Both lists must be of equal length!");
    break;
  case COE_FACULTY_VALUE_MUST_BE_AN_INTEGER:
    E_ERROR(lPos, "Faculty only possible on integer values/lists!");
    break;
  case COE_FACULTY_NOT_POSSIBLE_WITH_VALUE_SMALLER_ZERO:
    E_ERROR(lPos, "Faculty of negativ numbers doesn't exist!");
    break;
  case COE_FACULTY_NUMBER_OVERFLOW:
    if (arg)
    {
      assert(arg->type == CVT_INTEGER);
      E_ERROR_EX(lPos, "Number-Overflow! Biggest possible faculty on this machine is '" INTEGER_PRINT_FORMAT "!'", arg->as.integerValue);
    }
    else
      E_ERROR(lPos, "Number-Overflow! Max possible faculty index exceeded.");
    break;
  case COE_LIST_INDEX_OPERATION_ONLY_POSSIBLE_ON_LISTS:
    E_ERROR(lPos, "List-Index only possible on lists!");
    break;
  case COE_LIST_INDEX_MUST_BE_AN_INTEGER:
    E_ERROR(rPos, "List-Index must be a positiv integer!");
    break;
  case COE_LIST_INDEX_MUST_BE_GREATER_THAN_ZERO:
    E_ERROR(rPos, "The list-index can't be smaller than zero!");
    break;
  case COE_LIST_INDEX_OUT_OF_BOUNDS:
    E_ERROR(rPos, "List-Index was out of bounds!");
    break;
  default:
    UNREACHABLE("Invalid constant-operator-op-err-type!");
  }
}

void handle_constant_operator_op_error_codes(line_pos_t lPos, line_pos_t rPos, e_constant_operator_op_err_type error)
{
  handle_constant_operator_op_error_codes_ex(lPos, rPos, error, NULL);
}

typedef constant_value_t (*constant_value_operator_func)(arena_t *arena, line_pos_t operatorPos, constant_value_t value, e_constant_operator_op_err_type *error);

constant_value_t constant_value_list_operator(arena_t *arena, line_pos_t operatorPos, constant_value_t value, constant_value_operator_func operatorFunc, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(operatorFunc);
  ASSERT_NULL(error);
  if (*error != COE_OK)
    return constant_value_integer(0);
  if (value.type != CVT_LIST)
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  list_constant_value_t *valueList = &value.as.list;
  assert(!list_const_val_empty(valueList));
  list_constant_value_t resultList = {0};
  for (size_t i = 0; i < valueList->count; ++i)
  {
    // Value
    node_t *currNode = list_const_val_at(valueList, i);
    assert(currNode && currNode->type == NT_CONSTANT && currNode->as.constant.type == CN_VALUE);
    constant_value_t currConst = currNode->as.constant.as.value;
    // Only numbers are allowed in lists.
    assert(const_val_type_is_number(currConst.type));

    // Result
    constant_value_t resultConst = operatorFunc(arena, operatorPos, currConst, error);
    if (*error != COE_OK)
    {
      handle_constant_operator_op_error_codes_ex(currNode->pos, currNode->pos, *error, &resultConst);
      *error = COE_ERROR_HANDLED_IN_LIST_FUNC;
      return constant_value_integer(0);
    }

    list_const_val_append(arena, &resultList, node_constant(arena, operatorPos, base_node_constant(resultConst)));
  }
  return constant_value_list(resultList);
}

typedef constant_value_t (*constant_value_sum_operator_func)(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error);

constant_value_t constant_value_list_sum_operator(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, constant_value_sum_operator_func operatorFunc, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(operatorFunc);
  ASSERT_NULL(error);
  if (*error != COE_OK)
    return constant_value_integer(0);
  if (left.type != CVT_LIST)
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  if (right.type != CVT_LIST)
  {
    *error = COE_INVALID_TYPE;
    return constant_value_integer(0);
  }
  list_constant_value_t *leftList = &left.as.list;
  list_constant_value_t *rightList = &right.as.list;
  assert(!list_const_val_empty(leftList));
  if (left.as.list.count != right.as.list.count)
  {
    *error = COE_LISTS_NOT_EQUAL_LENGTH;
    return constant_value_integer(0);
  }
  list_constant_value_t resultList = {0};
  for (size_t i = 0; i < leftList->count; ++i)
  {
    // Left
    node_t *lCurrNode = list_const_val_at(leftList, i);
    assert(lCurrNode && lCurrNode->type == NT_CONSTANT && lCurrNode->as.constant.type == CN_VALUE);
    constant_value_t leftConst = lCurrNode->as.constant.as.value;
    // Only numbers are allowed in lists.
    assert(const_val_type_is_number(leftConst.type));

    // Right
    node_t *rCurrNode = list_const_val_at(rightList, i);
    assert(rCurrNode && rCurrNode->type == NT_CONSTANT && rCurrNode->as.constant.type == CN_VALUE);
    constant_value_t rightConst = rCurrNode->as.constant.as.value;
    // Only numbers are allowed in lists.
    assert(const_val_type_is_number(rightConst.type));

    // Result
    constant_value_t resultConst = operatorFunc(arena, operatorPos, leftConst, rightConst, error);
    if (*error != COE_OK)
    {
      handle_constant_operator_op_error_codes(lCurrNode->pos, rCurrNode->pos, *error);
      *error = COE_ERROR_HANDLED_IN_LIST_FUNC;
      return constant_value_integer(0);
    }

    list_const_val_append(arena, &resultList, node_constant(arena, operatorPos, base_node_constant(resultConst)));
  }
  return constant_value_list(resultList);
}

constant_value_t constant_value_unary_plus(arena_t *arena, line_pos_t operatorPos, constant_value_t value, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (value.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
    return constant_value_integer(0 + value.as.integerValue);
  case CVT_FLOAT:
    return constant_value_float(0.0L + value.as.floatValue);
  case CVT_LIST:
    return constant_value_list_operator(arena, operatorPos, value, constant_value_unary_plus, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_unary_minus(arena_t *arena, line_pos_t operatorPos, constant_value_t value, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (value.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
    return constant_value_integer(0 - value.as.integerValue);
  case CVT_FLOAT:
    return constant_value_float(0.0L - value.as.floatValue);
  case CVT_LIST:
    return constant_value_list_operator(arena, operatorPos, value, constant_value_unary_minus, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_faculty(arena_t *arena, line_pos_t operatorPos, constant_value_t value, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (value.type)
  {
  case CVT_INTEGER:
  {
    int64_t n = value.as.integerValue;
    if (n < 0)
    {
      *error = COE_FACULTY_NOT_POSSIBLE_WITH_VALUE_SMALLER_ZERO;
      return constant_value_integer(0);
    }

    // 20 is max for int64_t
    if (n <= 20)
    {
      int64_t res = 1;
      for (int64_t i = 2; i <= n; ++i)
        res *= i;
      return constant_value_integer(res);
    }

    // Starts at 20!
    double64_t res = 2432902008176640000.0L;
    for (int64_t i = 21; i <= n; ++i)
    {
      res *= (double64_t)i;
      if (isinf(res))
      {
        *error = COE_FACULTY_NUMBER_OVERFLOW;
        return constant_value_integer(i - 1);
      }
    }

    return constant_value_float(res);
  }
  case CVT_BOOLEAN:
  case CVT_FLOAT:
  {
    *error = COE_FACULTY_VALUE_MUST_BE_AN_INTEGER;
    return constant_value_integer(0);
  }
  case CVT_LIST:
    return constant_value_list_operator(arena, operatorPos, value, constant_value_faculty, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_list_at_index(constant_value_t value, constant_value_t listIndex, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (value.type)
  {
  case CVT_BOOLEAN:
  case CVT_INTEGER:
  case CVT_FLOAT:
  {
    *error = COE_LIST_INDEX_OPERATION_ONLY_POSSIBLE_ON_LISTS;
    return constant_value_integer(0);
  }
  case CVT_LIST:
  {
    if (listIndex.type != CVT_INTEGER)
    {
      *error = COE_LIST_INDEX_MUST_BE_AN_INTEGER;
      return constant_value_integer(0);
    }
    list_constant_value_t *list = &value.as.list;
    assert(!list_const_val_empty(list));
    int64_t indexVal = listIndex.as.integerValue;
    if (indexVal < 0)
    {
      *error = COE_LIST_INDEX_MUST_BE_GREATER_THAN_ZERO;
      return constant_value_integer(0);
    }
    size_t index = (size_t)indexVal;
    if (index >= list->count)
    {
      *error = COE_LIST_INDEX_OUT_OF_BOUNDS;
      return constant_value_integer(0);
    }
    node_t *currNode = list_const_val_at(list, index);
    assert(currNode && currNode->type == NT_CONSTANT && currNode->as.constant.type == CN_VALUE);
    constant_value_t result = currNode->as.constant.as.value;
    return result;
  }
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_add(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
      return constant_value_float((double64_t)left.as.integerValue + right.as.floatValue);
    return constant_value_integer(left.as.integerValue + right.as.integerValue);
  case CVT_FLOAT:
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
      return constant_value_float(left.as.floatValue + (double64_t)right.as.integerValue);
    return constant_value_float(left.as.floatValue + right.as.floatValue);
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_add, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_sub(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
      return constant_value_float((double64_t)left.as.integerValue - right.as.floatValue);
    return constant_value_integer(left.as.integerValue - right.as.integerValue);
  case CVT_FLOAT:
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
      return constant_value_float(left.as.floatValue - (double64_t)right.as.integerValue);
    return constant_value_float(left.as.floatValue - right.as.floatValue);
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_sub, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_mul(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
      return constant_value_float((double64_t)left.as.integerValue * right.as.floatValue);
    return constant_value_integer(left.as.integerValue * right.as.integerValue);
  case CVT_FLOAT:
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
      return constant_value_float(left.as.floatValue * (double64_t)right.as.integerValue);
    return constant_value_float(left.as.floatValue * right.as.floatValue);
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_mul, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_div(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
    {
      if (right.as.floatValue == 0)
      {
        *error = COE_DIV_BY_ZERO;
        return constant_value_integer(0);
      }
      return constant_value_float((double64_t)left.as.integerValue / right.as.floatValue);
    }
    if (right.as.integerValue == 0)
    {
      *error = COE_DIV_BY_ZERO;
      return constant_value_integer(0);
    }
    return constant_value_float((double64_t)left.as.integerValue / (double64_t)right.as.integerValue);
  case CVT_FLOAT:
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
    {
      if (right.as.integerValue == 0)
      {
        *error = COE_DIV_BY_ZERO;
        return constant_value_integer(0);
      }
      return constant_value_float(left.as.floatValue / (double64_t)right.as.integerValue);
    }
    if (right.as.floatValue == 0)
    {
      *error = COE_DIV_BY_ZERO;
      return constant_value_integer(0);
    }
    return constant_value_float(left.as.floatValue / right.as.floatValue);
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_div, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_mod(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
    if (right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.as.integerValue == 0)
    {
      *error = COE_DIV_BY_ZERO;
      return constant_value_integer(0);
    }
    return constant_value_float(left.as.integerValue % right.as.integerValue);
  case CVT_FLOAT:
    if (right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.as.floatValue == 0)
    {
      *error = COE_DIV_BY_ZERO;
      return constant_value_integer(0);
    }
    return constant_value_float(fmodl(left.as.floatValue, right.as.floatValue));
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_mod, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_pow(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
      return constant_value_float(powl((double64_t)left.as.integerValue, right.as.floatValue));
    return constant_value_float(powl((double64_t)left.as.integerValue, (double64_t)right.as.integerValue));
  case CVT_FLOAT:
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
      return constant_value_float(powl(left.as.floatValue, (double64_t)right.as.integerValue));
    return constant_value_float(powl(left.as.floatValue, right.as.floatValue));
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_pow, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_min(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
    {
      if ((double64_t)left.as.integerValue < right.as.floatValue)
        return left;
      return right;
    }
    if (left.as.integerValue < right.as.integerValue)
      return left;
    return right;
  }
  case CVT_FLOAT:
  {
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
    {
      if (left.as.floatValue < (double64_t)right.as.integerValue)
        return left;
      return right;
    }
    if (left.as.floatValue < right.as.floatValue)
      return left;
    return right;
  }
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_min, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_max(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  (void)arena;
  (void)operatorPos;
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
    {
      if ((double64_t)left.as.integerValue > right.as.floatValue)
        return left;
      return right;
    }
    if (left.as.integerValue > right.as.integerValue)
      return left;
    return right;
  }
  case CVT_FLOAT:
  {
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
    {
      if (left.as.floatValue > (double64_t)right.as.integerValue)
        return left;
      return right;
    }
    if (left.as.floatValue > right.as.floatValue)
      return left;
    return right;
  }
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_max, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_smaller_than(constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
      return constant_value_boolean((double64_t)left.as.integerValue < right.as.floatValue);
    return constant_value_boolean(left.as.integerValue < right.as.integerValue);
  }
  case CVT_FLOAT:
  {
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
      return constant_value_boolean(left.as.floatValue < (double64_t)right.as.integerValue);
    return constant_value_boolean(left.as.floatValue < right.as.floatValue);
  }
  case CVT_LIST:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_bigger_than(constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
      return constant_value_boolean((double64_t)left.as.integerValue > right.as.floatValue);
    return constant_value_boolean(left.as.integerValue > right.as.integerValue);
  }
  case CVT_FLOAT:
  {
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
      return constant_value_boolean(left.as.floatValue > (double64_t)right.as.integerValue);
    return constant_value_boolean(left.as.floatValue > right.as.floatValue);
  }
  case CVT_LIST:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_equals_equals(constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    if (right.type != CVT_BOOLEAN)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    return constant_value_boolean(left.as.boolean == right.as.boolean);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
      return constant_value_boolean((double64_t)left.as.integerValue == right.as.floatValue);
    return constant_value_boolean(left.as.integerValue == right.as.integerValue);
  }
  case CVT_FLOAT:
  {
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
      return constant_value_boolean(left.as.floatValue == (double64_t)right.as.integerValue);
    return constant_value_boolean(left.as.floatValue == right.as.floatValue);
  }
  case CVT_LIST:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_not_equals(constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    if (right.type != CVT_BOOLEAN)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    return constant_value_boolean(left.as.boolean != right.as.boolean);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
      return constant_value_boolean((double64_t)left.as.integerValue != right.as.floatValue);
    return constant_value_boolean(left.as.integerValue != right.as.integerValue);
  }
  case CVT_FLOAT:
  {
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
      return constant_value_boolean(left.as.floatValue != (double64_t)right.as.integerValue);
    return constant_value_boolean(left.as.floatValue != right.as.floatValue);
  }
  case CVT_LIST:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_smaller_than_or_equals(constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
      return constant_value_boolean((double64_t)left.as.integerValue <= right.as.floatValue);
    return constant_value_boolean(left.as.integerValue <= right.as.integerValue);
  }
  case CVT_FLOAT:
  {
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
      return constant_value_boolean(left.as.floatValue <= (double64_t)right.as.integerValue);
    return constant_value_boolean(left.as.floatValue <= right.as.floatValue);
  }
  case CVT_LIST:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_bigger_than_or_equals(constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER && right.type != CVT_FLOAT)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_FLOAT)
      return constant_value_boolean((double64_t)left.as.integerValue >= right.as.floatValue);
    return constant_value_boolean(left.as.integerValue >= right.as.integerValue);
  }
  case CVT_FLOAT:
  {
    if (right.type != CVT_FLOAT && right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    if (right.type == CVT_INTEGER)
      return constant_value_boolean(left.as.floatValue >= (double64_t)right.as.integerValue);
    return constant_value_boolean(left.as.floatValue >= right.as.floatValue);
  }
  case CVT_LIST:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_and_and(constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    if (right.type != CVT_BOOLEAN)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    return constant_value_boolean(left.as.boolean && right.as.boolean);
  }
  case CVT_INTEGER:
  case CVT_FLOAT:
  case CVT_LIST:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_or_or(constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  {
    if (right.type != CVT_BOOLEAN)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    return constant_value_boolean(left.as.boolean || right.as.boolean);
  }
  case CVT_INTEGER:
  case CVT_FLOAT:
  case CVT_LIST:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_bool_not(constant_value_t value, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (value.type)
  {
  case CVT_BOOLEAN:
  {
    return constant_value_boolean(!value.as.boolean);
  }
  case CVT_INTEGER:
  case CVT_FLOAT:
  case CVT_LIST:
  {
    *error = COE_INVALID_TYPE;
    return constant_value_integer(0);
  }
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_bit_not(arena_t *arena, line_pos_t operatorPos, constant_value_t value, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (value.type)
  {
  case CVT_INTEGER:
  {
    return constant_value_integer(~value.as.integerValue);
  }
  case CVT_LIST:
  {
    return constant_value_list_operator(arena, operatorPos, value, constant_value_bit_not, error);
  }
  case CVT_BOOLEAN:
  case CVT_FLOAT:
  {
    *error = COE_INVALID_TYPE;
    return constant_value_integer(0);
  }
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_bit_and(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  case CVT_FLOAT:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    return constant_value_integer(left.as.integerValue & right.as.integerValue);
  }
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_bit_and, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_bit_xor(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  case CVT_FLOAT:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    return constant_value_integer(left.as.integerValue ^ right.as.integerValue);
  }
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_bit_xor, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_bit_or(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  case CVT_FLOAT:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    return constant_value_integer(left.as.integerValue | right.as.integerValue);
  }
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_bit_or, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_bit_left_shift(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  case CVT_FLOAT:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    return constant_value_integer(left.as.integerValue << right.as.integerValue);
  }
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_bit_left_shift, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

constant_value_t constant_value_bit_right_shift(arena_t *arena, line_pos_t operatorPos, constant_value_t left, constant_value_t right, e_constant_operator_op_err_type *error)
{
  ASSERT_NULL(error);
  *error = COE_OK;
  switch (left.type)
  {
  case CVT_BOOLEAN:
  case CVT_FLOAT:
  {
    *error = COE_OPERATION_NOT_POSSIBLE_WITH_LEFT_TYPE;
    return constant_value_integer(0);
  }
  case CVT_INTEGER:
  {
    if (right.type != CVT_INTEGER)
    {
      *error = COE_INVALID_TYPE;
      return constant_value_integer(0);
    }
    return constant_value_integer(left.as.integerValue >> right.as.integerValue);
  }
  case CVT_LIST:
    return constant_value_list_sum_operator(arena, operatorPos, left, right, constant_value_bit_right_shift, error);
  case CVT_COUNT:
  default:
    UNREACHABLE("Invalid constant-value-type!");
  }
}

node_t *ast_eval_unary(arena_t *arena, node_variable_store_t *vs, line_pos_t pos, node_t *child, e_node_unary_type type, vs_call_stack_t *callStack)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(child);
  ASSERT_NULL(callStack);

  bool isError = false;

  constant_value_t valueConst = node_constant_to_value(arena, vs, child, callStack, &isError);
  if (isError)
    return NULL;

  e_constant_operator_op_err_type error = COE_OK;

  switch (type)
  {
  case NU_PLUS:
  {
    constant_value_t result = constant_value_unary_plus(arena, pos, valueConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(pos, child->pos, error);
      return NULL;
    }
    return node_constant(arena, child->pos, base_node_constant(result));
  }
  case NU_MINUS:
  {
    constant_value_t result = constant_value_unary_minus(arena, pos, valueConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(pos, child->pos, error);
      return NULL;
    }
    return node_constant(arena, child->pos, base_node_constant(result));
  }
  case NU_BOOL_NOT:
  {
    constant_value_t result = constant_value_bool_not(valueConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(child->pos, child->pos, error);
      return NULL;
    }
    return node_constant(arena, child->pos, base_node_constant(result));
  }
  case NU_BIT_NOT:
  {
    constant_value_t result = constant_value_bit_not(arena, pos, valueConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(child->pos, child->pos, error);
      return NULL;
    }
    return node_constant(arena, child->pos, base_node_constant(result));
  }
  case NU_COUNT:
  default:
    UNREACHABLE("Invalid node-unary-type!");
  }
}

node_t *ast_eval_binop(arena_t *arena, node_variable_store_t *vs, line_pos_t pos, node_t *lhs, node_t *rhs, e_operator_type op, vs_call_stack_t *callStack)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(lhs);
  ASSERT_NULL(rhs);
  ASSERT_NULL(callStack);

  bool isError = false;

  constant_value_t leftConst = node_constant_to_value(arena, vs, lhs, callStack, &isError);
  if (isError)
    return NULL;

  constant_value_t rightConst = node_constant_to_value(arena, vs, rhs, callStack, &isError);
  if (isError)
    return NULL;

  e_constant_operator_op_err_type error = COE_OK;

  switch (op)
  {
  case OP_ADD:
  {
    constant_value_t result = constant_value_add(arena, pos, leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_SUB:
  {
    constant_value_t result = constant_value_sub(arena, pos, leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_MUL:
  {
    constant_value_t result = constant_value_mul(arena, pos, leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_DIV:
  {
    constant_value_t result = constant_value_div(arena, pos, leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_MOD:
  {
    constant_value_t result = constant_value_mod(arena, pos, leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_POW:
  {
    constant_value_t result = constant_value_pow(arena, pos, leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_SMALLER_THAN:
  {
    constant_value_t result = constant_value_smaller_than(leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_BIGGER_THAN:
  {
    constant_value_t result = constant_value_bigger_than(leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_EQUALS_EQUALS:
  {
    constant_value_t result = constant_value_equals_equals(leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_NOT_EQUALS:
  {
    constant_value_t result = constant_value_not_equals(leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_SMALLER_THAN_OR_EQUALS:
  {
    constant_value_t result = constant_value_smaller_than_or_equals(leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_BIGGER_THAN_OR_EQUALS:
  {
    constant_value_t result = constant_value_bigger_than_or_equals(leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_AND_AND:
  {
    constant_value_t result = constant_value_and_and(leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_OR_OR:
  {
    constant_value_t result = constant_value_or_or(leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_BIT_AND:
  {
    constant_value_t result = constant_value_bit_and(arena, pos, leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_BIT_OR:
  {
    constant_value_t result = constant_value_bit_or(arena, pos, leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_BIT_XOR:
  {
    constant_value_t result = constant_value_bit_xor(arena, pos, leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_BIT_LEFT_SHIFT:
  {
    constant_value_t result = constant_value_bit_left_shift(arena, pos, leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_BIT_RIGHT_SHIFT:
  {
    constant_value_t result = constant_value_bit_right_shift(arena, pos, leftConst, rightConst, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lhs->pos, rhs->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, base_node_constant(result));
  }
  case OP_RANGE:   // Will be evaluated at a different place.
  case OP_TERNARY: // Will be evaluated at a different place.
  case OP_COUNT:
  case OP_INVALID:
  default:
    UNREACHABLE("Invalid operator-type!");
  }
}

node_t *ast_eval_list_summation_to_number(arena_t *arena, node_variable_store_t *vs, line_pos_t pos, list_constant_value_t *list, constant_value_sum_operator_func operatorFunc, vs_call_stack_t *callStack, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(list);
  ASSERT_NULL(operatorFunc);
  ASSERT_NULL(callStack);
  ASSERT_NULL(isError);
  assert(!list_const_val_empty(list));
  constant_value_t result = constant_value_integer(0);
  e_constant_operator_op_err_type error = COE_OK;
  line_pos_t lastPos = {0};
  for (size_t i = 0; i < list->count; ++i)
  {
    node_t *currNode = list_const_val_at(list, i);
    ASSERT_NULL(currNode);
    assert(currNode->type == NT_CONSTANT && currNode->as.constant.type == CN_VALUE);
    constant_value_t currConstVal = node_constant_to_value(arena, vs, currNode, callStack, isError);
    if (*isError)
      return NULL;
    // Only numbers allowed in lists.
    assert(const_val_type_is_number(currConstVal.type));
    if (i == 0)
    {
      result = currConstVal;
      lastPos = currNode->pos;
      continue;
    }
    result = operatorFunc(arena, pos, result, currConstVal, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(lastPos, currNode->pos, error);
      return NULL;
    }
    lastPos = currNode->pos;
  }
  return node_constant(arena, pos, base_node_constant(result));
}

node_t *ast_eval_step_list_func(arena_t *arena, line_pos_t pos, constant_value_t constValStart, constant_value_t constValEnd, constant_value_t constValStep, bool *isError)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(isError);
  e_constant_value_to_double_err_type error = CVDC_OK;
  assert(const_val_type_is_number(constValStart.type));
  double64_t start = constant_value_to_floating_point_num(constValStart, &error);
  if (error != CVDC_OK)
  {
    handle_constant_value_to_floating_point_num_error_codes(pos, error);
    return NULL;
  }
  assert(const_val_type_is_number(constValEnd.type));
  double64_t end = constant_value_to_floating_point_num(constValEnd, &error);
  if (error != CVDC_OK)
  {
    handle_constant_value_to_floating_point_num_error_codes(pos, error);
    return NULL;
  }
  assert(const_val_type_is_number(constValStep.type));
  double64_t step = constant_value_to_floating_point_num(constValStep, &error);
  if (error != CVDC_OK)
  {
    handle_constant_value_to_floating_point_num_error_codes(pos, error);
    return NULL;
  }
  if (step == 0.0)
  {
    E_ERROR(pos, "Step must be greater or smaller than zero.");
    return NULL;
  }
  if ((step > 0.0 && start > end) || (step < 0.0 && start < end))
  {
    E_ERROR(pos, "Invalid direction! If step is positive, start must be smaller than end, else the other way around.");
    return NULL;
  }
  bool isLongSeq = constValStart.type == CVT_INTEGER && constValStep.type == CVT_INTEGER;
  const double eps = 1e-12;
  int64_t length = (int64_t)floor(((end - start) / step) + eps) + 1;
  if (length < 1)
    length = 1;
  assert(length > 0);
  list_constant_value_t resultList = {0};
  if (isLongSeq)
  {
    int64_t start = constValStart.as.integerValue;
    int64_t step = constValStep.as.integerValue;
    for (int64_t i = 0; i < length; ++i)
    {
      node_t *resNode = node_constant(arena, pos, node_constant_integer(start + i * step));
      if (!resNode)
      {
        E_ERROR(pos, "Memory-Error while generating list!");
        return NULL;
      }
      list_const_val_append(arena, &resultList, resNode);
    }
  }
  else
  {
    for (int64_t i = 0; i < length; ++i)
    {
      node_t *resNode = node_constant(arena, pos, node_constant_float(start + (double64_t)i * step));
      if (!resNode)
      {
        E_ERROR(pos, "Memory-Error while generating list!");
        return NULL;
      }
      list_const_val_append(arena, &resultList, resNode);
    }
  }
  assert(!list_const_val_empty(&resultList));
  return node_constant(arena, pos, node_constant_list(resultList));
}

node_t *ast_eval_buildin_func(arena_t *arena, node_variable_store_t *vs, line_pos_t pos, e_function_type ft, node_func_args_t *args, vs_call_stack_t *callStack)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(args);
  ASSERT_NULL(callStack);

  bool isError = false;
  e_constant_value_to_double_err_type error = CVDC_OK;

  switch (ft)
  {
  case FT_SQRT:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(sqrtl(value)));
  }
  case FT_CBRT:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(cbrtl(value)));
  }
  case FT_HYPOT:
  {
    if (args->count != 2)
    {
      E_ERROR_EX(pos, "%s() takes two arguments!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg1 = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg1)
      return NULL;
    constant_value_t constValue1 = node_constant_to_value(arena, vs, arg1, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value1 = constant_value_to_floating_point_num(constValue1, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg1->pos, error);
      return NULL;
    }
    node_t *arg2 = ast_eval_ex(arena, vs, args->items[1], callStack);
    if (!arg2)
      return NULL;
    constant_value_t constValue2 = node_constant_to_value(arena, vs, arg2, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value2 = constant_value_to_floating_point_num(constValue2, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg2->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(hypotl(value1, value2)));
  }
  case FT_EXP:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(expl(value)));
  }
  case FT_EXP2:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(exp2l(value)));
  }
  case FT_EXPM1:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(expm1l(value)));
  }
  case FT_MIN:
  {
    if (args->count != 2)
    {
      E_ERROR_EX(pos, "%s() takes two arguments!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg1 = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg1)
      return NULL;
    constant_value_t constValue1 = node_constant_to_value(arena, vs, arg1, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value1 = constant_value_to_floating_point_num(constValue1, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg1->pos, error);
      return NULL;
    }
    node_t *arg2 = ast_eval_ex(arena, vs, args->items[1], callStack);
    if (!arg2)
      return NULL;
    constant_value_t constValue2 = node_constant_to_value(arena, vs, arg2, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value2 = constant_value_to_floating_point_num(constValue2, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg2->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(min(value1, value2)));
  }
  case FT_MAX:
  {
    if (args->count != 2)
    {
      E_ERROR_EX(pos, "%s() takes two arguments!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg1 = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg1)
      return NULL;
    constant_value_t constValue1 = node_constant_to_value(arena, vs, arg1, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value1 = constant_value_to_floating_point_num(constValue1, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg1->pos, error);
      return NULL;
    }
    node_t *arg2 = ast_eval_ex(arena, vs, args->items[1], callStack);
    if (!arg2)
      return NULL;
    constant_value_t constValue2 = node_constant_to_value(arena, vs, arg2, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value2 = constant_value_to_floating_point_num(constValue2, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg2->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(max(value1, value2)));
  }
  case FT_ABS:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(fabsl(value)));
  }
  case FT_ROUND:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_integer(roundl(value)));
  }
  case FT_FLOOR:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_integer(floorl(value)));
  }
  case FT_CEIL:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_integer(ceill(value)));
  }
  case FT_LDEXP:
  {
    if (args->count != 2)
    {
      E_ERROR_EX(pos, "%s() takes two arguments!", functionTypeIdentifiers[ft]);
      return NULL;
    }

    node_t *argValue = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!argValue)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, argValue, callStack, &isError);
    if (isError)
      return NULL;

    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(argValue->pos, error);
      return NULL;
    }

    node_t *argExponent = ast_eval_ex(arena, vs, args->items[1], callStack);
    if (!argExponent)
      return NULL;
    constant_value_t constantValExponent = node_constant_to_value(arena, vs, argExponent, callStack, &isError);
    if (isError)
      return NULL;
    if (constantValExponent.type != CVT_INTEGER)
    {
      E_ERROR_EX(argExponent->pos, "Function %s(): Invalid type! The exponent must be an integer!", functionTypeIdentifiers[ft]);
      return NULL;
    }

    return node_constant(arena, pos, node_constant_float(ldexpl(value, constantValExponent.as.integerValue)));
  }
  case FT_SIN:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(sinl(value)));
  }
  case FT_ASIN:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(asinl(value)));
  }
  case FT_SINH:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(sinhl(value)));
  }
  case FT_COS:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(cosl(value)));
  }
  case FT_ACOS:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(acosl(value)));
  }
  case FT_COSH:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(coshl(value)));
  }
  case FT_TAN:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(tanl(value)));
  }
  case FT_ATAN:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(atanl(value)));
  }
  case FT_TANH:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(tanhl(value)));
  }
  case FT_ATAN2:
  {
    if (args->count != 2)
    {
      E_ERROR_EX(pos, "%s() takes two arguments!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg1 = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg1)
      return NULL;
    constant_value_t constValue1 = node_constant_to_value(arena, vs, arg1, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value1 = constant_value_to_floating_point_num(constValue1, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg1->pos, error);
      return NULL;
    }
    node_t *arg2 = ast_eval_ex(arena, vs, args->items[1], callStack);
    if (!arg2)
      return NULL;
    constant_value_t constValue2 = node_constant_to_value(arena, vs, arg2, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value2 = constant_value_to_floating_point_num(constValue2, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg2->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(atan2l(value1, value2)));
  }
  case FT_LN:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(logl(value)));
  }
  case FT_LOG10:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *arg = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!arg)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, arg, callStack, &isError);
    if (isError)
      return NULL;
    double64_t value = constant_value_to_floating_point_num(constValue, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(arg->pos, error);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_float(log10l(value)));
  }
  case FT_LENL:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *argList = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!argList)
      return NULL;
    constant_value_t constValList = node_constant_to_value(arena, vs, argList, callStack, &isError);
    if (isError)
      return NULL;
    if (constValList.type != CVT_LIST)
    {
      E_ERROR_EX(argList->pos, "Function %s(): Invalid type! Expected a list as an argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    return node_constant(arena, pos, node_constant_integer(constValList.as.list.count));
  }
  case FT_RANGEL:
  {
    if (args->count != 2)
    {
      E_ERROR_EX(pos, "%s() takes two arguments!", functionTypeIdentifiers[ft]);
      return NULL;
    }

    node_t *argLength = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!argLength)
      return NULL;
    constant_value_t constValLength = node_constant_to_value(arena, vs, argLength, callStack, &isError);
    if (isError)
      return NULL;
    if (constValLength.type != CVT_INTEGER)
    {
      E_ERROR_EX(argLength->pos, "Function %s(): Invalid type! 'n' must be an integer!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    if (constValLength.as.integerValue < 1)
    {
      E_ERROR_EX(argLength->pos, "Function %s(): Invalid value! 'n' has to be at least 1!", functionTypeIdentifiers[ft]);
      return NULL;
    }

    // Minimum list length is 1.
    size_t length = (size_t)constValLength.as.integerValue;
    assert(length > 0);

    node_t *argValue = ast_eval_ex(arena, vs, args->items[1], callStack);
    if (!argValue)
      return NULL;
    constant_value_t constValue = node_constant_to_value(arena, vs, argValue, callStack, &isError);
    if (isError)
      return NULL;
    // Only numbers allowed in lists.
    if (!const_val_type_is_number(constValue.type))
    {
      E_ERROR_EX(argValue->pos, "Function %s(): Invalid type! Lists can only store numbers.", functionTypeIdentifiers[ft]);
      return NULL;
    }

    list_constant_value_t resultList = {0};

    for (size_t i = 0; i < length; ++i)
    {
      node_t *resNode = node_constant(arena, pos, base_node_constant(constValue));
      if (!resNode)
      {
        E_ERROR(pos, "Memory-Error while generating list!");
        return NULL;
      }
      list_const_val_append(arena, &resultList, resNode);
    }

    assert(!list_const_val_empty(&resultList));
    return node_constant(arena, pos, node_constant_list(resultList));
  }
  case FT_LINESPACEL:
  {
    if (args->count != 3)
    {
      E_ERROR_EX(pos, "%s() takes three arguments!", functionTypeIdentifiers[ft]);
      return NULL;
    }

    node_t *argStart = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!argStart)
      return NULL;
    constant_value_t constValStart = node_constant_to_value(arena, vs, argStart, callStack, &isError);
    if (isError)
      return NULL;
    // Only numbers allowed in lists.
    if (!const_val_type_is_number(constValStart.type))
    {
      E_ERROR_EX(argStart->pos, "Function %s(): Invalid type! Lists can only store numbers.", functionTypeIdentifiers[ft]);
      return NULL;
    }

    node_t *argEnd = ast_eval_ex(arena, vs, args->items[1], callStack);
    if (!argEnd)
      return NULL;
    constant_value_t constValEnd = node_constant_to_value(arena, vs, argEnd, callStack, &isError);
    if (isError)
      return NULL;
    // Only numbers allowed in lists.
    if (!const_val_type_is_number(constValEnd.type))
    {
      E_ERROR_EX(argEnd->pos, "Function %s(): Invalid type! Lists can only store numbers.", functionTypeIdentifiers[ft]);
      return NULL;
    }

    node_t *argLength = ast_eval_ex(arena, vs, args->items[2], callStack);
    if (!argLength)
      return NULL;
    constant_value_t constValLength = node_constant_to_value(arena, vs, argLength, callStack, &isError);
    if (isError)
      return NULL;
    if (constValLength.type != CVT_INTEGER)
    {
      E_ERROR_EX(argLength->pos, "Function %s(): Invalid type! 'n' must be an integer!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    if (constValLength.as.integerValue < 1)
    {
      E_ERROR_EX(argLength->pos, "Function %s(): Invalid value! 'n' has to be at least 1!", functionTypeIdentifiers[ft]);
      return NULL;
    }

    // Minimum list length is 1.
    int64_t length = constValLength.as.integerValue;
    assert(length > 0);

    bool allLong = (constValStart.type == CVT_INTEGER && constValEnd.type == CVT_INTEGER) &&
                   (length == 1 || ((constValEnd.as.integerValue - constValStart.as.integerValue) % (length - 1) == 0));

    list_constant_value_t resultList = {0};

    if (length == 1)
    {
      node_t *resNode = node_constant(arena, pos, base_node_constant(constValStart));
      if (!resNode)
      {
        E_ERROR(pos, "Memory-Error while generating list!");
        return NULL;
      }
      list_const_val_append(arena, &resultList, resNode);
    }
    else if (allLong)
    {
      int64_t start = constValStart.as.integerValue;
      int64_t end = constValEnd.as.integerValue;
      int64_t step = (end - start) / (length - 1);
      for (int64_t i = 0; i < length; ++i)
      {
        node_t *resNode = node_constant(arena, pos, node_constant_integer(start + i * step));
        if (!resNode)
        {
          E_ERROR(pos, "Memory-Error while generating list!");
          return NULL;
        }
        list_const_val_append(arena, &resultList, resNode);
      }
    }
    else
    {
      double64_t start = constant_value_to_floating_point_num(constValStart, &error);
      if (error != CVDC_OK)
      {
        handle_constant_value_to_floating_point_num_error_codes(argStart->pos, error);
        return NULL;
      }
      double64_t end = constant_value_to_floating_point_num(constValEnd, &error);
      if (error != CVDC_OK)
      {
        handle_constant_value_to_floating_point_num_error_codes(argEnd->pos, error);
        return NULL;
      }
      double64_t span = end - start;
      for (int64_t i = 0; i < length; ++i)
      {
        double64_t t = (double64_t)i / (double64_t)(length - 1);
        node_t *resNode = node_constant(arena, pos, node_constant_float(start + t * span));
        if (!resNode)
        {
          E_ERROR(pos, "Memory-Error while generating list!");
          return NULL;
        }
        list_const_val_append(arena, &resultList, resNode);
      }
    }

    assert(!list_const_val_empty(&resultList));
    return node_constant(arena, pos, node_constant_list(resultList));
  }
  case FT_STEPL:
  {
    if (args->count != 3)
    {
      E_ERROR_EX(pos, "%s() takes three arguments!", functionTypeIdentifiers[ft]);
      return NULL;
    }

    node_t *argStart = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!argStart)
      return NULL;
    constant_value_t constValStart = node_constant_to_value(arena, vs, argStart, callStack, &isError);
    if (isError)
      return NULL;
    // Only numbers allowed in lists.
    if (!const_val_type_is_number(constValStart.type))
    {
      E_ERROR_EX(argStart->pos, "Function %s(): Invalid type! Lists can only store numbers.", functionTypeIdentifiers[ft]);
      return NULL;
    }
    double64_t start = constant_value_to_floating_point_num(constValStart, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(argStart->pos, error);
      return NULL;
    }

    node_t *argEnd = ast_eval_ex(arena, vs, args->items[1], callStack);
    if (!argEnd)
      return NULL;
    constant_value_t constValEnd = node_constant_to_value(arena, vs, argEnd, callStack, &isError);
    if (isError)
      return NULL;
    // Only numbers allowed in lists.
    if (!const_val_type_is_number(constValEnd.type))
    {
      E_ERROR_EX(argEnd->pos, "Function %s(): Invalid type! Lists can only store numbers.", functionTypeIdentifiers[ft]);
      return NULL;
    }
    double64_t end = constant_value_to_floating_point_num(constValEnd, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(argEnd->pos, error);
      return NULL;
    }

    node_t *argStep = ast_eval_ex(arena, vs, args->items[2], callStack);
    if (!argStep)
      return NULL;
    constant_value_t constValStep = node_constant_to_value(arena, vs, argStep, callStack, &isError);
    if (isError)
      return NULL;
    // Only numbers allowed in lists.
    if (!const_val_type_is_number(constValStep.type))
    {
      E_ERROR_EX(argStep->pos, "Function %s(): Invalid type! Lists can only store numbers.", functionTypeIdentifiers[ft]);
      return NULL;
    }
    double64_t step = constant_value_to_floating_point_num(constValStep, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(argStep->pos, error);
      return NULL;
    }

    if (step == 0.0)
    {
      E_ERROR_EX(argStep->pos, "Function %s(): Invalid value! 'step' must be greater or smaller than 0.", functionTypeIdentifiers[ft]);
      return NULL;
    }
    if ((step > 0.0 && start > end) || (step < 0.0 && start < end))
    {
      E_ERROR_EX(argStep->pos, "Function %s(): Invalid interval-direction! If 'step' is positive, 'start' must be smaller than 'end', else the other way around.", functionTypeIdentifiers[ft]);
      return NULL;
    }

    return ast_eval_step_list_func(arena, pos, constValStart, constValEnd, constValStep, &isError);
  }
  case FT_SUML:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *argList = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!argList)
      return NULL;
    constant_value_t constValList = node_constant_to_value(arena, vs, argList, callStack, &isError);
    if (isError)
      return NULL;
    if (constValList.type != CVT_LIST)
    {
      E_ERROR_EX(argList->pos, "Function %s(): Invalid type! Expected a list as an argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    list_constant_value_t *list = &constValList.as.list;
    assert(!list_const_val_empty(list));
    return ast_eval_list_summation_to_number(arena, vs, pos, list, constant_value_add, callStack, &isError);
  }
  case FT_PRODL:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *argList = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!argList)
      return NULL;
    constant_value_t constValList = node_constant_to_value(arena, vs, argList, callStack, &isError);
    if (isError)
      return NULL;
    if (constValList.type != CVT_LIST)
    {
      E_ERROR_EX(argList->pos, "Function %s(): Invalid type! Expected a list as an argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    list_constant_value_t *list = &constValList.as.list;
    assert(!list_const_val_empty(list));
    return ast_eval_list_summation_to_number(arena, vs, pos, list, constant_value_mul, callStack, &isError);
  }
  case FT_MINL:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *argList = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!argList)
      return NULL;
    constant_value_t constValList = node_constant_to_value(arena, vs, argList, callStack, &isError);
    if (isError)
      return NULL;
    if (constValList.type != CVT_LIST)
    {
      E_ERROR_EX(argList->pos, "Function %s(): Invalid type! Expected a list as an argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    list_constant_value_t *list = &constValList.as.list;
    assert(!list_const_val_empty(list));
    return ast_eval_list_summation_to_number(arena, vs, pos, &constValList.as.list, constant_value_min, callStack, &isError);
  }
  case FT_MAXL:
  {
    if (args->count != 1)
    {
      E_ERROR_EX(pos, "%s() takes one argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *argList = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!argList)
      return NULL;
    constant_value_t constValList = node_constant_to_value(arena, vs, argList, callStack, &isError);
    if (isError)
      return NULL;
    if (constValList.type != CVT_LIST)
    {
      E_ERROR_EX(argList->pos, "Function %s(): Invalid type! Expected a list as an argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    list_constant_value_t *list = &constValList.as.list;
    assert(!list_const_val_empty(list));
    return ast_eval_list_summation_to_number(arena, vs, pos, list, constant_value_max, callStack, &isError);
  }
  case FT_DOTL:
  {
    if (args->count != 2)
    {
      E_ERROR_EX(pos, "%s() takes two arguments!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    node_t *argList1 = ast_eval_ex(arena, vs, args->items[0], callStack);
    if (!argList1)
      return NULL;
    constant_value_t constValList1 = node_constant_to_value(arena, vs, argList1, callStack, &isError);
    if (isError)
      return NULL;
    if (constValList1.type != CVT_LIST)
    {
      E_ERROR_EX(argList1->pos, "Function %s(): Invalid type! Expected a list as an argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    assert(!list_const_val_empty(&constValList1.as.list));
    node_t *argList2 = ast_eval_ex(arena, vs, args->items[1], callStack);
    if (!argList2)
      return NULL;
    constant_value_t constValList2 = node_constant_to_value(arena, vs, argList2, callStack, &isError);
    if (isError)
      return NULL;
    if (constValList2.type != CVT_LIST)
    {
      E_ERROR_EX(argList2->pos, "Function %s(): Invalid type! Expected a list as an argument!", functionTypeIdentifiers[ft]);
      return NULL;
    }
    assert(!list_const_val_empty(&constValList2.as.list));
    e_constant_operator_op_err_type error = COE_OK;
    constant_value_t result = constant_value_mul(arena, pos, constValList1, constValList2, &error);
    if (is_constant_operator_op_err_code_error(error))
    {
      handle_constant_operator_op_error_codes(argList1->pos, argList2->pos, error);
      return NULL;
    }
    assert(result.type == CVT_LIST && !list_const_val_empty(&result.as.list));
    return ast_eval_list_summation_to_number(arena, vs, pos, &result.as.list, constant_value_add, callStack, &isError);
  }
  case FT_COUNT:
  case FT_INVALID:
  default:
    UNREACHABLE("Invalid function-type!");
  }
}

// TODO: Implement with 2 arenas in ast_eval (persistent- and eval-arena)
node_t *arena_rewind_and_preserve_constant(arena_t *arena, arena_mark_t mark, line_pos_t resPos, node_t *result)
{
  ASSERT_NULL(arena);
  if (!result)
  {
    arena_rewind(arena, mark);
    return NULL;
  }

  if (result->type != NT_CONSTANT || (result->type != NT_CONSTANT && result->as.constant.type != CN_VALUE))
    UNREACHABLE("Invalid node-type!");

  // Stores flat node types on the stack. (constants like integer/float/boolean)
  node_t node_copy = *result;
  constant_value_t constant = node_copy.as.constant.as.value;

  node_t stack_buf[64];
  node_t *temp_items = NULL;
  size_t count = 0;

  if (constant.type == CVT_LIST)
  {
    count = constant.as.list.count;
    node_t **old_items = constant.as.list.items;

    if (count > 0 && old_items != NULL)
    {
      temp_items = (count <= 64) ? stack_buf : malloc(sizeof(node_t) * count);
      for (size_t i = 0; i < count; ++i)
      {
        node_t *curr = old_items[i];
        // Check if the item is a constant value and not of type list because nested lists are not allowed.
        assert(curr->type == NT_CONSTANT && curr->as.constant.type == CN_VALUE && curr->as.constant.as.value.type != CVT_LIST);
        temp_items[i] = *curr;
      }
    }
  }

  arena_rewind(arena, mark);

  // node_t *clean_node = arena_alloc(arena, sizeof(node_t));
  //  *clean_node = node_copy;
  node_t *clean_node = node_constant(arena, resPos, base_node_constant(constant));

  if (temp_items != NULL)
  {
    node_t **new_items = arena_alloc(arena, sizeof(node_t *) * count);
    for (size_t i = 0; i < count; ++i)
    {
      new_items[i] = arena_alloc(arena, sizeof(node_t));
      *new_items[i] = temp_items[i];
    }

    clean_node->as.constant.as.value.as.list.items = new_items;
    clean_node->as.constant.as.value.as.list.capacity = count;

    if (count > 64)
      free(temp_items);
  }

  return clean_node;
}

node_t *ast_eval_constant(arena_t *arena, node_variable_store_t *vs, node_t *expr, vs_call_stack_t *callStack)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(expr);
  ASSERT_NULL(callStack);

  node_const_t *constant = &expr->as.constant;

  switch (constant->type)
  {
  case CN_VALUE:
  {
    constant_value_t constValue = constant->as.value;

    switch (constValue.type)
    {
    case CVT_BOOLEAN:
    case CVT_INTEGER:
    case CVT_FLOAT:
      // Early return! Flat value found nothing more to evaluate.
      return expr;
    case CVT_LIST:
    {
      // TODO: Rethink! Maybe don't create a new list node, but just evaluate all items and set them again to the specific index if the item is not a constant-value.
      list_constant_value_t evaluatedList = {0};
      list_constant_value_t *list = &constValue.as.list;
      assert(!list_const_val_empty(list));
      for (size_t i = 0; i < list->count; ++i)
      {
        node_t *currNode = list_const_val_at(list, i);
        ASSERT_NULL(currNode);
        node_t *evaluatedNode = ast_eval_ex(arena, vs, currNode, callStack);
        if (!evaluatedNode)
          return NULL;
        assert(evaluatedNode->type == NT_CONSTANT && evaluatedNode->as.constant.type == CN_VALUE);
        constant_value_t *evalConst = &evaluatedNode->as.constant.as.value;
        // Only numbers are allowed in lists.
        if (!const_val_type_is_number(evalConst->type))
        {
          E_ERROR(evaluatedNode->pos, "Only numbers are allowed inside lists!");
          return NULL;
        }
        list_const_val_append(arena, &evaluatedList, evaluatedNode);
      }
      return node_constant(arena, expr->pos, node_constant_list(evaluatedList));
    }
    case CVT_COUNT:
    default:
      UNREACHABLE("Invalid constant-value-type!");
    }
  }
  case CN_BUILDIN_CONST:
  {
    e_math_constant_type mc = constant->as.buildinConstant;
    if (mc == MC_INVALID)
      UNREACHABLE("Invalid math-constant-type!");

    return node_constant(arena, expr->pos, node_constant_float(mathConstantTypeValues[mc]));
  }
  case CN_VARIABLE:
  {
    string_slice_t *varName = &constant->as.variableName;

    node_variable_t *variable = NULL;

    // Check if the variable is a local function argument.
    if (!vs_call_stack_empty(callStack) && vs_call_stack_current(callStack)->type != CSI_FUNC_ARG_VAR)
      variable = vs_find_variable_func_arg(vs, varName, callStack);

    bool isFuncArg = variable != NULL;

    // Check if the variable is a global constant.
    if (!variable)
      variable = vs_find_variable_ex(vs, varName, NULL, FVM_CONST);

    // Check if its another type
    if (!variable)
    {
      variable = vs_find_variable_func_arg(vs, varName, callStack);
      isFuncArg = true;
    }

    if (!variable)
    {
      E_ERROR_SS(expr->pos, "Variable '" SS_FMT "' not found!", varName);
      return NULL;
    }

    if (!isFuncArg && !vs_call_stack_item_depth_check_valid(callStack, CSI_GLOBAL_VAR, varName))
    {
      E_ERROR_SS(expr->pos, "Recursion in value '" SS_FMT "' detected!", varName);
      return NULL;
    }

    // TODO: Early return here if the var-type is a constant-var and if the cached value was already set. No further evaluation needed.

    node_t *varExpression = try_get_node_variable_expression(variable);
    ASSERT_NULL(varExpression);

    vs_call_stack_push(arena, callStack, varName, isFuncArg ? CSI_FUNC_ARG_VAR : CSI_GLOBAL_VAR);
    node_t *resNode = ast_eval_ex(arena, vs, varExpression, callStack);
    vs_call_stack_pop(callStack);

    if (!resNode)
      return NULL;

    assert(resNode->type == NT_CONSTANT && resNode->as.constant.type == CN_VALUE);

    // TODO: When implementing arena-rewinding change the arena to the persistent arena!
    // TODO: When the expression gets invalidated/changed, this value must be reset too!
    // if (variable->type == NV_CONST_VARIABLE_DEFINITION && !variable->as.varDef.cachedExpression)
    // TODO: When the expression gets invalidated/changed, this value must be reset too!
    //   variable->as.varDef.cachedExpression = deep_copy_const_node(arena, resNode);

    return resNode;
  }
  case CN_COUNT:
  default:
    UNREACHABLE("Invalid constant node type!");
  }
}

node_t *ast_eval_ex(arena_t *arena, node_variable_store_t *vs, node_t *expr, vs_call_stack_t *callStack)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(expr);
  ASSERT_NULL(callStack);

  bool isError = false;

  switch (expr->type)
  {
  case NT_EXPR_HEADER:
  {
    node_expression_header_t *header = &expr->as.exprHeader;
    node_t *child = ast_eval_ex(arena, vs, header->child, callStack);
    if (!child)
      return NULL;
    return node_constant(arena, expr->pos, child->as.constant);
  }
  case NT_CONSTANT:
  {
    // TODO: Rethink and test!
    // return ast_eval_constant(arena, vs, expr, callStack);

    // Will evaluate down to a constant value type.
    constant_value_t value = node_constant_to_value(arena, vs, expr, callStack, &isError);
    if (isError)
      return NULL;
    return node_constant(arena, expr->pos, base_node_constant(value));
  }
  case NT_UNARY:
  {
    node_unary_t *unary = &expr->as.unary;

    ASSERT_NULL(unary->child);

    if (unary->child->type == NT_UNARY)
    {
      E_ERROR(unary->child->pos, "Nested unary operator found!");
      return NULL;
    }

    node_t *child = ast_eval_ex(arena, vs, unary->child, callStack);
    if (!child)
      return NULL;

    return ast_eval_unary(arena, vs, expr->pos, child, unary->type, callStack);
  }
  case NT_POSTFIX:
  {
    node_postfix_t *postfix = &expr->as.postfix;

    ASSERT_NULL(postfix->child);

    node_t *child = ast_eval_ex(arena, vs, postfix->child, callStack);
    if (!child)
      return NULL;

    constant_value_t valueConst = node_constant_to_value(arena, vs, child, callStack, &isError);
    if (isError)
      return NULL;

    e_constant_operator_op_err_type error = COE_OK;

    switch (postfix->type)
    {
    case NP_FACULTY:
    {
      constant_value_t result = constant_value_faculty(arena, child->pos, valueConst, &error);
      if (is_constant_operator_op_err_code_error(error))
      {
        handle_constant_operator_op_error_codes_ex(child->pos, child->pos, error, &result);
        return NULL;
      }

      return node_constant(arena, child->pos, base_node_constant(result));
    }
    case NP_LIST_AT_INDEX:
    {
      ASSERT_NULL(postfix->listIndex);

      node_t *listIndex = ast_eval_ex(arena, vs, postfix->listIndex, callStack);
      if (!listIndex)
        return NULL;

      constant_value_t listIndexConst = node_constant_to_value(arena, vs, listIndex, callStack, &isError);
      if (isError)
        return NULL;

      constant_value_t result = constant_value_list_at_index(valueConst, listIndexConst, &error);
      if (error)
      {
        handle_constant_operator_op_error_codes(child->pos, listIndex->pos, error);
        return NULL;
      }

      return node_constant(arena, child->pos, base_node_constant(result));
    }
    case NP_COUNT:
    default:
      UNREACHABLE("Invalid node-postfix-type!");
    }
  }
  case NT_TERNARY:
  {
    node_ternary_t *ternary = &expr->as.ternary;

    ASSERT_NULL(ternary->condition);
    ASSERT_NULL(ternary->trueBranch);
    ASSERT_NULL(ternary->falseBranch);

    node_t *conditionNode = ast_eval_ex(arena, vs, ternary->condition, callStack);
    if (!conditionNode)
      return NULL;

    constant_value_t conditionConst = node_constant_to_value(arena, vs, conditionNode, callStack, &isError);
    if (isError)
      return NULL;

    if (conditionConst.type != CVT_BOOLEAN)
    {
      E_ERROR(conditionNode->pos, "Invalid type! Expected a boolean for the condition.");
      return NULL;
    }

    constant_value_t result = {0};
    line_pos_t resultPos = {0};

    if (conditionConst.as.boolean)
    {
      node_t *trueBranchNode = ast_eval_ex(arena, vs, ternary->trueBranch, callStack);
      if (!trueBranchNode)
        return NULL;

      constant_value_t trueBranchConst = node_constant_to_value(arena, vs, trueBranchNode, callStack, &isError);
      if (isError)
        return NULL;

      result = trueBranchConst;
      resultPos = trueBranchNode->pos;
    }
    else
    {
      node_t *falseBranchNode = ast_eval_ex(arena, vs, ternary->falseBranch, callStack);
      if (!falseBranchNode)
        return NULL;

      constant_value_t falseBranchConst = node_constant_to_value(arena, vs, falseBranchNode, callStack, &isError);
      if (isError)
        return NULL;

      result = falseBranchConst;
      resultPos = falseBranchNode->pos;
    }

    return node_constant(arena, resultPos, base_node_constant(result));
  }
  case NT_RANGE_OP:
  {
    node_range_op_t *rangeOp = &expr->as.rangeOp;

    ASSERT_NULL(rangeOp->start);
    ASSERT_NULL(rangeOp->end);

    e_constant_value_to_double_err_type error = CVDC_OK;

    node_t *argStart = ast_eval_ex(arena, vs, rangeOp->start, callStack);
    if (!argStart)
      return NULL;
    constant_value_t constValStart = node_constant_to_value(arena, vs, argStart, callStack, &isError);
    if (isError)
      return NULL;
    // Only numbers allowed in lists.
    if (!const_val_type_is_number(constValStart.type))
    {
      E_ERROR(argStart->pos, "Invalid type! Lists can only store numbers.");
      return NULL;
    }
    double64_t start = constant_value_to_floating_point_num(constValStart, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(argStart->pos, error);
      return NULL;
    }

    node_t *argEnd = ast_eval_ex(arena, vs, rangeOp->end, callStack);
    if (!argEnd)
      return NULL;
    constant_value_t constValEnd = node_constant_to_value(arena, vs, argEnd, callStack, &isError);
    if (isError)
      return NULL;
    // Only numbers allowed in lists.
    if (!const_val_type_is_number(constValEnd.type))
    {
      E_ERROR(argEnd->pos, "Invalid type! Lists can only store numbers.");
      return NULL;
    }
    double64_t end = constant_value_to_floating_point_num(constValEnd, &error);
    if (error != CVDC_OK)
    {
      handle_constant_value_to_floating_point_num_error_codes(argEnd->pos, error);
      return NULL;
    }

    constant_value_t constValStep = {0};

    if (rangeOp->step)
    {
      node_t *argStep = ast_eval_ex(arena, vs, rangeOp->step, callStack);
      if (!argStep)
        return NULL;
      constValStep = node_constant_to_value(arena, vs, argStep, callStack, &isError);
      if (isError)
        return NULL;
      // Only numbers allowed in lists.
      if (!const_val_type_is_number(constValStep.type))
      {
        E_ERROR(argStep->pos, "Invalid type! Lists can only store numbers.");
        return NULL;
      }
      double64_t step = constant_value_to_floating_point_num(constValStep, &error);
      if (error != CVDC_OK)
      {
        handle_constant_value_to_floating_point_num_error_codes(argStep->pos, error);
        return NULL;
      }

      if (step == 0.0)
      {
        E_ERROR(argStep->pos, "Invalid value! 'step' must be greater or smaller than 0.");
        return NULL;
      }
      if ((step > 0.0 && start > end) || (step < 0.0 && start < end))
      {
        E_ERROR(argStep->pos, "Invalid interval-direction! If 'step' is positive, 'start' must be smaller than 'end', else the other way around.");
        return NULL;
      }
    }
    else
      constValStep = start < end ? constant_value_integer(1) : constant_value_integer(-1);

    return ast_eval_step_list_func(arena, expr->pos, constValStart, constValEnd, constValStep, &isError);
  }
  case NT_BINOP:
  {
    node_binop_t *binop = &expr->as.binop;

    node_t *lhs = ast_eval_ex(arena, vs, binop->lhs, callStack);
    if (!lhs)
      return NULL;

    node_t *rhs = ast_eval_ex(arena, vs, binop->rhs, callStack);
    if (!rhs)
      return NULL;

    return ast_eval_binop(arena, vs, expr->pos, lhs, rhs, binop->type, callStack);
  }
  case NT_FUNCTION:
  {
    node_func_t *funcNode = &expr->as.func;

    switch (funcNode->type)
    {
    case FN_BUILDIN_FUNC:
    {
      return ast_eval_buildin_func(arena, vs, expr->pos, funcNode->as.buildinFunc, &funcNode->args, callStack);
    }
    case FN_VARIABLE:
    {
      string_slice_t *funcName = &funcNode->as.variableName;

      // Try to get the variable by the name.
      node_variable_t *funcVar = vs_find_variable_ex(vs, funcName, NULL, FVM_FUNC);
      if (!funcVar)
      {
        E_ERROR_SS(expr->pos, "Function '" SS_FMT "' not found!", funcName);
        return NULL;
      }

      node_function_definition_t *varFuncDef = &funcVar->as.funcDef;

      // Check if the argument count is equal.
      if (funcNode->args.count != varFuncDef->args.count)
      {
        if (varFuncDef->args.count == 1)
          E_ERROR_SS(expr->pos, SS_FMT "() takes '1' argument!", &varFuncDef->name);
        else
          E_ERROR_SS_2(expr->pos, SS_FMT "() takes '%zu' arguments!", &varFuncDef->name, varFuncDef->args.count);
        return NULL;
      }

      if (!vs_call_stack_item_depth_check_valid(callStack, CSI_FUNC_DEF_VAR, funcName))
      {
        E_ERROR_SS(expr->pos, "Recursion in function '" SS_FMT "' detected!", funcName);
        return NULL;
      }

      node_func_args_t *funcArgs = &funcNode->args;
      node_func_args_t evaluatedFuncArgs = {0};

      for (size_t i = 0; i < funcArgs->count; ++i)
      {
        node_t *funcArg = node_func_args_at(funcArgs, i);
        node_t *evaluatedArg = ast_eval_ex(arena, vs, funcArg, callStack);
        if (!evaluatedArg)
          return NULL;
        node_func_args_append(arena, &evaluatedFuncArgs, evaluatedArg);
      }

      vs_push_func_args(arena, vs, varFuncDef, &evaluatedFuncArgs);
      vs_call_stack_push(arena, callStack, funcName, CSI_FUNC_DEF_VAR);

      // TODO: Implement arena-rewind!
      //       - Implement a persistent_arena and eval_arena only for ast_eval(..)
      //       - All persistent values like tokens from lexing, variables and raw expression AST's from each line, call-stack, func-arg-stack's stay in the persistent_arena (the main arena)
      //       - The eval-arena will only be used inside ast_eval() and uses rewinding to save memory. Must be an extra arena, else func-arg-stack's will be invalidated in some big scripts like integral.
      // arena_mark_t mark = arena_snapshot(arena);

      node_t *resultNode = ast_eval_ex(arena, vs, varFuncDef->expression, callStack);
      vs_call_stack_pop(callStack);
      vs_pop_func_args(vs, varFuncDef);

      // return arena_rewind_and_preserve_constant(arena, mark, expr->pos, resultNode);

      if (!resultNode)
        return NULL;

      constant_value_t result = node_constant_to_value(arena, vs, resultNode, callStack, &isError);
      if (isError)
        return NULL;

      return node_constant(arena, expr->pos, base_node_constant(result));
    }
    case FN_COUNT:
    default:
      UNREACHABLE("Invalid func-node-type!");
    }
  }
  case NT_PAREN:
  {
    node_paren_t *parenNode = &expr->as.paren;
    node_t *child = ast_eval_ex(arena, vs, parenNode->child, callStack);
    if (!child)
      return NULL;

    constant_value_t valueConst = node_constant_to_value(arena, vs, child, callStack, &isError);
    if (isError)
      return NULL;

    return node_constant(arena, expr->pos, base_node_constant(valueConst));
  }
  case NT_COUNT:
  default:
    UNREACHABLE("Invalid node-type!");
  }
}

ast_eval_res_t ast_eval(arena_t *arena, node_variable_store_t *vs, node_t *expr)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(expr);

  vs_call_stack_t callStack = {0};
  node_t *evaluatedNode = ast_eval_ex(arena, vs, expr, &callStack);
  assert(callStack.count == 0);

  if (!evaluatedNode)
    return ast_eval_res_error();

  bool isError = false;
  constant_value_t result = node_constant_to_value(arena, vs, evaluatedNode, &callStack, &isError);
  if (isError)
    return ast_eval_res_error();

  return ast_eval_res_success(result);
}

void node_print_result(arena_t *arena, node_variable_store_t *vs, node_t *root)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(root);

  ast_eval_res_t result = ast_eval(arena, vs, root);

  printf(">>> ");

  if (result.isError)
    printf("\033[31mERROR\033[0m\n");
  else
  {
    switch (result.value.type)
    {
    case CVT_BOOLEAN:
      printf("\033[32m%s\033[0m\n", bool_cstr(result.value.as.boolean));
      break;
    case CVT_INTEGER:
      printf("\033[32m" INTEGER_PRINT_FORMAT "\033[0m\n", result.value.as.integerValue);
      break;
    case CVT_FLOAT:
      printf("\033[32m" FLOAT_PRINT_FORMAT "\033[0m\n", result.value.as.floatValue);
      break;
    case CVT_LIST:
    {
      list_constant_value_t *listVal = &result.value.as.list;

      printf("[");

      for (size_t i = 0; i < listVal->count; ++i)
      {
        node_t *item = list_const_val_at(listVal, i);
        ASSERT_NULL(item);
        assert(item->type == NT_CONSTANT);

        node_const_t *constVal = &item->as.constant;
        assert(constVal->type == CN_VALUE);

        constant_value_t value = constVal->as.value;

        switch (value.type)
        {
        case CVT_INTEGER:
          printf("\033[32m" INTEGER_PRINT_FORMAT "\033[0m", value.as.integerValue);
          break;
        case CVT_FLOAT:
          printf("\033[32m" FLOAT_PRINT_FORMAT "\033[0m", value.as.floatValue);
          break;
        // Should not be allowed inside lists. Only numbers are valid.
        case CVT_BOOLEAN:
        case CVT_LIST:
        case CVT_COUNT:
        default:
          UNREACHABLE("Invalid constant-value-type!");
        }

        if (i + 1 < listVal->count)
          printf(", ");
      }

      printf("]\n");
    }
    break;
    case CVT_COUNT:
    default:
      UNREACHABLE("Invalid constant-value-type!");
    }
  }
}

void parser_eval(arena_t *arena, parser_t *parser)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(parser);

  if (!parser_contains_expressions(parser))
  {
    printf("No expressions found to evaluate.\n");
    return;
  }

  printf("Results:\n");

  for (size_t i = 0; i < parser->exprs.count; ++i)
  {
    node_t *root = node_exprs_at(&parser->exprs, i);

    printf("\033[30mEXPR-%zu\033[0m ", i + 1);

    if (root->type == NT_EXPR_HEADER)
    {
      // Print the header informations.
      node_expression_header_t *header = &root->as.exprHeader;
      printf("-> " SV_FMT "\n", SV_ARG(&header->input));
    }

    node_print_result(arena, &parser->vs, root);
  }
}

bool node_is_const(node_variable_store_t *vs, node_t *node, vs_call_stack_t *callStack)
{
  bool isArgTypeConst = node->type == NT_CONSTANT && node->as.constant.type != CN_VARIABLE;
  isArgTypeConst &= isArgTypeConst && node->as.constant.type == CN_VALUE && node->as.constant.as.value.type != CVT_LIST;
  bool isVariable = node->type == NT_CONSTANT && node->as.constant.type == CN_VARIABLE;
  if (isVariable)
  {
    node_variable_t *variableArg = vs_find_variable_func_arg(vs, &node->as.constant.as.variableName, callStack);
    isVariable &= variableArg != NULL;
  }
  isArgTypeConst |= isVariable;
  return isArgTypeConst;
}

void print_node_ex(arena_t *arena, node_variable_store_t *vs, node_t *node, bool indented, size_t depth, vs_call_stack_t *callStack)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(node);
  ASSERT_NULL(callStack);

  switch (node->type)
  {
  case NT_EXPR_HEADER:
  {
    node_expression_header_t *headerNode = &node->as.exprHeader;

    _PRINT_DEPTH_SPACES(indented, depth);
    printf("%s(", nodeTypeNames[node->type]);
    if (indented)
      printf("\n");
    _PRINT_DEPTH_SPACES(indented, depth + 1);
    printf("expression -> \033[30m\"" SV_FMT "\"\033[0m", SV_ARG(&headerNode->input));
    printf(", %s", indented ? "\n" : " ");
    _PRINT_DEPTH_SPACES(indented, depth + 1);
    printf("root -> %s", indented ? "\n" : " ");
    print_node_ex(arena, vs, headerNode->child, indented, depth + 2, callStack);
    if (indented)
      printf("\n");
    _PRINT_DEPTH_SPACES(indented, depth);
    printf(")");
  }
  break;
  case NT_UNARY:
  {
    node_unary_t *unaryNode = &node->as.unary;
    node_t *child = unaryNode->child;

    if (unaryNode->type >= NU_COUNT)
      UNREACHABLE("Invalid node-unary-type!");

    _PRINT_DEPTH_SPACES(indented, depth);
    print_unary_type_name(unaryNode->type);
    printf("(");
    bool isChildConst = node_is_const(vs, child, callStack);
    if (indented && !isChildConst)
      printf("\n");
    print_node_ex(arena, vs, child, indented, !isChildConst ? depth + 1 : 0, callStack);
    if (indented && !isChildConst)
      printf("\n");
    _PRINT_DEPTH_SPACES(indented, !isChildConst ? depth : 0);
    printf(")");
  }
  break;
  case NT_POSTFIX:
  {
    node_postfix_t *postfixNode = &node->as.postfix;
    node_t *child = postfixNode->child;
    ASSERT_NULL(child);
    if (postfixNode->type >= NP_COUNT)
      UNREACHABLE("Invalid node-postfix-type!");
    _PRINT_DEPTH_SPACES(indented, depth);
    print_postfix_type_name(postfixNode->type);
    printf("(");
    bool isChildConst = node_is_const(vs, child, callStack);
    switch (postfixNode->type)
    {
    case NP_FACULTY:
    {
      if (indented && !isChildConst)
        printf("\n");
      print_node_ex(arena, vs, child, indented, !isChildConst ? depth + 1 : 0, callStack);
      if (indented && !isChildConst)
        printf("\n");
    }
    break;
    case NP_LIST_AT_INDEX:
    {
      isChildConst = false;
      node_t *listIndex = postfixNode->listIndex;
      ASSERT_NULL(listIndex);
      if (indented)
        printf("\n");
      print_node_ex(arena, vs, child, indented, depth + 1, callStack);
      printf(",%s", indented ? "\n" : " ");
      print_node_ex(arena, vs, listIndex, indented, depth + 1, callStack);
      if (indented)
        printf("\n");
    }
    break;
    case NP_COUNT:
    default:
      UNREACHABLE("Invalid node-postfix-type!");
    }
    _PRINT_DEPTH_SPACES(indented, !isChildConst ? depth : 0);
    printf(")");
  }
  break;
  case NT_TERNARY:
  {
    node_ternary_t *ternary = &node->as.ternary;

    ASSERT_NULL(ternary->condition);
    ASSERT_NULL(ternary->trueBranch);
    ASSERT_NULL(ternary->falseBranch);

    _PRINT_DEPTH_SPACES(indented, depth);
    printf("%s(", nodeTypeNames[node->type]);
    if (indented)
      printf("\n");
    print_node_ex(arena, vs, ternary->condition, indented, depth + 1, callStack);
    printf(",%s", indented ? "\n" : " ");
    print_node_ex(arena, vs, ternary->trueBranch, indented, depth + 1, callStack);
    printf(",%s", indented ? "\n" : " ");
    print_node_ex(arena, vs, ternary->falseBranch, indented, depth + 1, callStack);
    if (indented)
      printf("\n");
    _PRINT_DEPTH_SPACES(indented, depth);
    printf(")");
  }
  break;
  case NT_RANGE_OP:
  {
    node_range_op_t *rangeOp = &node->as.rangeOp;

    ASSERT_NULL(rangeOp->start);
    ASSERT_NULL(rangeOp->end);

    _PRINT_DEPTH_SPACES(indented, depth);
    printf("%s(", nodeTypeNames[node->type]);
    if (indented)
      printf("\n");
    print_node_ex(arena, vs, rangeOp->start, indented, depth + 1, callStack);
    printf(",%s", indented ? "\n" : " ");
    print_node_ex(arena, vs, rangeOp->end, indented, depth + 1, callStack);
    if (rangeOp->step)
    {
      printf(",%s", indented ? "\n" : " ");
      print_node_ex(arena, vs, rangeOp->step, indented, depth + 1, callStack);
    }
    if (indented)
      printf("\n");
    _PRINT_DEPTH_SPACES(indented, depth);
    printf(")");
  }
  break;
  case NT_CONSTANT:
  {
    node_const_t *constantNode = &node->as.constant;

    _PRINT_DEPTH_SPACES(indented, depth);

    switch (constantNode->type)
    {
    case CN_VALUE:
    {
      constant_value_t *constValue = &constantNode->as.value;

      switch (constValue->type)
      {
      case CVT_BOOLEAN:
        printf("\033[33m%s\033[0m", bool_cstr(constValue->as.boolean));
        break;
      case CVT_INTEGER:
        printf("\033[33m" INTEGER_PRINT_FORMAT "\033[0m", constValue->as.integerValue);
        break;
      case CVT_FLOAT:
        printf("\033[33m" FLOAT_PRINT_FORMAT "\033[0m", constValue->as.floatValue);
        break;
      case CVT_LIST:
      {
        list_constant_value_t *listValue = &constValue->as.list;
        printf("[");
        if (indented)
          printf("\n");
        for (size_t i = 0; i < listValue->count; ++i)
        {
          node_t *itemExpression = list_const_val_at(listValue, i);
          ASSERT_NULL(itemExpression);
          print_node_ex(arena, vs, itemExpression, indented, depth + 1, callStack);
          if (i + 1 < listValue->count)
            printf(",%s", indented ? "\n" : " ");
        }
        if (indented)
          printf("\n");
        _PRINT_DEPTH_SPACES(indented, depth);
        printf("]");
      }
      break;
      case CVT_COUNT:
      default:
        UNREACHABLE("Invalid constant-value-type!");
      }
    }
    break;
    case CN_BUILDIN_CONST:
    {
      e_math_constant_type mc = constantNode->as.buildinConstant;
      if (mc == MC_INVALID)
        UNREACHABLE("Invalid math-constant-type!");

      printf("\033[36m%s\033[0m (\033[33m" FLOAT_PRINT_FORMAT "\033[0m, %s)", mathConstantTypeIdentifiers[mc], mathConstantTypeValues[mc], mathConstantTypeNames[mc]);
    }
    break;
    case CN_VARIABLE:
    {
      node_variable_t *variable = vs_find_variable_func_arg(vs, &constantNode->as.variableName, callStack);

      if (variable)
      {
        printf("\033[34m" SS_FMT "\033[0m", SS_ARG(&constantNode->as.variableName));
      }
      else
      {
        variable = vs_find_variable_ex(vs, &constantNode->as.variableName, NULL, FVM_CONST);

        // Function argument.
        if (variable)
        {
          printf("\033[35m" SS_FMT "\033[0m", SS_ARG(&constantNode->as.variableName));

          if (!vs_call_stack_item_depth_check_valid_ex(callStack, CSI_GLOBAL_VAR, &variable->as.varDef.name, CALL_STACK_MAX_RECURSION_PRINT_DEPTH))
          {
            printf(" -> \033[31m[Recursion Detected]\033[0m");
            break;
          }

          printf(" ->%s", indented ? "\n" : " ");

          node_t *varExpression = try_get_node_variable_expression(variable);
          ASSERT_NULL(varExpression);

          vs_call_stack_push(arena, callStack, &variable->as.varDef.name, CSI_GLOBAL_VAR);
          print_node_ex(arena, vs, varExpression, indented, depth + 1, callStack);
          vs_call_stack_pop(callStack);
        }
      }

      // Normal variable
      if (!variable)
      {
        printf("\033[35m" SS_FMT "\033[0m", SS_ARG(&constantNode->as.variableName));
        printf(" -> \033[31m[Variable Not Found]\033[0m");
      }
    }
    break;
    case CN_COUNT:
    default:
      UNREACHABLE("Invalid constant-node-type!");
    }
  }
  break;
  case NT_BINOP:
  {
    node_binop_t *binop = &node->as.binop;

    ASSERT_NULL(binop->lhs);
    ASSERT_NULL(binop->rhs);

    if (binop->type >= OP_COUNT)
      UNREACHABLE("Invalid operator-type!");

    _PRINT_DEPTH_SPACES(indented, depth);
    printf("%s(", operatorTypeNames[binop->type]);
    if (indented)
      printf("\n");
    print_node_ex(arena, vs, binop->lhs, indented, depth + 1, callStack);
    printf(",%s", indented ? "\n" : " ");
    print_node_ex(arena, vs, binop->rhs, indented, depth + 1, callStack);
    if (indented)
      printf("\n");
    _PRINT_DEPTH_SPACES(indented, depth);
    printf(")");
  }
  break;
  case NT_FUNCTION:
  {
    node_func_t *funcNode = &node->as.func;

    bool isError = false;

    _PRINT_DEPTH_SPACES(indented, depth);

    switch (funcNode->type)
    {
    case FN_BUILDIN_FUNC:
    {
      if (funcNode->as.buildinFunc >= FT_COUNT)
        UNREACHABLE("Invalid function-type!");

      printf("%s(", functionTypeIdentifiers[funcNode->as.buildinFunc]);
    }
    break;
    case FN_VARIABLE:
    {
      string_slice_t *funcName = &funcNode->as.variableName;

      printf("\033[35m" SS_FMT "\033[0m", SS_ARG(funcName));

      if (!vs_variable_name_exists_ex(vs, funcName, NULL, FVM_FUNC))
      {
        printf("(...) -> \033[31m[Function Not Found]\033[0m");
        isError = true;
        break;
      }

      if (!vs_call_stack_item_depth_check_valid_ex(callStack, CSI_FUNC_VAR, funcName, CALL_STACK_MAX_RECURSION_PRINT_DEPTH) ||
          !vs_call_stack_item_depth_check_valid_ex(callStack, CSI_FUNC_DEF_VAR, funcName, CALL_STACK_MAX_RECURSION_PRINT_DEPTH))
      {
        printf("(...) -> \033[31m[Recursion Detected]\033[0m");
        isError = true;
        break;
      }

      printf("(");
    }
    break;
    case FN_COUNT:
    default:
      UNREACHABLE("Invalid func-node-type!");
    }

    if (isError)
      break;

    node_func_args_t *args = &funcNode->args;

    if (node_func_args_emtpy(args))
      UNREACHABLE("No arguments found in function node!");

    if (funcNode->type == FN_VARIABLE)
      vs_call_stack_push(arena, callStack, &funcNode->as.variableName, CSI_FUNC_VAR);

    bool isArgTypeConst = false;
    if (args->count == 1)
      isArgTypeConst = node_is_const(vs, node_func_args_at(args, 0), callStack);
    if (indented && !isArgTypeConst)
      printf("\n");
    for (size_t i = 0; i < args->count; ++i)
    {
      node_t *argExpression = node_func_args_at(args, i);
      print_node_ex(arena, vs, argExpression, indented, !isArgTypeConst ? depth + 1 : 0, callStack);
      if (i + 1 < args->count && !isArgTypeConst)
        printf(",%s", indented ? "\n" : " ");
    }
    if (indented && !isArgTypeConst)
      printf("\n");
    _PRINT_DEPTH_SPACES(indented, !isArgTypeConst ? depth : 0);
    printf(")");

    if (funcNode->type == FN_VARIABLE)
      vs_call_stack_pop(callStack);
  }
  break;
  case NT_PAREN:
  {
    node_paren_t *parenNode = &node->as.paren;
    node_t *child = parenNode->child;

    _PRINT_DEPTH_SPACES(indented, depth);

    printf("%s(", nodeTypeNames[node->type]);

    bool isChildConst = node_is_const(vs, child, callStack);

    if (indented && !isChildConst)
      printf("\n");

    print_node_ex(arena, vs, child, indented, !isChildConst ? depth + 1 : 0, callStack);

    if (indented && !isChildConst)
      printf("\n");

    _PRINT_DEPTH_SPACES(indented, !isChildConst ? depth : 0);

    printf(")");
  }
  break;
  case NT_COUNT:
  default:
    UNREACHABLE("Invalid node-type!");
  }
}

void print_node(arena_t *arena, node_variable_store_t *vs, node_t *root, bool indented)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(root);

  vs_call_stack_t callStack = {0};

  printf("Printing expression:\n");
  print_node_ex(arena, vs, root, indented, 0, &callStack);

  assert(callStack.count == 0);

  printf("\n");
}

void print_node_simple(arena_t *arena, node_t *node, bool indented)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(node);

  node_variable_store_t vs = {0};
  print_node(arena, &vs, node, indented);
}

void print_expressions(arena_t *arena, node_variable_store_t *vs, node_expressions_list_t *exprs, bool indented, bool printNewLineBetween)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(vs);
  ASSERT_NULL(exprs);

  if (node_exprs_empty(exprs))
  {
    printf("No expressions found.\n");
    return;
  }

  vs_call_stack_t callStack = {0};

  printf("Printing expressions (%zu):\n", exprs->count);

  for (size_t i = 0; i < exprs->count; ++i)
  {
    node_t *expr = node_exprs_at(exprs, i);

    printf("\033[30mEXPR-%zu\033[0m ->%s", i + 1, indented ? "\n" : " ");
    print_node_ex(arena, vs, expr, indented, 1, &callStack);
    printf("\n");

    assert(callStack.count == 0);

    if (printNewLineBetween && i < exprs->count - 1)
      printf("\n");
  }
}

void print_parser(arena_t *arena, parser_t *parser, bool indented, bool showVariableValues, bool printNewLineBetween)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(parser);

  print_variables(arena, &parser->vs, showVariableValues, indented, printNewLineBetween);
  printf("\n");
  print_expressions(arena, &parser->vs, &parser->exprs, indented, printNewLineBetween);
}

bool handle_test_result(arena_t *arena, node_test_t *test, const char *name, ast_eval_res_t *evalResult)
{
  ASSERT_NULL(arena);
  ASSERT_NULL(test);
  ASSERT_NULL(name);
  ASSERT_NULL(evalResult);

  if (test->shouldFail)
  {
    if (!evalResult->isError)
    {
      G_ERROR("Evaluation should have failed but did not!");

      return false;
    }

    printf("Evaluation failed as expected.\n");
  }
  else
  {
    if (evalResult->isError)
      return false;

    printf("%s = ", name);

    switch (evalResult->value.type)
    {
    case CVT_BOOLEAN:
      printf("%s", bool_cstr(evalResult->value.as.boolean));
      break;
    case CVT_INTEGER:
      printf(INTEGER_PRINT_FORMAT, evalResult->value.as.integerValue);
      break;
    case CVT_FLOAT:
      printf(FLOAT_PRINT_FORMAT, evalResult->value.as.floatValue);
      break;
    case CVT_LIST:
    {
      list_constant_value_t *listVal = &evalResult->value.as.list;

      printf("[");

      for (size_t i = 0; i < listVal->count; ++i)
      {
        node_t *currNode = list_const_val_at(listVal, i);
        ASSERT_NULL(currNode);
        assert(currNode->type == NT_CONSTANT);

        node_const_t *constVal = &currNode->as.constant;
        assert(constVal->type == CN_VALUE);

        constant_value_t value = constVal->as.value;

        switch (value.type)
        {
        case CVT_INTEGER:
          printf(INTEGER_PRINT_FORMAT, value.as.integerValue);
          break;
        case CVT_FLOAT:
          printf(FLOAT_PRINT_FORMAT, value.as.floatValue);
          break;
        case CVT_LIST:
        case CVT_BOOLEAN:
        case CVT_COUNT:
        default:
          UNREACHABLE("Invalid constant-value-type!");
        }

        if (i + 1 < listVal->count)
          printf(", ");
      }

      printf("]");
    }
    break;
    case CVT_COUNT:
    default:
      UNREACHABLE("Invalid constant-value-type!");
    }

    printf("\n");

    e_constant_value_to_double_err_type error = CVDC_OK;
    double64_t res = constant_value_to_floating_point_num(evalResult->value, &error);
    if (error != CVDC_OK)
    {
      G_ERROR("Evaluated result is not convertible to a double!");
      return false;
    }

    // TODO: Change max decimal digits which get compared to a bigger number (in the tests all values expecte values must be changed to these amount of decimal places).
    if (!compare_floating_point_num(res, test->expectedResult, 5))
    {
      G_ERROR("Evaluated result not equal to expected value!");
      return false;
    }
  }

  printf("\033[32mPASSED\033[0m\n");
  return true;
}

bool execute_test(arena_t *arena, node_variable_store_t *vs, node_test_t *test, bool verbose, bool indented)
{
  printf("\n");

  if (verbose)
  {
    printf("Internal tree:\n\n");
    print_node(arena, vs, test->expressionTree, indented);
    printf("\n");
  }

  bool genIsError = false;

  tokenizer_t tokenizer = tokenizer_execute_cstr(arena, test->input);
  if (!tokenizer_is_valid(&tokenizer))
    genIsError = true;

  lexer_t lexer = lexer_execute(arena, &tokenizer);
  if (!lex_is_valid(&lexer))
    genIsError = true;

  node_t *generatedTree = NULL;
  if (!genIsError)
    generatedTree = try_parse_expression_without_equals(arena, &lexer, &genIsError);
  if (genIsError || !generatedTree)
    genIsError = true;

  if (verbose)
  {
    printf("Generated tree:\n\n");
    if (!genIsError)
      print_node(arena, vs, generatedTree, indented);
    else
      fprintf(stderr, "\033[31mERROR: Parsing failed!\033[0m\n");
    printf("\n");
  }

  printf("Input           = %s\n", test->input);

  if (!test->shouldFail)
    printf("Expected        = " FLOAT_PRINT_FORMAT "\n", test->expectedResult);

  ast_eval_res_t evalResultGivenTree = ast_eval(arena, vs, test->expressionTree);
  bool res1 = handle_test_result(arena, test, "Given-Tree     ", &evalResultGivenTree);

  bool res2 = false;
  if (!genIsError)
  {
    ast_eval_res_t evalResultGeneratedTree = ast_eval(arena, vs, generatedTree);
    res2 = handle_test_result(arena, test, "Generated-Tree ", &evalResultGeneratedTree);
  }
  else
    fprintf(stderr, "Generated-Tree  = \033[31mERROR\033[0m\n");

  return res1 && res2;
}

bool execute_tests(arena_t *arena, node_variable_store_t *vs, node_test_t *tests, size_t totalTests, bool verbose)
{
  printf("Executing all tests:\n\n");

  size_t failedTests = 0;

  for (size_t i = 0; i < totalTests; ++i)
  {
    printf("\033[30mTest %zu:\033[0m\n", i + 1);
    if (!execute_test(arena, vs, &tests[i], verbose, true))
      ++failedTests;
    printf("\n");
  }

  printf("Tests executed: %zu\n", totalTests);
  printf("Successful tests: %zu\n", totalTests - failedTests);
  printf("Failed tests: %zu\n", failedTests);

  return failedTests == 0;
}

#endif // _PARSER_H_
