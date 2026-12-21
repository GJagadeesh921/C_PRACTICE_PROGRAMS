# 01 · Basics, Input/Output and Data Types

## Concepts

### Structure of a C program
Every C program is made of **preprocessor directives** (`#include`), **functions**, and exactly one `main()` function where execution starts. `main` returns an `int` to the operating system: `0` means success.

```c
#include <stdio.h>      // preprocessor: copy the standard I/O header here
int main(void) {        // entry point
    printf("Hi\n");     // statement ends with ;
    return 0;           // exit status 0 = success
}
```

### Compilation stages
`source.c` → **preprocessor** (expands `#include`, `#define`) → **compiler** (C → assembly) → **assembler** (→ object file `.o`) → **linker** (joins object files + libraries) → executable.

### Data types
| Type | Typical size | Format specifier | Example |
|---|---|---|---|
| `char` | 1 byte | `%c` | `'A'` |
| `int` | 4 bytes | `%d` | `42` |
| `short` | 2 bytes | `%hd` | `100` |
| `long long` | 8 bytes | `%lld` | `9000000000LL` |
| `unsigned int` | 4 bytes | `%u` | `4000000000U` |
| `float` | 4 bytes (≈7 digits) | `%f` | `3.14f` |
| `double` | 8 bytes (≈15 digits) | `%lf` (scanf) / `%f` (printf) | `3.14159` |

Sizes depend on the platform; always check with `sizeof`. `sizeof` returns a `size_t`, printed with `%zu`.

### Input and output
- `printf(format, values...)` writes formatted text; `scanf(format, &variables...)` reads it. `scanf` needs the **address** (`&x`) of the variable — except for strings (an array name is already an address).
- `scanf` returns the number of items successfully read — check it to detect bad input.
- Width and precision: `%5d` (right-align in 5 spaces), `%-5d` (left-align), `%.2f` (2 decimals), `%08.3f` (zero-padded).

### Type conversion
- **Implicit (promotion):** in `int + double`, the `int` is converted to `double` automatically.
- **Explicit (cast):** `(double)a / b` forces floating-point division.
- Integer division truncates toward zero: `7 / 2 == 3`, `-7 / 2 == -3`.

## Programs in this folder

