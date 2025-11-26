/*
    =================================================================================================
    C STRINGS – COMPLETE GUIDE 
    =================================================================================================
    This file covers EVERYTHING important about strings in C:
        - What a "string" really is in C
        - char arrays vs char pointers
        - null terminator '\0'
        - string literals
        - reading & printing strings
        - common <string.h> functions
        - safe vs unsafe patterns
        - modifying strings
        - immutable string literals (UB if modified)
        - dynamic allocation for strings
        - arrays of strings
        - manual string length / copy / compare
        - common pitfalls

    NOTE:
        In C, a "string" is just a sequence of chars ending with '\0'.
        There is no built-in "string" type like in higher-level languages.
*/


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

/*
    =================================================================================================
    SECTION 1: WHAT IS A C STRING?
    =================================================================================================
    - A C string is:
        * an array of char
        * terminated by a '\0' (null character, value 0)
    - The '\0' marks the end; functions like printf("%s", ...) rely on it.
*/

void basic_string_demo(void) {
    char s1[] = "Hello"; // 6 bytes: 'H' 'e' 'l' 'l' 'o' '\0'
    char s2[] = {'H', 'e', 'l', 'l', 'o', '\0'};

    printf("s1 = %s\n", s1);
    printf("s2 = %s\n", s2);
}

/*
    =================================================================================================
    SECTION 2: char ARRAY vs char POINTER FOR STRINGS
    =================================================================================================
    1) char s[] = "Hello";
        - s is an array with its own storage.
        - Content is modifiable.
    2) const char *p = "Hello";
        - p points to a string literal (typically read-only memory).
        - The pointed data MUST NOT be modified (UB if you try).
        - C allowes pointers to point to string literals on initialization.
*/

void array_vs_pointer_demo(void) {
    char arr[] = "Hello"; // modifiable chars, here "Hello" isn't a string literal even though it looks like one, it's just syntactic sugar so we dont have to write 'H' 'e' 'l' 'l' 'o' '\0' all the time (ONLY ON ARRAYS)
    const char *lit = "Worlds"; // string literal (read-only), you can do char *lit = "Worlds"; but you shouldn't because we dont want to modify a string literal

    arr[0] = 'J'; // OK: "Jello"
    printf("arr = %s\n", arr);

    // lit[0] = 'M'     // UB: do NOT modify a string literal
    printf("lit = %s\n", arr);
}

/*
    =================================================================================================
    SECTION 3: NULL TERMINATOR IMPORTANCE
    =================================================================================================
    - If '\0' is missing, string functions will walk past the array → UB.
*/

void null_terminator_demo(void) {
    char ok[6] = "Hello"; // "Hello\0"
    char bad[5] = {'H','e','l','l','o'};  // no '\0'

    printf("ok  = %s\n", ok);
    // printf("bad = %s\n", bad); // UB: no null terminator
}

/*
    =================================================================================================
    SECTION 4: STRING LENGTH – strlen
    =================================================================================================
    size_t strlen(const char *s);
    - Returns number of chars BEFORE '\0'.
    - Does NOT count the null terminator.
*/

void strlen_demo(void) {
    char s[] = "Gabriel";
    printf("s = \"%s\", length = %zu\n", s, strlen(s));
}

/*
    =================================================================================================
    SECTION 5: COPY & CONCAT – strcpy, strncpy, strcat, strncat
    =================================================================================================
    DANGERS:
        - strcpy, strcat → NO bounds checking; can overflow destination.
        - Prefer strncpy / strncat or better: manual length-based logic.

    FUNCTIONS:
        char *strcpy(char *dest, const char *src);
        char *strncpy(char *dest, const char *src, size_t n);
        char *strcat(char *dest, const char *src);
        char *strncat(char *dest, const char *src, size_t n);
*/

void copy_concat_demo(void) {
    char dest[20] = "Hello";
    char src[] = "World";

    // CONCAT USING strcat (UNSAFE IF dest TOO SMALL)
    strcat(dest, " ");
    strcat(dest, src);

    printf("After strcat: %s\n", dest);

    // SAFER VERSION USING strncpy / strncat
    char dest2[10];

    // Copy with size limit
    strncpy(dest2, "1234567890123", sizeof(dest2) - 1); // copy nine chars and then last char is null terminator
    dest2[sizeof(dest2) - 1] = '\0'; // ensure null termination
    printf("dest2 (after strncpy, trimmed): %s\n", dest2);

    // Another safe-ish concat pattern
    char dest3[20] = "Hi";
    strncat(dest3, " there", sizeof(dest3) - strlen(dest3) - 1); // allow 17 bytes, think of the null terminator (-1)
}

