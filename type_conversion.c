/*
    =================================================================================================
    C IMPLICIT / EXPLICIT TYPE CONVERSIONS – EVERYTHING IN ONE CODE FILE
    =================================================================================================
    This file covers:
        - integer promotions
        - usual arithmetic conversions
        - implicit conversions (assignments, arguments, returns)
        - explicit casts
        - signed <-> unsigned conversions
        - integer <-> floating conversions
        - pointer conversions (void*, null pointer, incompatible pointers)
        - qualifiers (const, volatile) and casts
        - common pitfalls and UB cases related to conversions
*/

#include <stdio.h>
#include <stdint.h>
#include <limits.h>

/*
    =================================================================================================
    SECTION 1: INTRO – WHAT IS A CONVERSION?
    =================================================================================================
    - Implicit conversion:
        * The compiler automatically converts a value of one type to another
          type in certain contexts (expressions, assignments, function calls).
    - Explicit conversion:
        * You write a cast: (target_type)expression
        * You tell the compiler "treat this value as this type".

    C rules:
        - "Integer promotions"
        - "Usual arithmetic conversions"
        - Many conversions are well-defined.
        - Some cause implementation-defined behavior.
        - Some lead to undefined behavior (especially with pointers / strict aliasing).
*/

/*
    =================================================================================================
    SECTION 2: INTEGER PROMOTIONS
    =================================================================================================
    - Types smaller than 'int' (like char, short) are promoted to 'int' (or 'unsigned int')
      when used in expressions, parameters, etc.
    - This can change signedness and range.
*/

void integer_promotion_demo(void) {
    char c = 100;          // typically signed 8-bit
    unsigned char uc = 200;
    short s = 30000;       // short (maybe 16-bit)

    // In expressions, c, uc, s are promoted to at least int
    int ic = c;
    int iuc = uc;
    int is = s;

    printf("c (as int)   = %d\n", ic);
    printf("uc (as int)  = %d\n", iuc);
    printf("s (as int)   = %d\n", is);

    // Integer promotion also happens in this expression:
    int result = c + uc + s; // all operands are promoted to int (or unsigned int)
    printf("c + uc + s = %d\n", result);
}

/*
    =================================================================================================
    SECTION 3: USUAL ARITHMETIC CONVERSIONS
    =================================================================================================
    - Happen in expressions where two operands have (possibly) different arithmetic types.
    - Rules (simplified):
        1) If either operand is long double → convert the other to long double.
        2) Else if either is double       → convert the other to double.
        3) Else if either is float        → convert the other to float.
        4) Else, both are integers:
           - Both undergo integer promotions.
           - Then convert to a common type based on signedness/rank.
*/

void usual_arithmetic_conversions_demo(void) {
    int i = 5;
    double d = 2.5;

    // i is converted to double, expression type is double
    double sum = i + d;
    printf("i + d = %f (double)\n", sum);

    unsigned int u = 4000000000u; // big number (on 32-bit unsigned)
    int si = -1;

    // Both are integers. They undergo the usual arithmetic conversions.
    // Often, 'si' is converted to unsigned int, resulting in a large value.
    // This can lead to surprising results:
    if (si < u) {
        printf("si < u (after conversions) is true? result: %d\n", si < u);
    }
}

/*
    =================================================================================================
    SECTION 4: IMPLICIT CONVERIONS IN ASSIGNMENT
    =================================================================================================
    - When assigning value of one type to variable of another type:
        target_type var = expression;
      the expression is converted to target_type.
    - If types are compatible (like int to long), this is usually fine.
    - If narrowing happens (larger to smaller, or float to int), information may be lost.
*/

void assignment_conversion_demo(void) {
    double d = 3.9;
    int i = d;      // implicit conversion, fractional part truncated
    printf("double d = %f, assigned to int i = %d\n", d, i);

    long long big = LLONG_MAX;
    int small = big;   // narrowing conversion, implementation-defined or lossy
    printf("big = %lld, small = %d (narrowed)\n", big, small);

    unsigned int u = 3000000000u;
    int si = u;   // may wrap or become negative (implementation-defined)
    printf("u = %u, si (from u) = %d\n", u, si);
}

/*
    =================================================================================================
    SECTION 5: EXPLICIT CASTS – (TYPE)EXPRESSION
    =================================================================================================
    - You can force a conversion using a cast.
    - This does NOT make everything safe; it just tells the compiler:
        "I accept the consequences; don't warn me (as much) about mismatched types."
*/

