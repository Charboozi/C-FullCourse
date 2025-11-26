/*
    =================================================================================================
    C USER INPUT – FULL GUIDE IN ONE CODE FILE
    =================================================================================================
    This file covers ALL major ways to read user input:
        - getchar / getc
        - fgets
        - scanf (all pitfalls!)
        - parsing numbers from strings
        - reading files (stdin)
        - handling leftover input
        - validating input
        - safe input patterns
        - reading chars, ints, floats, strings, lines
        - buffer flushing techniques
        - advanced tricks (custom input loops, input sanitization)
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/*
    =================================================================================================
    SECTION 1: getchar(), getc(), ungetc()
    =================================================================================================
    - getchar(): reads ONE character from stdin.
    - getc(stdin): same as getchar.
    - ungetc(c, stdin): pushes a character back into the input stream.
*/


void getchar_demo(void) {
    printf("Type one character: ");
    int c = getchar(); // reads exactly 1 char (returned as int)
    printf("You typed: '%c' (ASCII %d)", c, c);

    // Demonstrate ungetc
    ungetc('X', stdin); // next getchar() will receive 'X'
    printf("ungetc inserted -> next getchar = '%c'\n", getchar());
}

/*
    =================================================================================================
    SECTION 2: fgets() – THE BEST WAY TO READ STRINGS & FULL LINES
    =================================================================================================
    - fgets(buf, size, stdin) reads up to size-1 characters.
    - ALWAYS safe (never overflows).
    - Retains newline '\n' if present.
*/
void fgets_demo(void) {
    char buf[10];

    printf("Enter a line: ");
    fgets(buf, sizeof(buf), stdin);

    printf("You wrote: %s\n", buf);
}

/*
    =================================================================================================
    SECTION 3: scanf() – DANGEROUS BUT COMMON
    =================================================================================================
    Problems with scanf:
        - Leaves \n in the input buffer.
        - No bounds checking for %s unless width is specified.
        - Can fail easily; ALWAYS check return value.
*/

void scanf_basic_demo(void) {
    int x;
    printf("Enter an integer: ");

    // ALWAYS check return value
    if (scanf("%d", &x) == 1) {
        printf("You entered %d\n", x);
    } else {
        printf("invalid integer input!");
        // clear invalid input
    }

    // Clear leftover newline after scanf
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
    // getchar() → reads '\n'
    // loop exits
    // input buffer is now empty

    // Because mixing:
    //     scanf()
    //     and
    //     fgets()
    // causes problems unless you clear the buffer, due to leftover newline characters

    // remember: if input buffer is not empty, getChar will read it, otherwise getChar will ask for an input
}

/*
    =================================================================================================
    SECTION 4: SAFE STRING INPUT WITH scanf (width limits)
    =================================================================================================
    - %Ns avoids overflow
    - ALWAYS include width when reading strings with scanf
*/


void scanf_string_safe_demo(void) {
    char name[20];

    printf("Enter name (max 19 chars): ");
    scanf("%19s", name); // prevents buffer overflow

    printf("Hello %s!\n", name);

    // cleanup newline
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}


/*
    =================================================================================================
    SECTION 5: READING UNTIL WHITESPACE vs FULL LINE
    =================================================================================================
    scanf("%s")  → stops at whitespace and doesn't read newline, leaves garbage
    fgets(...)   → reads entire line INCLUDING spaces and newline
*/

void whitespace_vs_line_demo(void) {
    char word[50];
    char line[100];

    printf("Enter one word: ");
    scanf("%49c", word); // same as &word[0]
    printf("word = '%s'\n", word);

    // clear buffer after scanf
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}

    printf("Enter a full line:");
    fgets(line, sizeof(line), stdin);
    printf("line = '%s'\n");
}

/*
    =================================================================================================
    SECTION 6: PARSING INTEGERS FROM STRINGS USING strtol
    =================================================================================================
    - strtol is THE SAFEST way to parse numbers.
    - Detects errors cleanly.
*/

void strtol_demo(void) {
    char input[50];
    printf("Enter a number: ");
    fgets(input, sizeof(input), stdin);

    char *end;
    long val = strtol(input, &end, 10);

    if (end == input) {
        printf("No digits found.\n");
    } else {
        printf("Parsed long = %ld\n", val);
        printf("rest = '%s'\n", end);
    }
}

/*
    =================================================================================================
    SECTION 7: PARSING FLOATS USING strtod
    =================================================================================================
*/