/*
    =================================================================================================
    SECTION 6: COMPARING STRINGS – strcmp, strncmp
    =================================================================================================
    int strcmp(const char *s1, const char *s2);
        - returns <0 if s1 < s2
                  0 if equal
                 >0 if s1 > s2  (lexicographic, using unsigned char)
    * go one by one in the string and compare which is smaller or larges in ascii value
    stops when they differ or null terminator is reached
*/

void compare_demo(void) {
    const char *a = "apple";
    const char *b = "zanana";
    const char *c = "apple";

    printf("strcmp(a, b) = %d\n", strcmp(a, b));
    printf("strcmp(a, c) = %d\n", strcmp(a, c));

    // Case-insensitive comparison isn't standard; you'd need your own logic.
}


/*
    =================================================================================================
    SECTION 7: SEARCHING IN STRINGS – strchr, strrchr, strstr
    =================================================================================================
    char *strchr(const char *s, int c);   // first occurrence
    char *strrchr(const char *s, int c);  // last occurrence
    char *strstr(const char *haystack, const char *needle); // substring search
*/

void search_demo(void) {
    const char *text = "hello world";

    char *p = strchr(text, 'o');
    if (p)
        printf("First 'o' at index %ld\n", p - text);

    char *q = strrchr(text, 'o');
    if (q)
        printf("Last 'o' at index %ld\n", q - text);

    char *sub = strstr(text, "world");
    if (sub)
        printf("\"world\" starts at index %ld\n", sub - text);
}

/*
    =================================================================================================
    SECTION 8: TOKENIZING STRINGS – strtok (STATEFUL, DANGEROUS)
    =================================================================================================
    char *strtok(char *str, const char *delim);
        - Modifies string by replacing delimiters with '\0'.
        - Not thread-safe (uses static state).
        - Use with caution.
*/

void strtok_demo(void) {
    char line[] = "apple,banana,cherry";
    const char *delim = ",";

    char *token = strtok(line, delim);
    while (token != NULL) {
        printf("token: %s\n", token);
        token = strtok(NULL, delim);
    }
}

/*
    =================================================================================================
    SECTION 9: SAFE READING OF STRINGS – fgets
    =================================================================================================
    char *fgets(char *s, int n, FILE *stream);
        - Reads at most n-1 characters.
        - Adds '\0'.
        - Keeps newline if present.
*/

void input_string_demo(void) {
    char buf[100];

    printf("Enter a line: ");
    if (fgets(buf, sizeof(buf), stdin) != NULL) {
        printf("You typed: %s\n", buf); // buf already null-terminated
    }
}

/*
    =================================================================================================
    SECTION 10: REMOVING TRAILING NEWLINE FROM fgets
    =================================================================================================
*/

void strip_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n')
        s[len - 1] = '\0';
}

void strip_newline_demo(void) {
    char s[50];

    printf("Type something: ");
    if (fgets(s, sizeof(s), stdin)) {
        strip_newline(s);
        printf("Without newline: \"%s\"\n", s);
    }
}

/*
    =================================================================================================
    SECTION 11: MANUAL IMPLEMENTATIONS – strlen, strcpy, strcmp (LEARNING)
    =================================================================================================
*/

size_t my_strlen(const char *s) {
    size_t len = 0;
    while (s[len] != '\0')
        len++;
    return len;
}

char *my_strcpy(char *dest, const char *src) {
    char *d = dest;
    while ((*d++ = *src++)) {
        // copy including '\0'
    }
    return dest;
}

int my_strcmp(const char *a, const char *b) {
    while (*a && (*a == *b)) {
        a++;
        b++;
    }
    return (unsigned char)*a - (unsigned char)*b;
}

void manual_impl_demo(void) {
    char s[50];
    my_strcpy(s, "Manual string");
    printf("my_strlen(\"%s\") = %zu\n", s, my_strlen(s));
    printf("my_strcmp(\"abc\", \"abd\") = %d\n", my_strcmp("abc", "abu"));
}