| # | Program | File |
|---|---|---|
| 1 | [Hello World](#1-hello-world) | [`hello_world.c`](hello_world.c) |
| 2 | [Data Types and Their Sizes](#2-data-types-and-their-sizes) | [`datatypes_sizes.c`](datatypes_sizes.c) |
| 3 | [Reading Input with scanf](#3-reading-input-with-scanf) | [`input_output.c`](input_output.c) |
| 4 | [Format Specifiers, Width and Precision](#4-format-specifiers-width-and-precision) | [`format_specifiers.c`](format_specifiers.c) |
| 5 | [Implicit and Explicit Type Conversion](#5-implicit-and-explicit-type-conversion) | [`type_conversion.c`](type_conversion.c) |

Compile and run any program:

```bash
gcc -std=c11 -Wall -Wextra program.c -o program -lm
./program
```

---

## 1. Hello World

**Problem:** Print a greeting — the smallest complete C program.

**Code:** [`hello_world.c`](hello_world.c)

```c
#include <stdio.h>

int main(void) {
    printf("Hello, World!\n");
    printf("Welcome to C programming.\n");
    return 0;
}
```

**Output:**

```text
Hello, World!
Welcome to C programming.
```

**How it works:**

- `#include <stdio.h>` brings in the declaration of `printf`.
- `\n` is the newline escape sequence; without it both lines would join.
- `return 0;` tells the operating system the program ended successfully.

---

## 2. Data Types and Their Sizes

**Problem:** Print the size and range of the basic data types on this machine.

**Code:** [`datatypes_sizes.c`](datatypes_sizes.c)

```c
#include <stdio.h>
#include <limits.h>
#include <float.h>

int main(void) {
    printf("%-12s %-6s %s\n", "Type", "Bytes", "Range");
    printf("%-12s %-6zu %d to %d\n", "char", sizeof(char), CHAR_MIN, CHAR_MAX);
    printf("%-12s %-6zu %d to %d\n", "short", sizeof(short), SHRT_MIN, SHRT_MAX);
    printf("%-12s %-6zu %d to %d\n", "int", sizeof(int), INT_MIN, INT_MAX);
    printf("%-12s %-6zu 0 to %u\n", "unsigned", sizeof(unsigned), UINT_MAX);
    printf("%-12s %-6zu %lld to %lld\n", "long long", sizeof(long long), LLONG_MIN, LLONG_MAX);
    printf("%-12s %-6zu %e to %e\n", "float", sizeof(float), FLT_MIN, FLT_MAX);
    printf("%-12s %-6zu %e to %e\n", "double", sizeof(double), DBL_MIN, DBL_MAX);
    return 0;
}
```

**Output:**

```text
Type         Bytes  Range
char         1      -128 to 127
short        2      -32768 to 32767
int          4      -2147483648 to 2147483647
unsigned     4      0 to 4294967295
long long    8      -9223372036854775808 to 9223372036854775807
float        4      1.175494e-38 to 3.402823e+38
double       8      2.225074e-308 to 1.797693e+308
```

**How it works:**

- `<limits.h>` and `<float.h>` define the minimum/maximum constants such as `INT_MAX`.
- `sizeof` gives the size in bytes as `size_t`, so it is printed with `%zu`.
- `%-12s` left-aligns text in a 12-character column, which makes a neat table.
- `FLT_MIN`/`DBL_MIN` are the smallest *positive normalized* values, not the most negative ones.

---

## 3. Reading Input with scanf

**Problem:** Read a student's name, age and CGPA and print them back neatly.

**Code:** [`input_output.c`](input_output.c)

```c
#include <stdio.h>

int main(void) {
    char name[30];
    int age;
    double cgpa;

    printf("Enter name, age and CGPA: ");
    if (scanf("%29s %d %lf", name, &age, &cgpa) != 3) {
        printf("Invalid input\n");
        return 1;
    }
    printf("\n--- Student Details ---\n");
    printf("Name : %s\n", name);
    printf("Age  : %d\n", age);
    printf("CGPA : %.2f\n", cgpa);
    return 0;
}
```

**Input** (from [`input_output_input.txt`](input_output_input.txt)):

```text
Ravi 20 8.756
```

Run with: `./program < input_output_input.txt`

**Output:**

```text
Enter name, age and CGPA: 
--- Student Details ---
Name : Ravi
Age  : 20
CGPA : 8.76
```

**How it works:**

- `%29s` reads at most 29 characters, leaving space for the terminating `'\0'` — this prevents buffer overflow.
- `name` has no `&` because an array name already gives the address of its first element.
- `%lf` is required for `double` in `scanf`; in `printf`, `%f` works for both float and double.
- Checking `scanf(...) != 3` detects input that does not match the format.
- `%.2f` rounds the CGPA to 2 decimal places (8.756 → 8.76).

---

## 4. Format Specifiers, Width and Precision

**Problem:** Show how width, precision, alignment and different bases change printed output.

**Code:** [`format_specifiers.c`](format_specifiers.c)

```c
#include <stdio.h>

int main(void) {
    int n = 255;
    double pi = 3.14159265;
    char ch = 'C';

    printf("Decimal     : %d\n", n);
    printf("Octal       : %o\n", n);
    printf("Hex (lower) : %x\n", n);
    printf("Hex (upper) : %#X\n", n);
    printf("Char & code : %c = %d\n", ch, ch);
    printf("Right align : [%6d]\n", n);
    printf("Left align  : [%-6d]\n", n);
    printf("Zero pad    : [%06d]\n", n);
    printf("Default     : %f\n", pi);
    printf("2 decimals  : %.2f\n", pi);
    printf("Width+prec  : [%10.3f]\n", pi);
    printf("Scientific  : %e\n", pi * 1e6);
    printf("Percent sign: 100%%\n");
    return 0;
}
```

**Output:**

```text
Decimal     : 255
Octal       : 377
Hex (lower) : ff
Hex (upper) : 0XFF
Char & code : C = 67
Right align : [   255]
Left align  : [255   ]
Zero pad    : [000255]
Default     : 3.141593
2 decimals  : 3.14
Width+prec  : [     3.142]
Scientific  : 3.141593e+06
Percent sign: 100%
```

**How it works:**

- `%o`, `%x`, `%X` print the same number in octal and hexadecimal; `#` adds the `0X` prefix.
- A `char` is a small integer, so `%d` prints its ASCII code (`'C'` = 67).
- A number before the specifier is the field **width**; `-` left-aligns and `0` pads with zeros.
- `.3` sets the **precision** — digits after the decimal point.
- `%%` prints a literal percent sign.

---

## 5. Implicit and Explicit Type Conversion

**Problem:** Demonstrate integer division, casting, promotion and truncation.

**Code:** [`type_conversion.c`](type_conversion.c)

```c
#include <stdio.h>

int main(void) {
    int a = 7, b = 2;
    printf("a / b            = %d\n", a / b);
    printf("a %% b            = %d\n", a % b);
    printf("(double)a / b    = %.2f\n", (double)a / b);
    printf("a / (double)b    = %.2f\n", a / (double)b);
    printf("(double)(a / b)  = %.2f\n", (double)(a / b));

    double d = 9.99;
    int t = (int)d;                 /* fractional part is dropped */
    printf("(int)9.99        = %d\n", t);

    char c = 'A';
    int sum = c + 1;                /* char promoted to int */
    printf("'A' + 1          = %d -> '%c'\n", sum, sum);

    printf("-7 / 2           = %d\n", -7 / 2);
    printf("-7 %% 2           = %d\n", -7 % 2);
    return 0;
}
```

**Output:**

```text
a / b            = 3
a % b            = 1
(double)a / b    = 3.50
a / (double)b    = 3.50
(double)(a / b)  = 3.00
(int)9.99        = 9
'A' + 1          = 66 -> 'B'
-7 / 2           = -3
-7 % 2           = -1
```

**How it works:**

- When both operands are `int`, `/` performs integer division and throws away the remainder.
- Casting **one** operand to `double` makes the whole division floating-point.
- `(double)(a / b)` casts too late — the integer division already happened, so the result is 3.00.
- Converting `double` to `int` truncates toward zero; it does not round.
- In C99 and later, integer division truncates toward zero, so `-7 / 2` is `-3` and `-7 % 2` is `-1`.