void explicit_cast_demo(void) {
    double pi = 3.14159;
    int truncated = (int)pi; // explicit cast: double -> int

    printf("pi = %f, (int)pi = %d\n", pi, truncated);

    // Another example: cast float to unsigned int
    float f = -1.25f;
    unsigned int u = (unsigned int)f; // result is implementation-defined if f is negative
    printf("f = %f, (unsigned int)f = %u\n", f, u);
}


/*
    =================================================================================================
    SECTION 6: SIGNED <-> UNSIGNED CONVERSIONS
    =================================================================================================
    - Converting signed to unsigned:
        * Value modulo 2^N (for N-bit unsigned)
    - Converting unsigned to signed:
        * If value fits in signed range, OK.
        * Otherwise, implementation-defined (often wraps) or sometimes undefined
          depending on the exact rules and compiler.
*/

void signed_unsigned_conversion_demo(void) {
    int si = -1;
    unsigned int u = (unsigned int)si; // defined: modulo 2^N
    printf("si = %d, (unsigned)si = %u\n", si, u);

    unsigned int big = UINT_MAX;
    int si2 = (int)big; // may result in -1 on 2's complement, but technically implementation-defined
    printf("big = %u, (int)big = %d\n", big, si2);
}


/*
    =================================================================================================
    SECTION 7: INTEGER <-> FLOATING-POINT CONVERSIONS
    =================================================================================================
    - int → float/double:
        * Exact if integer magnitude small enough.
        * Large ints may lose precision.
    - float/double → int:
        * Fractional part is truncated towards zero.
        * If outside range of int, behavior is undefined.
*/

void int_float_conversion_demo(void) {
    int i = 123456789;
    float f = (float)i;    // may lose precision (can't represent all 9-digit ints exactly)
    double d = (double)i;  // usually exact for 32-bit int

    printf("i = %d, (float)i = %.0f, (double)i = %.0lf\n", i, f, d);

    double big = 1e20;
    int from_big = (int)big; // UB if out of int range (practically, you'll get some nonsense)
    printf("big = %e, (int)big (UB!) = %d\n", big, from_big);

    double x = -3.7;
    int xi = (int)x; // truncates toward zero => -3
    printf("x = %f, (int)x = %d\n", x, xi);
}

/*
    =================================================================================================
    SECTION 8: IMPLICIT CONVERSIONS IN FUNCTION CALLS & RETURNS
    =================================================================================================
    - Arguments are implicitly converted to parameter types.
    - return expr; converts expr to function's return type.
*/

double add_and_average(int a, int b) {
    // a and b are ints, 'a + b' is int, dividing by 2 gives int (in pure int math)
    // but function wants a double → implicit conversion at return
    int sum = a + b;
    double avg = sum / 2;      // int division happening here!
    return avg;                // implicit conversion double->double (fine)
}

/*
    =================================================================================================
    SECTION 9: POINTER CONVERSIONS
    =================================================================================================
    1) Between pointer types:
        - T* -> U* (different pointed types): implementation-defined or UB if you dereference wrongly.
        - You can always convert any object pointer to void* and back safely (if you get the same type).
    2) Integer <-> pointer:
        - Converting integer to pointer or pointer to integer can be implementation-defined.
        - Only guaranteed safe: NULL ↔ 0.
*/

void pointer_conversion_demo(void) {
    int x = 42;
    int *ip = &x;

    // object pointer -> void*
    void *vp = (void*)ip;

    // void* -> int* (back to original type) is safe:
    int *ip2 = (int*)vp; // OK if original was int*
    printf("*ip2 = %d\n", *ip2);

    // pointer to incompatible type:
    // double *dp = (double*)ip; // allowed as a cast, but dereferencing dp is UB!

    // NULL pointer: integer 0 is converted to null pointer
    int *nullp = 0;
    if (!nullp) {
        printf("nullp is NULL\n");
    }

    // pointer to integer and back: not portable
    uintptr_t raw = (uintptr_t)ip;
    int *ip3 = (int*)raw;
    printf("ip = %p, ip3 = %p\n", (void*)ip, (void*)ip3);
}

/*
    =================================================================================================
    SECTION 10: CONST / VOLATILE QUALIFIER CONVERSIONS
    =================================================================================================
    - You can add const/volatile qualifiers implicitly (e.g., passing to const int*).
    - Removing const/volatile via cast is allowed in syntax, but:
        * Modifying an object that was originally declared const is UB.
*/

