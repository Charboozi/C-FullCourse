/*
    ============================================================================
    C OUTPUT (PRINTING) – EVERYTHING ABOUT printf/fprintf/snprintf/formatting
    ============================================================================
    This file contains every essential and advanced detail about printing output
    in C using the standard library.
*/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/*
    ============================================================================
    SECTION 1: BASIC PRINTING WITH printf
    ============================================================================
*/

void basic_prints(void) {
    printf("Hello, world!\n");

    // Printing integers
    printf("int: %d\n", 123);
    printf("unsigned: %u\n", 300u);

    // Printing characters and strings
    printf("char: %c\n", 'A');
    printf("string: %s\n", "Hello");

    // Printing floats/doubles
    printf("float: %f\n", 3.14f);
    printf("double: %lf\n", 2.718281828);

    // Escape sequences
    printf("Newline\nTab\tQuote: \" Backslash: \\ \n");
}

/*
    ============================================================================
    SECTION 2: FORMAT SPECIFIERS (ALL COMMON ONES)
    ============================================================================
    %d   - signed int
    %u   - unsigned int
    %ld  - long
    %lld - long long
    %x   - hex lowercase
    %X   - hex uppercase
    %o   - octal
    %c   - char
    %s   - string
    %p   - pointer
    %f   - float/double
    %e   - exponential
    %g   - shortest representation (%f or %e)
    %zu  - size_t
*/

void format_specifiers(void) {
    int a = -42;
    unsigned int b = 42u;
    long long ll = 12345678901234LL;
    void *ptr = &a;
    float f = 1.2345f;

    printf("int: %d\n", a);
    printf("unsigned: %u\n", b);
    printf("long long: %lld\n", ll);
    printf("hex: %x  HEX: %X\n", 255, 255);
    printf("octal: %o\n", 255);
    printf("pointer: %p\n", ptr);
    printf("float: %f\n", f);
    printf("exponential: %e\n", f);
    printf("shortest: %g\n", f);
    printf("size_t: %zu\n", sizeof(int));
}

/*
    ============================================================================
    SECTION 3: FIELD WIDTH, ALIGNMENT, ZERO-PADDING
    ============================================================================
    %10d   → width 10, right-aligned
    %-10d  → width 10, left-aligned
    %010d  → zero padded
    %.2f   → 2 decimal places
    %10.3f → width 10, precision 3
*/

void width_precision_demo(void) {
    int n = 123;
    double d = 3.14159265;

    printf("[%10d]\n", n);    // pad spaces on the left
    printf("[%-10d]\n", n);   // left align
    printf("[%010d]\n", n);   // zero pad

    printf("[%.2f]\n", d);    // round to 2 decimals
    printf("[%10.3f]\n", d);  // width 10, precision 3
}

/*
    ============================================================================
    SECTION 4: PRINTING TO FILES USING fprintf
    ============================================================================
*/

void file_print_demo(void) {
    FILE *fp = fopen("output.txt", "w");
    if(!fp) return;

    fprintf(fp, "This goes inside output.txt\n");
    fprintf(fp, "Value: %d\n", 123);

    fclose(fp);
}

/*
    ============================================================================
    SECTION 5: PRINTING TO A BUFFER USING sprintf AND snprintf
    ============================================================================
    sprintf(buffer, ...)   → dangerous (no bounds checking!)
    snprintf(buffer, n, ...) → SAFE (max n-1 characters written)
*/

void buffer_print_demo(void) {
    char buf1[50];
    char buf2[10];

    sprintf(buf1, "Hello %d", 42);   // UNSAFE if buffer too small
    printf("sprintf -> %s\n", buf1);

    // SAFE VERSION
    snprintf(buf2, sizeof(buf2), "%d-%d-%d", 1, 2, 3);
    printf("snprintf -> %s\n", buf2);
}

/*
    ============================================================================
    SECTION 6: PRINTING FIXED-WIDTH INTEGERS
    ============================================================================
    Using <stdint.h> types requires special specifiers:
    PRIu32, PRId64, etc. from <inttypes.h>
*/

#include <inttypes.h>

void fixed_width_prints(void) {
    int32_t a = -50;
    uint64_t b = 123456789012345ull;

    printf("int32_t: %" PRId32 "\n", a);
    printf("uint64_t: %" PRIu64 "\n", b);
}