/*
    =================================================================================================
    SECTION 12: DYNAMICALLY ALLOCATED STRINGS (HEAP)
    =================================================================================================
*/

char *make_greeting(const char *name) {
    const char *prefix = "Hello ";
    const char *suffix = "!";
    size_t len = strlen(prefix) + strlen(name) + strlen(suffix);

    char *result = malloc(len + 1); // +1 for '\0'
    if (!result) return NULL;

    strcpy(result, prefix);
    strcat(result, name);
    strcat(result, suffix);

    return result;
}

void dynamic_string_demo(void) {
    char name[50];
    printf("Enter your name: ");
    if (!fgets(name, sizeof(name), stdin)) return;
    strip_newline(name);

    char *g = make_greeting(name);
    if (g) {
        printf("%s\n", g);
        free(g);
    }
}

/*
    =================================================================================================
    SECTION 13: ARRAYS OF STRINGS (LIST OF WORDS)
    =================================================================================================
*/

void array_of_strings_demo(void) {
    // Array of pointers to string literals (read-only strings):
    const char *days[] = {
        "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"
    };

    int num_days = sizeof(days) / sizeof(days[0]);

    for (int i = 0; i < num_days; i++) {
        printf("days[%d] = %s\n", i, days[i]);
    }

    // Array of char arrays (modifiable strings):
    char names[3][10] = {
        "Bob", "Alice", "Eve"
    };

    names[0][0] = 'R'; // "Rob"
    printf("names[0] = %s\n", names[0]);
}

/*
    =================================================================================================
    SECTION 14: UPPERCASE / LOWERCASE CONVERSION
    =================================================================================================
*/

void uppercase_in_place(char *s) {
    for (size_t i = 0; s[i] != '\0'; i++) {
        s[i] = (char)toupper((unsigned char)s[i]);
    }
}

void case_conversion_demo(void) {
    char msg[] = "Hello World";
    uppercase_in_place(msg);
    printf("Uppercase: %s\n", msg);
}

/*
    =================================================================================================
    SECTION 15: COMMON STRING PITFALLS (IN COMMENTS)
    =================================================================================================
    1) FORGETTING '\0'
        char s[5] = "Hello"; // ERROR: needs 6 chars
    2) MODIFYING STRING LITERALS
        char *p = "Hello";
        p[0] = 'J'; // UB
    3) BUFFER OVERFLOWS
        char buf[5];
        strcpy(buf, "long string"); // overflow
    4) USING strcmp ON NON-TERMINATED DATA
        - Must guarantee strings are null-terminated.
    5) CONFUSING strlen WITH sizeof
        char s[] = "Hi";
        strlen(s) = 2;
        sizeof(s) = 3.
*/

/*
    =================================================================================================
    SECTION 16: SAFE CONCAT PATTERN USING snprintf
    =================================================================================================
*/

void safe_concat_snprintf_demo(void) {
    char buf[20];

    // snprintf writes at most sizeof(buf) - 1 chars and always null-terminates
    snprintf(buf, sizeof(buf), "%s %s", "Hello", "World");
    printf("buf = %s\n", buf);
}

/*
    =================================================================================================
    SECTION 17: STRING LITERALS AND const CORRECTNESS
    =================================================================================================
    - In C, string literals have type: array of char (BUT they are not modifiable).
    - Best practice: always use 'const char *' for pointers to string literals.
*/

void literal_const_demo(void) {
    const char *msg = "I am a literal";
    printf("%s\n", msg);
    // msg[0] = 'i'; // UB: do not modify
}


/*
    =================================================================================================
    MAIN – RUN DEMOS
    =================================================================================================
*/

int main(void) {
    // basic_string_demo();
    // array_vs_pointer_demo();
    // null_terminator_demo();
    // strlen_demo();
    // copy_concat_demo();
    // compare_demo();
    // search_demo();
    // strtok_demo();
    // input_string_demo();
    // strip_newline_demo();
    // manual_impl_demo();
    // dynamic_string_demo();
    // array_of_strings_demo();
    // case_conversion_demo();
    // safe_concat_snprintf_demo();
    // literal_const_demo();

    return 0;
}