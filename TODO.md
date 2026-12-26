# TODO

## Main functionality

- [X] Tokenizer: Converts the input string to valid tokens and checks for invalid characters. Input string must be e.g.: "100.53 + PI * (53.21 - 34) / 2.5 + sqrt(5 ^ EN)".
- [X] Implement the usage of negative numbers like e.g. '5 * -3'.
- [X] Lexer: Is an extension to the tokenizer which adds additional meta data to the tokens like what type of token and extra values like converted value literal or operator type. Also it checks for invalid tokens.
- [X] AST: Implement the AST with nodes.
- [X] Evaluator: Evaluates the AST to get the final result value.
- [X] Semantics checking: Checks if the input (lexed tokens) has correct syntax.
- [X] Parser: Converts the lexed tokens to an AST (abstract syntax tree) for checking e.g. the "order of operations" of the math equation.
- [X] Simple user-friendly CLI with a few basic commands for evaluating simple single line math expressions.

## Missing extras

- [X] Implement the usage of multiple function arguments with the ',' seperator so more complex functions can be Implemented.
- [X] Handling of float values (not like currently with an extra 'Comma' token but with a different number type literal in the unit f.e.)
- [X] Arena Allocator implementation in the parser for easy memory management
- [X] Variables and variable assignments and storing variables while running for e.g. multi line math expressions. Rethink if variable assignments should use the '=' literal or a custom assignment symbol like ':='.
- [X] Custom functions like variables that take one or multiple parameters/variables. These need to be checked for duplicates and also if it is a standard function like f.e 'sqrt'.
- [X] Implement file handling for writing simple to complex multi line math expressions in a seperate file. This could be used like a programming language for math expressions or equations with variable assignments and evaluations. Maybe the file could get parsed and all the equations and variables get evaluated and stored in memory. The program keeps running in a special mode where you can write a variable name and get its evaluated value. Another possibility could be to use variable and function assignments for handling more complex expressions and only allow 1 evaluation per file. So just 1 complete expression per file and to evaluate the final expression you write '= EXPRESSION WITH FUNCTIONS AND VARIABLES' at the end of the file.
- [X] Complex CLI interface with the possibility to enter multiple math expressions without having to restart the program. Here you could run the program and the program starts in full mode and expects a math expression per entered line. This goes hand in hand with the file parsing because it should work exactly the same. You just enter each line while it is running and get instant parsing errors if there are any.
- [X] Implement comments for files. These should only work in file mode. Comments would look like '... # COMMENT GOES HERE AND TAKES THE REST OF THE LINE.'.
- [X] Implement a linker, so often used functions can be pre written in one or multiple files, which only contain variable- and function-definitions for easy reusability. This would make it possible to use more complex and custom variables and functions in f.e single-mode where only the fewest features are active. The variables can also be used because they would work exactly the same way as the pre defined math-constants. Same with functions, because they also work the same way like the pre defined functions. The linking could be used with a specific cli command like '-l <FILE>' and could allow multiple calls for linking one or many different files. The linker than loads everything in memory and pre parses all definitions, so that the user input can be combined like it would be just a single file.
- [X] Recursion detection.
- [X] Recursion detection with max stack size greater 1.
- [X] Different constant value types, not only double. For example: long, double, list, ...
- [X] Implement list functions.
- [X] Implement equality checks. With this you could write f.e '5 + 10 == 20 - 5' and get f.e. 'true' or 'false'. Can later also be used for solving math equations for a specific variable.
- [ ] Implement local lambda functions for parsing functions to a function as an argument and give that function arg an internal value. Could be used for ranged functions like integral or getting extreme values of quadratic formulas.
- [ ] Implement new-line capabilities for files to break up a long math expression or f.e. function assignment into multiple lines. For this the '\' literal could be used like in c makros. The definitions would work exactly the same way as in a single line but it is easier to read and use in files. This should only work in files not in the cli. Or expressions could be parsed like in c with cells. A cell is a single expression but can be across multiple lines till a delimiter.
- [ ] Solving math expressions with variables and assignments.

## Operators

All planned operators.

### Unary operators

- [X] '+': Positive number: +x -> +(10 * 2) = 20
- [X] '-': Negative number: -x -> -(10 * 2) = -20
- [X] '!': Boolean NOT: !x -> !(10 >= 15) = true
- [X] '~': Bitwise NOT: ~x -> !10 = -11

### Postfix operators

- [X] '!': Faculty: x! -> 5! = 120
- [x] '[x]': List-Item at index x: [1,2,3][1] = 2

### Other operators

- [X] '..': List-Range: 0..4 -> [0,1,2,3,4], 0..2..4 -> [0,2,4]
- [x] '?:': Ternary statement: x < y ? x : y