void strtod_demo(void) {
    char input[50];
    printf("Enter a float: ");
    fgets(input, sizeof(input), stdin);

    char *end;
    double x = strtod(input, &end);

    if (end == input) {
        printf("Invalid float.\n");
    } else {
        printf("Parsed float = %lf\n", x);
    }
}

/*
    =================================================================================================
    SECTION 8: VALIDATING INPUT (DIGIT CHECKS)
    =================================================================================================
*/

void validate_integer_string(const char *s) {
    for (size_t i = 0; s[i]; i++) {
        if (!isdigit(s[i]) && !(i == 0 && (s[i] == '-' || s[i] == '+'))) {
            printf("'%s' is NOT a valid integer string.\n", s);
            return;
        }
    }
    printf("'%s' looks like a valid integer string.\n", s);
}


/*
    =================================================================================================
    SECTION 9: CUSTOM INPUT FUNCTION – SAFE INT READER
    =================================================================================================
*/

int read_int_safe(void) {
    char buf[50];
    fgets(buf, sizeof(buf), stdin);

    char *end;
    long x = strtol(buf, &end, 10);

    if (end == buf) {
        printf("Invalid number, try again.\n");
        return read_int_safe();
    }

    // is it safe to convert it to int?
    if (x > INT_MAX || x < INT_MIN) {
        printf("Out of range for int.\n");
        return read_int_safe();
    }

    return (int)x;
}

/*
    =================================================================================================
    SECTION 10: INPUT LOOP (REPEATING UNTIL VALID)
    =================================================================================================
*/

void repeated_input_demo(void) {
    int number;
    while (1) {
        printf("Enter a positive integer: ");
        number = read_int_safe();
        if (number > 0) break;
        printf("Must be > 0.\n");
    }

    printf("Valid input = %d\n", number);
}

/*
    =================================================================================================
    SECTION 11: MULTIPLE VALUES WITH scanf
    =================================================================================================
*/

void scanf_multi_demo(void) {
    int a, b;

    printf("Enter two integers: ");
    if (scanf("%d %d", &a, &b) == 2) {
        printf("sum = %d\n", a + b);
    } else {
        printf("Invalid input.\n");
    }

    // flush stdin
    int c; while ((c = getchar()) != '\n' && c != EOF) {}
}

/*
    =================================================================================================
    SECTION 12: getchar() INPUT LOOP (e.g., reading menus)
    =================================================================================================
*/

void menu_demo(void) {
    printf("Menu: [a]dd, [r]emove, [q]uit\n");

    char choice = getchar();

    // cleanup leftover chars
    int c; while ((c = getchar()) != '\n' && c != EOF) {}

    switch (choice) {
        case 'a': printf("Add\n"); break;
        case 'r': printf("Remove\n"); break;
        case 'q': printf("Quit\n"); break;
        default : printf("Unknown command\n");
    }
}

/*
    =================================================================================================
    SECTION 13: read a single character without consuming newline
    =================================================================================================
*/

char read_single_char(void) {
    int c = getchar();
    int flush; while ((flush = getchar()) != '\n' && flush != EOF) {}
    return (char)c;
}

/*
    =================================================================================================
    SECTION 14: INPUT WHEN MIXING scanf & fgets (IMPORTANT)
    =================================================================================================
    Rule: After ANY scanf, flush the newline with getchar loop.
*/

void scanf_fgets_mix_demo(void) {
    int age;
    char name[50];

    printf("Enter age: ");
    scanf("%d", &age);

    // VERY IMPORTANT
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}

    printf("Enter name: ");
    fgets(name, sizeof(name), stdin);

    printf("Name=%sAge=%d\n", name, age);
}

/*
    =================================================================================================
    SECTION 15: END-OF-FILE (EOF) DETECTION
    =================================================================================================
*/

void eof_demo(void) {
    printf("Press Ctrl+D (Linux/Mac) or Ctrl+Z (Windows) to send EOF.\n");

    int c;
    while ((c = getchar()) != EOF) {
        putchar(c);
    }

    printf("\nEOF detected.\n");
}

/*
    =================================================================================================
    MAIN – CALL SOME DEMOS
    =================================================================================================
*/

int main(void) {
    // getchar_demo();
    // fgets_demo();
    // scanf_basic_demo();
    // scanf_string_safe_demo();
    // whitespace_vs_line_demo();
    // strtol_demo();
    // strtod_demo();
    // validate_integer_string("12345");
    // validate_integer_string("12a45");
    // repeated_input_demo();
    // scanf_multi_demo();
    // menu_demo();
    // scanf_fgets_mix_demo();

    // eof_demo(); // enable manually

    return 0;
}