/*
    ============================================================================
    SECTION 7: PRINTING BINARY (CUSTOM)
    ============================================================================
*/

void print_binary_uint32(uint32_t x) {
    for (int i = 31; i >= 0; i--) {
        putchar((x & (1u << i)) ? '1' : '0');
    }
    putchar('\n');
}

/*
    ============================================================================
    SECTION 8: PRINTING CHARACTERS SAFELY (INCLUDING NON-PRINTABLE)
    ============================================================================
*/

void safe_char_print(unsigned char c) {
    if (c >= 32 && c <= 126)
        printf("%c", c); // printable ASCII
    else
        printf("\\x%02x", c); // hex escape for non-printables
}

/*
    ============================================================================
    SECTION 9: PRINTING MEMORY BLOCKS (HEXDUMP STYLE)
    ============================================================================
*/

void hex_dump(const void *data, size_t size) {
    const unsigned char *p = (const unsigned char*) data;

    for (size_t i = 0; i < size; i++) {
        printf("%02x ", p[i]);
        if ((i + 1) % 16 == 0) printf("\n");
    }
    printf("\n");
}

/*
    ============================================================================
    SECTION 10: PRINTING BOOLEAN VALUES
    ============================================================================
*/

void bool_print_demo(void) {
    bool a = true;
    bool b = false;

    printf("a=%s, b=%s\n", a ? "true" : "false", b ? "true" : "false");
}

/*
    ============================================================================
    SECTION 11: PRINTF RETURN VALUE
    ============================================================================
    printf RETURNS how many characters were printed.
    Useful for debugging or dynamically building strings.
*/

void printf_return_value_demo(void) {
    int count = printf("Hello %d!", 123);
    printf("\nCharacters printed = %d\n", count);
}


/*
    ============================================================================
    SECTION 12: PRINTING WITH DYNAMIC FORMAT STRINGS
    ============================================================================
    Dangerous but sometimes needed.
*/

void dynamic_format_demo(void) {
    const char *fmt = "%d + %d = %d\n";
    printf(fmt, 2, 3, 2 + 3);

    // Same with variables
    int width = 10;
    char format_buf[20];

    snprintf(format_buf, sizeof(format_buf), "%%%dd\n", width);
    // format_buf now contains "%10d"
    printf(format_buf, 42);
}

/*
    ============================================================================
    SECTION 13: PRINTING POINTERS & ADDRESSES
    ============================================================================
    ALWAYS use %p with (void*) cast.
*/

void pointer_print_demo(void) {
    int x = 5;
    printf("address of x is %p\n", (void*)&x);
}

/*
    ============================================================================
    SECTION 14: BUFFERS + PRINTING STRINGS STORED IN ARRAYS
    ============================================================================
*/

void array_print_demo(void) {
    char name[] = "Gabriel";
    printf("Name: %s\n", name);
}

/*
    ============================================================================
    SECTION 15: PUTCHAR & PUTS (FASTER THAN printf)
    ============================================================================
*/

void simple_functions_demo(void) {
    putchar('A');
    putchar('\n');

    puts("This uses puts()");
}


int main(void) {
    basic_prints();
    format_specifiers();
    width_precision_demo();
    file_print_demo();
    buffer_print_demo();
    printf_return_value_demo();
    dynamic_format_demo();
    simple_functions_demo();
}

/*
    ============================================================================
    SECTION 16: PRINTING ENUM VALUES
    ============================================================================
*/

enum Color { RED, GREEN, BLUE };

void enum_print_demo(void) {
    enum Color c = GREEN;

    // You must convert enums manually
    const char *names[] = { "RED", "GREEN", "BLUE" };
    printf("enum value = %s\n", names[c]);
}

/*
    ============================================================================
    MAIN DEMO CALLS
    ============================================================================
*/

int main(void) {
    // basic_prints();
    // format_specifiers();
    // width_precision_demo();
    // file_print_demo();
    // buffer_print_demo();
    // fixed_width_prints();
    // print_binary_uint32(0b10110101);
    // safe_char_print(0x41); printf("\n");
    // safe_char_print(0x07); printf("\n");
    // hex_dump("Hello world!", 12);
    // bool_print_demo();
    // printf_return_value_demo();
    // dynamic_format_demo();
    // pointer_print_demo();
    // array_print_demo();
    // simple_functions_demo();
    // enum_print_demo();
    return 0;
}