void qualifier_conversion_demo(void) {
    const int c = 10;
    const int *pc = &c;   // implicit: int -> const int is OK

    // You can cast away const:
    int *p = (int*)pc;    // explicit cast
    // *p = 20;           // UB because 'c' was originally const

    printf("c = %d (do not modify through p!)\n", c);

    int normal = 5;
    const int *cptr = &normal;   // safe to point const int* at non-const int
    // we can still modify 'normal' through its original non-const pointer
    normal = 10;
    printf("normal via cptr = %d\n", *cptr);
}


/*
    =================================================================================================
    SECTION 11: ARRAY-TO-POINTER CONVERSION (DECAY)
    =================================================================================================
    - In most expressions, array type "T[N]" converts ("decays") to "T*".
    - Exception: when used with sizeof, _Alignof, or unary &.
*/

void array_decay_demo(void) {
    int arr[5] = {1,2,3,4,5};

    // Here, arr decays to int*
    int *p = arr;
    printf("p[0] = %d, p[1] = %d\n", p[0], p[1]);

    // sizeof(arr) is NOT decay; uses full array size
    printf("sizeof(arr) = %zu, sizeof(p) = %zu\n", sizeof(arr), sizeof(p));
}

/*
    =================================================================================================
    SECTION 12: IMPLICIT CONVERSIONS IN CONDITIONALS (IF, WHILE)
    =================================================================================================
    - In C, any scalar type (int, pointer, etc.) can be used as condition.
    - Non-zero → true, zero → false.
    - No implicit bool type in classic C (C99 introduces _Bool, stdbool.h gives bool).
*/

void condition_conversion_demo(void) {
    int x = 5;
    if (x) {
        printf("x is non-zero -> true\n");
    }

    int *p = NULL;
    if (!p) {
        printf("p is NULL -> false\n");
    }
}

/*
    =================================================================================================
    SECTION 13: EXAMPLES OF DANGEROUS IMPLICIT CONVERSIONS
    =================================================================================================
    1) Mixing signed and unsigned in comparisons.
    2) Narrowing assignments.
    3) Floats to ints out of range.
*/

void dangerous_conversions_demo(void) {
    int si = -1;
    unsigned int u = 1;

    if (si < u) {
        // Many people expect true, but due to conversions:
        // si is converted to unsigned (very large), so condition is false.
        printf("si < u is true (but this may be surprising)\n");
    } else {
        printf("si < u is false (due to unsigned promotion!)\n");
    }

    // Narrowing:
    int big = INT_MAX;
    short s = big; // may overflow (implementation-defined)
    printf("big = %d, s = %d\n", big, s);

    // Float to int out of range:
    double huge = 1e50;
    int from_huge = (int)huge; // UB if outside range
    printf("huge = %e, (int)huge (UB) = %d\n", huge, from_huge);
}

/*
    =================================================================================================
    SECTION 14: PRACTICAL RULES OF THUMB 
    =================================================================================================
    - Avoid mixing signed and unsigned types in the same expression.
    - Prefer explicit casts when narrowing, and comment why it is safe.
    - For numeric parsing, use functions like strtol/strtod instead of casting random stuff.
    - Do NOT rely on implicit conversions to do something "magic":
        e.g.,  sum / 2 vs sum / 2.0.
    - For pointer casts:
        * void* is safe round-trip for object pointers.
        * Casting between unrelated pointer types and then dereferencing is UB.
    - Never cast away const and then modify original const object.
*/

/*
    =================================================================================================
    SECTION 15: MAIN – RUN ALL DEMOS
    =================================================================================================
*/

int main(void) {
    printf("=== Integer promotion demo ===\n");
    integer_promotion_demo();

    printf("\n=== Usual arithmetic conversions demo ===\n");
    usual_arithmetic_conversions_demo();

    printf("\n=== Assignment conversion demo ===\n");
    assignment_conversion_demo();

    printf("\n=== Explicit cast demo ===\n");
    explicit_cast_demo();

    printf("\n=== Signed/unsigned conversion demo ===\n");
    signed_unsigned_conversion_demo();

    printf("\n=== Int/float conversion demo ===\n");
    int_float_conversion_demo();

    printf("\n=== Function conversion demo ===\n");
    function_conversion_demo();

    printf("\n=== Pointer conversion demo ===\n");
    pointer_conversion_demo();

    printf("\n=== Qualifier conversion demo ===\n");
    qualifier_conversion_demo();

    printf("\n=== Array decay demo ===\n");
    array_decay_demo();

    printf("\n=== Condition conversion demo ===\n");
    condition_conversion_demo();

    printf("\n=== Dangerous conversions demo ===\n");
    dangerous_conversions_demo();

    return 0;
}
