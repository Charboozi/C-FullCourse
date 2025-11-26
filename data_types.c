/*
    =================================================================================================
    C DATA TYPES – FULL EXPLANATION IN A SINGLE CODE FILE
    =================================================================================================
    This file contains EVERYTHING you must know about C data types:
    - basic types
    - integer types
    - floating point
    - character types
    - derived types (arrays, pointers, structs, unions, enums, functions)
    - qualifiers (const, volatile, restrict, atomic)
    - typedefs
    - size/alignment rules
    - padding
    - tricky parts
    - UB pitfalls
    All explanations are inside comments (no normal text outside code).
*/


#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdalign.h>
#include <inttypes.h>
#include <stdatomic.h>

/*
    =================================================================================================
    SECTION 1: FUNDAMENTAL TYPE CATEGORIES
    =================================================================================================
    C defines:
        - Arithmetic types:
            - Integer types (signed & unsigned)
            - Floating point types
        - Void type
        - Derived types:
            - Pointers
            - Arrays
            - Structs
            - Unions
            - Enums
            - Functions
    Everything else builds on these.
*/

/*
    =================================================================================================
    SECTION 2: VOID TYPE
    =================================================================================================
    - void means "no type" or "no value".
    - Cannot create a variable of type void.
    - Used for:
        * function returning no value: void f(void)
        * generic pointers: void*
*/

void void_demo(void) {
    void *p = NULL; // pointer to unknown data type
    // cannot dereference without casting
}


/*
    =================================================================================================
    SECTION 3: CHARACTER TYPES
    =================================================================================================
    char           → may be signed or unsigned (implementation-defined)
    signed char    → guaranteed signed
    unsigned char  → guaranteed unsigned

    Rules:
    - char, signed char, and unsigned char are distinct types.
    - Only unsigned char is guaranteed to safely store bytes (0–255).
*/

void character_demo(void) {
    char c = 'A';
    signed char sc = -5;
    unsigned char uc = 255;

    printf("c=%c, sc=%d, uc=%u\n", c, sc, uc);
}

/*
    =================================================================================================
    SECTION 4: INTEGER TYPES (ALL SIGNED & UNSIGNED)
    =================================================================================================

    STANDARD MINIMUM SIZES:
        char        1 byte
        short       >= 2 bytes
        int         >= 2 bytes
        long        >= 4 bytes
        long long   >= 8 bytes

    Signed types → undefined behavior on overflow.
    Unsigned types → wraparound modulo 2^N.
*/

void integer_sizes(void) {
    printf("sizeof(char) = %zu\n", sizeof(char));
    printf("sizeof(short) = %zu\n", sizeof(short));
    printf("sizeof(int) = %zu\n", sizeof(int));
    printf("sizeof(long) = %zu\n", sizeof(long));
    printf("sizeof(long long) = %zu\n", sizeof(long long));
}

/*
    =================================================================================================
    SECTION 5: FIXED-WIDTH INTEGER TYPES (stdint.h)
    =================================================================================================
    int8_t, uint8_t
    int16_t, uint16_t
    int32_t, uint32_t
    int64_t, uint64_t
    intptr_t, uintptr_t
    size_t, ptrdiff_t

    Use when exact bit size matters.
*/

void fixed_width_demo(void) {
    int32_t a = -100;
    uint64_t b = 50000;

    printf("a = %" PRId32 ", b = %" PRIu64 "\n", a, b);
}

/*
    =================================================================================================
    SECTION 6: BOOLEAN TYPE (stdbool.h)
    =================================================================================================
    _Bool is the real type, but bool is nicer from <stdbool.h>.
*/

void boolean_demo(void) {
    bool ok = true;
    bool fail = false;
    printf("ok=%d fail=%d\n", ok, fail);
}

/*
    =================================================================================================
    SECTION 7: FLOATING POINT TYPES
    =================================================================================================
    float        → 32-bit (approx 7 digits)
    double       → 64-bit (approx 15 digits)
    long double  → implementation-defined (often 80-bit on x86)

    Notes:
    - NEVER compare floats exactly.
    - Floating point may accumulate error.
*/

void float_demo(void) {
    float f = 3.14f;
    double d = 3.1415926535;
    long double ld = 3.141592653589793238L;

    printf("f=%f, d=%lf, ld=%Lf\n", f, d, ld);
}

/*
    =================================================================================================
    SECTION 8: TYPE QUALIFIERS
    =================================================================================================
    const       → read-only
    volatile    → cannot be optimized away
    restrict    → pointer aliasing promise (C99)
    _Atomic     → atomic access for threads (C11)
*/