### Operators

- [X] '+': Add two numbers. Returns a number.
- [X] '-': Substract the second from the first number. Returns a number.
- [X] '*': Product of two numbers. Returns a number.
- [X] '/': Divides two numbers. Returns a number.
- [X] '%': Modulo operator. Returns the remainder of dividing two numbers. Returns a number.
- [X] '^': Number one to the power of the second number. Returns a number.
- [X] '<': Checks if the first number is smaller than the second. Returns a boolean.
- [X] '>': Checks if the first number is bigger than the second. Returns a boolean.
- [X] '==': Checks if the first number is equals to the second. Returns a boolean.
- [X] '!=': Checks if the first number is not equals to the second. Returns a boolean.
- [X] '<=': Checks if the first number is smaller than or equals to the second. Returns a boolean.
- [X] '>=': Checks if the first number is bigger than or equals to the second. Returns a boolean.
- [X] '&&': Checks if the left and right expressions are true, only works on booleans. Returns a boolean.
- [X] '||': Checks if the left or right expressions are true, only works on booleans. Returns a boolean.
- [X] '&': Bitwise AND of two numbers. Returns a number.
- [X] '^^': Bitwise XOR of two numbers. Returns a number.
- [X] '|': Bitwise OR of two numbers. Returns a number.
- [X] '<<': Bitwise left-shift the first number by the second. Returns a number.
- [X] '>>': Bitwise right-shift the first number by the second. Returns a number.

### Keywords

- [ ] 'as': Could be used for casting a type to another. Could be a right associative operator. Example: "10.256 as int = 10", or "10 as float = 10.0"
- [ ] 'int'/'i64': Could be used for casting a type to another.
- [ ] 'float'/'f64': Could be used for casting a type to another.

## Standard Math-Functions

All planned functions. Some might need reconsiderations before implementation.

- [X] sqrt(x): Returns the square root of x.
- [X] cbrt(x): Returns the 3rd square root of x.
- [X] hypot(x): Returns the save hypotenuse of x and y.
- [X] exp(x): Returns the value of EN raised to the x'th power.
- [X] exp2(x): Returns the value of 2 raised to the power of x.
- [X] expm1(x): Returns EN raised to the power x minus one: EN^x-1. Could have higher accuracy with small values then: exp(x) - 1.
- [X] min(x, y): Returns the smallest value of the two.
- [X] max(x, y): Returns the highest value of the two.
- [X] round(x): Round to nearest, half away from zero.
- [X] abs(x): Returns the absolute of x.
- [X] floor(x): Takes a real number x and returns the greatest integer less than or equal to x.
- [X] ceil(x): Maps a real number x to the smallest integer greater than or equal to x.
- [X] ldexp(x, exponent): Returns x multiplied by 2 raised to the power of exponent.
- [X] sin(x): Returns the sine of a radian angle x.
- [X] asin(x): Returns the arc sine of x in radians.
- [X] sinh(x): Returns the hyperbolic sine of x.
- [X] cos(x): Returns the cosine of a radian angle x.
- [X] acos(x): Returns the arc cosine of x in radians.
- [X] cosh(x): Returns the hyperbolic cosine of x.
- [X] tan(x): Returns the tangent of a given angle x.
- [X] atan(x): Returns the arc tangent of x in radians.
- [X] tanh(x): Returns the hyperbolic tangent of x.
- [X] atan2(x, y): Returns the angle theta from the conversion of rectangular coordinates (x, y) to polar coordinates (r, theta).
- [X] ln(x): Returns the natural logarithm (base-e logarithm) of x.
- [X] log10(x): Returns the common logarithm (base-10 logarithm) of x.
- [X] lenl(x): Returns the number of items in the given list x.
- [X] suml(x): Returns the summation of all items inside the list x.
- [X] prodl(x): Returns the product of all items inside the list x.
- [X] minl(x): Returns the smallest value inside the given list x.
- [X] maxl(x): Returns the biggest value inside the given list x.
- [X] rangel(n, x): Returns a list of length n with all values set to x.
- [X] linespacel(start, end, n): Returns a list with n values, interpolated from start to including end.
- [X] stepl(start, end, step): Returns a list with interpolated values from start to end with the given step-size.
- [X] dotl(l1, l2): Returns the dot product of the two given vectors.
- [ ] Example: integral(a, b, x => f(x)): Returns the ranged integral from a to b.
- [ ] Example: maxr(a, b, x => f(x)): Returns the maximum between a and b.
- [ ] Example: minr(a, b, x => f(x)): Returns the minimum between a and b.
- [ ] Example: inflectr(a, b, x => f(x)): Returns the inflection-point between a and b.