# c-calc

A simple linux terminal calculator written in C which can parse a given mathematical expression and evaluate it.

<br>

**Implemented program modes:**
| **Mode** | **Description** |
|--|--|
| **Simple-CLI** | Directly execute a simple math expression while calling the program with 'ccalc input -i "EXPRESSION"'. |
| **Full-CLI** | Open a special cli where you can enter as many lines as you want and each line gets directly evaluated or of a variable was entered it stores that in the internal variable-store. |
| **File** | Makes it way easier to write complex and big scripts with multiple variables and custom functions and multiple expressions which should get evaluated. Can be used like 'ccalc input -f "FILE-NAME"'. |
| **Linker** | If you already have some files with big custom function or constant variable definitions and want to easily reuse them in another file without having to copy them everytime use the linker like 'ccalc input -l "FILE-NAME"'. The '-f' flag can be used here, then the given file gets linked with the given linker-file. |

<br>

## Math rules

### Order of operations

![PEMDAS](https://static.qumath.in/static/website/old-cdn-static/gurpreet-numbers-seo-03-1614774781.png)

<br>

## Whats supported?

**Supported Types:**
| **Type** | **Description** | **Example usage** |
|--|--|--|
| **Boolean** | A boolean type for handling boolean operators or when numbers get checked against each other. | x = 10 > 5 -> **true** |
| **Long** | A non decimal number type. Some functions might need a non decimal number as an argument. | x = 10 + 5 -> **15** |
| **Double** | A decimal number for most operations. | x = 10.5 * 2 -> **21.0** |
| **List** | A list implementation for storing multiple numbers (Long/Double) and to simplify executing functions on multiple numbers like calculating the sum of all values. | x = [2.245, 3, 23.5, 12] -> suml(x) -> **40.745** |

<br>

**Supported operators:**
| **Operator** | **Precedence** | **Right-Associative** | **Description** | **Returns** |
|--|--|--|--|--|
| **\|\|** | 0 | No | Checks if the left or right expressions are true, only works on booleans. | Boolean |
| **&&** | 1 | No | Checks if the left and right expressions are true, only works on booleans. | Boolean |
| **\|** | 2 | No | Bitwise OR of two numbers. | Number |
| **^^** | 3 | No | Bitwise XOR of two numbers. | Number |
| **&** | 4 | No | Bitwise AND of two numbers. | Number |
| **==** | 5 | No | Checks if the first number is equals to the second. | Boolean |
| **!=** | 5 | No | Checks if the first number is not equals to the second. | Boolean |
| **<** | 6 | No | Checks if the first number is smaller than the second. | Boolean |
| **>** | 6 | No | Checks if the first number is bigger than the second. | Boolean |
| **<=** | 6 | No | Checks if the first number is smaller than or equals to the second. | Boolean |
| **>=** | 6 | No | Checks if the first number is bigger than or equals to the second. | Boolean |
| **<<** | 7 | No | Bitwise left-shift the first number by the second. | Number |
| **>>** | 7 | No | Bitwise right-shift the first number by the second. | Number |
| **+** | 8 | No | Add two numbers. | Number |
| **-** | 8 | No | Substract the second from the first number. | Number |
| **\*** | 9 | No | Product of two numbers. | Number |
| **/** | 9 | No | Divides two numbers. | Number |
| **%** | 9 | No | Modulo operator. Returns the remainder of dividing two numbers. | Number |
| **^** | 10 | Yes | Number one to the power of the second number. | Number |

<br>

**Supported unary operators:**
| **Operator** | **Description** | **Usage** | **Example** | **Returns** |
|--|--|--|--|--|
| **+** | Positive number | +x | +(10 * 2) = 20 | Number |
| **-** | Negative number | -x | -(10 * 2) = -20 | Number |
| **!** | Boolean NOT | !x | !(10 >= 15) = true | Boolean |
| **~** | Bitwise NOT | ~x | !10 = -11 | Number |

<br>

**Supported postfix operators:**
| **Operator** | **Description** | **Usage** | **Example** | **Returns** |
|--|--|--|--|--|
| **!** | The faculty of a number | x! | 5! = 120 | Number |
| **[x]** | List-Item at index x | list[x] | [1,2,3][1] = 2 | Number |

<br>

**What else is supported:**
| **Operator** | **Description** | **Usage** | **Example** | **Returns** |
|--|--|--|--|--|
| **..** | The range operator. Used instead of stepl() to create interpolated lists from start to end with a stepsize of step. | 0..4 or 0..2..4 or 4..-2..0 | [0, 1, 2, 3, 4] or [0, 2, 4] or [4, 2, 0] | List |
| **?:** | Ternary operator. Used for handling statements and different execution branches depending on a condition. | a > b ? a : b | fac(n) = n <= 1 ? 1 : n * fac(n - 1) | Not specific (Number/List/Boolean/..) |

<br>

**Implemented constants:**
| **Usage** | **Description** |
|--|--|
| **PI** | Pi |
| **TAU** | Tau |
| **PHI** | Phi |
| **EN** | Euler's number |
| **EC** | Euler's constant |
| **OC** | Omega constant |
| **GC** | Gauss's constant |

<br>

**Supported functions:**
| **Usage** | **Description** |
|--|--|
| **sqrt(x)** | Returns the square root of x. |
| **cbrt(x)** | Returns the 3rd square root of x. |
| **hypot(x)** | Returns the save hypotenuse of x and y. |
| **exp(x)** | Returns the value of EN raised to the x'th power. |
| **exp2(x)** | Returns the value of 2 raised to the power of x. |
| **expm1(x)** | Returns EN raised to the power x minus one: EN^x-1. Could have higher accuracy with small values then: exp(x) - 1. |
| **min(x, y)** | Returns the smallest value of the two. |
| **max(x, y)** | Returns the highest value of the two. |
| **round(x)** | Round to nearest, half away from zero. |
| **abs(x)** | Returns the absolute of x. |
| **floor(x)** | Takes a real number x and returns the greatest integer less than or equal to x. |
| **ceil(x)** | Maps a real number x to the smallest integer greater than or equal to x. |
| **ldexp(x, exponent)** | Returns x multiplied by 2 raised to the power of exponent. |
| **sin(x)** | Returns the sine of a radian angle x. |
| **asin(x)** | Returns the arc sine of x in radians. |
| **sinh(x)** | Returns the hyperbolic sine of x. |
| **cos(x)** | Returns the cosine of a radian angle x. |
| **acos(x)** | Returns the arc cosine of x in radians. |
| **cosh(x)** | Returns the hyperbolic cosine of x. |
| **tan(x)** | Returns the tangent of a given angle x. |
| **atan(x)** | Returns the arc tangent of x in radians. |
| **tanh(x)** | Returns the hyperbolic tangent of x. |
| **atan2(x, y)** | Returns the angle theta from the conversion of rectangular coordinates (x, y) to polar coordinates (r, theta). |
| **ln(x)** | Returns the natural logarithm (base-e logarithm) of x. |
| **log10(x)** | Returns the common logarithm (base-10 logarithm) of x. |
| **lenl(l)** | Returns the length of the given list l. |
| **rangel(n, x)** | Returns a list of length n where all values are set to x. |
| **linespacel(start, end, n)** | Returns a list with n values, interpolated from start to including end. |
| **stepl(start, end, step)** | Returns a list with interpolated values from start to end with the given step-size. |
| **suml(l)** | Returns the summation of all items inside the list l. |
| **prodl(l)** | Returns the product of all items inside the list l. |
| **minl(l)** | Returns the smallest value inside the given list l. |
| **maxl(l)** | Returns the biggest value inside the given list l. |
| **dotl(l1, l2)** | Returns the dot product of the two given vectors. |

<br>

### Variable Definitions

Variables can be used in the CLI mode and the script-files.

```
test = 10 + 5 * cos(PI * 1.5)
```
A constant variable definition.
```
test(x, y) = 10 + x * cos(PI * y)
```
A function definition.

<br>

### Comments

Comments can be written inside script-files wherever you want. This allows you to write descriptions or documentations directly inside the scripts.
To activate a comment block just start with the character **'#'**.

**Usage:**
```
# This is a comment!
x = 10 + 20 ^ PI

# This is another comment!
= sqrt(x ^ 2)
```

<br>

## Verbose execution example

First 'make' the project and then run the following command for a simple test:

**Input**:
```
ccalc input -v -i "100.53 + sqrt(3.5 - EN) + cos(44.23 * 6.4^2) / 8.3 + ln(10) - PI + ln(5^EC)"
```

**Tokenizer Output:**
```
Printing tokenenized input (33 tokens):
Number('100.53'), len=6
Literal('+'), len=1
Identifier('sqrt'), len=4
Literal('('), len=1
Number('3.5'), len=3
Literal('-'), len=1
Identifier('EN'), len=2
Literal(')'), len=1
Literal('+'), len=1
Identifier('cos'), len=3
Literal('('), len=1
Number('44.23'), len=5
Literal('*'), len=1
Number('6.4'), len=3
Literal('^'), len=1
Number('2'), len=1
Literal(')'), len=1
Literal('/'), len=1
Number('8.3'), len=3
Literal('+'), len=1
Identifier('ln'), len=2
Literal('('), len=1
Number('10'), len=2
Literal(')'), len=1
Literal('-'), len=1
Identifier('PI'), len=2
Literal('+'), len=1
Identifier('ln'), len=2
Literal('('), len=1
Number('5'), len=1
Literal('^'), len=1
Identifier('EC'), len=2
Literal(')'), len=1
```

**Lexer Output:**
```
Printing lexed tokens (34 tokens):
Number(100.53000, DOUBLE)
Operator(plus): precedence: 8, right-associative: false
Symbol('sqrt'): Function(Square-Root)
Parenthesis(Open-Paren)
Number(3.50000, DOUBLE)
Operator(minus): precedence: 8, right-associative: false
Symbol('EN'): Math-Constant(2.71828, Euler's number)
Parenthesis(Close-Paren)
Operator(plus): precedence: 8, right-associative: false
Symbol('cos'): Function(Cosinus)
Parenthesis(Open-Paren)
Number(44.23000, DOUBLE)
Operator(multiply): precedence: 9, right-associative: false
Number(6.40000, DOUBLE)
Operator(power): precedence: 10, right-associative: true
Number(2, LONG)
Parenthesis(Close-Paren)
Operator(divide): precedence: 9, right-associative: false
Number(8.30000, DOUBLE)
Operator(plus): precedence: 8, right-associative: false
Symbol('ln'): Function(Natural-Logarithm)
Parenthesis(Open-Paren)
Number(10, LONG)
Parenthesis(Close-Paren)
Operator(minus): precedence: 8, right-associative: false
Symbol('PI'): Math-Constant(3.14159, Pi)
Operator(plus): precedence: 8, right-associative: false
Symbol('ln'): Function(Natural-Logarithm)
Parenthesis(Open-Paren)
Number(5, LONG)
Operator(power): precedence: 10, right-associative: true
Symbol('EC'): Math-Constant(0.57722, Euler's constant)
Parenthesis(Close-Paren)
EndOfFile
```

**Parsed AST:**
```
Printing expressions (1):
EXPR-1 ->
   plus(
      minus(
         plus(
            plus(
               plus(
                  100.53000,
                  sqrt(
                     minus(
                        3.50000,
                        EN (2.71828, Euler's number)
                     )
                  )
               ),
               divide(
                  cos(
                     multiply(
                        44.23000,
                        power(
                           6.40000,
                           2
                        )
                     )
                  ),
                  8.30000
               )
            ),
            ln(10)
         ),
         PI (3.14159, Pi)
      ),
      ln(
         power(
            5,
            EC (0.57722, Euler's constant)
         )
      )
   )
```

**Evaluated result:**
```
Results:
EXPR-1 >>> 101.44295
```

<br>

## build

Just run the following commands to build and test the demo.

```
make | make debug | make release
```
Tries to build the project.
```
make run
```
Runs the project if already build else it builds it and then runs it automatically.
```
make clean
```
Cleans the project from all build/object files.
```
make [remake | remakeDebug | remakeRelease]
```
This command tries to clean the project and then builds it again.
```
make check[1-11]
```
Runs 'valgrind' to check for memory leaks.
```
make test[1-2]
```
Runs premade tests.