void qualifier_demo(void) {
    const int cval = 10;
    volatile int vreg = 0; // maybe hardware register

    int x = 1, y = 2;
    int *restrict pr = &x; // pr points to unique memory region

    _Atomic int counter = 0;
    atomic_fetch_add(&counter, 1);
}

/*
    =================================================================================================
    SECTION 9: POINTER TYPES
    =================================================================================================
    pointer types = address of something.

    T* means pointer to T.

    sizeof(pointer) is constant for all pointer types on given architecture.
*/

void pointer_demo(void) {
    int a = 10;
    int *p = &a;
    printf("*p = %d\n", *p);
}

/*
    =================================================================================================
    SECTION 10: ARRAY TYPES
    =================================================================================================
    int arr[10]     → array of 10 ints
    char msg[5]     → array of 5 chars
    float mat[3][3] → 2D array

    Notes:
    - array name decays into pointer in most expressions
    - sizeof(array) gives total bytes
*/

void array_demo(void) {
    int arr[5] = {1,2,3,4,5};
    printf("arr size = %zu bytes\n", sizeof(arr));
}

/*
    =================================================================================================
    SECTION 11: STRUCT TYPES
    =================================================================================================
    struct is a composite type holding named fields.
*/

struct Player {
    int id;
    float health;
    char name[32];
};

void struct_demo(void) {
    struct Player p = {1, 99.5f, "Gabriel"};
    printf("%d %f %s\n", p.id, p.health, p.name);
}

/*
    =================================================================================================
    SECTION 12: UNION TYPES
    =================================================================================================
    union shares the same memory among all members.
    Only one field is valid at a time.

    Size = max(member sizes)
*/

union IntFloat {
    int i;
    float f;
};

void union_demo(void) {
    union IntFloat v;
    v.i = 1065353216; // same bits as float 1.0f
    printf("float interpretation = %f\n", v.f);
}

/*
    =================================================================================================
    SECTION 13: ENUMERATION TYPES
    =================================================================================================
    enum Type { A, B, C };
    underlying type = int (usually)

    Values increase by 1 unless specified.
*/

enum Color { RED, GREEN, BLUE };

void enum_demo(void) {
    enum Color c = RED;
    printf("enum = %d\n", c);
}

/*
    =================================================================================================
    SECTION 14: FUNCTION TYPES
    =================================================================================================
    Function types describe a function signature.
    Function pointers allow storing functions inside variables.
*/

int add(int x, int y) { return x + y; }

void function_pointer_demo(void) {
    int (*fp)(int,int) = add;
    printf("add result = %d\n", fp(3,4));
}

/*
    =================================================================================================
    SECTION 15: typedef – CREATING TYPE ALIASES
    =================================================================================================
    typedef is not a new type, just a name alias.
*/

typedef unsigned long ulong;
typedef int vector3[3];
typedef struct Player PlayerAlias;

void typedef_demo(void) {
    ulong id = 999;
    vector3 v = {1,2,3};
    PlayerAlias p = {2, 80.2f, "Charbel"};

    printf("id=%lu, v[0]=%d, name=%s\n", id, v[0], p.name);
}


/*
    =================================================================================================
    SECTION 16: ALIGNMENT & PADDING
    =================================================================================================
    - C inserts padding inside struct to satisfy alignment
    - alignof(T) gives alignment requirement
*/

struct PackedExample {
    char c;    // 1 byte
    int x;     // probably 4 bytes aligned → compiler inserts padding
};

void padding_demo(void) {
    struct PackedExample e;
    printf("sizeof(struct) = %zu\n", sizeof(e));
    printf("alignment of int = %zu\n", alignof(int));
}

/*
    =================================================================================================
    SECTION 17: TYPE CONVERSION (IMPLICIT & EXPLICIT)
    =================================================================================================
    Implicit conversions happen in arithmetic expressions.

    Explicit = cast: (type)value
*/

void conversion_demo(void) {
    int x = 5;
    double y = x; // implicit promotion
    int z = (int)3.99; // explicit cast
    printf("y=%lf z=%d\n", y, z);
}

/*
    =================================================================================================
    SECTION 18: INCOMPLETE TYPES
    =================================================================================================
    A type declared but not defined:
        struct Node;
    This is incomplete until defined.
*/

struct Node; // incomplete type

struct Node {
    int value;
    struct Node *next;
};

/*
    =================================================================================================
    MAIN – CALL ALL DEMOS
    =================================================================================================
*/

int main(void) {
    character_demo();
    integer_sizes();
    fixed_width_demo();
    boolean_demo();
    float_demo();
    qualifier_demo();
    pointer_demo();
    array_demo();
    struct_demo();
    union_demo();
    enum_demo();
    function_pointer_demo();
    typedef_demo();
    padding_demo();
    conversion_demo();

    return 0;
}

